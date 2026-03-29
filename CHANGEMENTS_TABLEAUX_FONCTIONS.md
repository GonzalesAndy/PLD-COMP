# Changements Realises - Support des Tableaux en Parametres de Fonctions

## Contexte
Le compilateur supportait deja les tableaux locaux (`int a[10]`) mais ne gerait pas correctement les tableaux passes en parametres de fonctions (`int f(int a[])`).

Objectif du correctif : activer ce cas d'usage sans casser les tests existants.

## Resume des evolutions

- Support de `int a[]` dans les signatures de fonctions.
- Decadence semantique tableau -> pointeur pour les parametres (`int a[]` traite comme `int* a`).
- Support de l'indexation `a[i]` pour les vrais tableaux **et** pour les pointeurs.
- Support de `&a[i]` (adresse d'un element indexe), necessaire pour des appels comme `swap(&arr[i], &arr[j])`.
- Support de `for (int i = ...; ...; ...)`.
- Support de `int arr[] = { ... }` (taille deduite par l'initialiseur).
- Support de `sizeof(arr)` et `sizeof(arr[i])` sur les cas utilises par les tests.
- Correctifs backend pour les acces memoire tableau via base pointeur.
- Correction backend x86_64 sur l'ecriture des `char` (evite l'ecrasement de pile).
- Extension du systeme de types pour conserver `int**` / `char**` (non-regression pointeurs).

## Fichiers modifies

- `compiler/ifcc.g4`
- `compiler/CheckVisitor.h`
- `compiler/CheckVisitor.cpp`
- `compiler/IR.h`
- `compiler/IR.cpp`
- `compiler/IRGenVisitor.h`
- `compiler/IRGenVisitor.cpp`
- `compiler/backend/Backend.h`
- `compiler/backend/x86_64/X86_64Backend.cpp`
- `compiler/backend/ARM/ARMBackend.cpp`
- `compiler/type.h`

## Detail par couche

### 1) Grammaire (`compiler/ifcc.g4`)

Ajouts/ajustements principaux :

- Parametre de fonction :
  - avant : `param : type ID ;`
  - apres : `param : type ID ('[' ']')? ;`
- Declaration de tableau avec taille optionnelle (si initialiseur present) :
  - `array_decl : type ID '[' CONST? ']' ... ;`
- Boucle `for` avec declaration dans l'initialisation :
  - ajout de `for_init` et `decl_for`
  - `for (decl_for; expr; expr)` et `for (expr; expr; expr)`
- Expression `sizeof` :
  - `sizeof(ID)`
  - `sizeof(ID[expr])`
- Address-of et element indexe :
  - `&ID`
  - `&ID[expr]`

### 2) Analyse semantique (`compiler/CheckVisitor.*`)

- Ajout d'un parseur de type de parametre (`parseParamType`) pour convertir `T[]` en `T*`.
- Signature des fonctions mise a jour en consequence (declaration + definition).
- `visitExprArrayAccess` et `visitArray_assign_stmt` :
  - acceptent maintenant les acces sur tableaux **et** pointeurs.
- `visitExprAddressOf` :
  - support de `&arr[i]` avec verifications d'index.
- `visitFor_loop_stmt` :
  - prise en charge de `for_init`.
- `visitDecl_for` :
  - declaration locale dans un `for`.
- `visitArray_decl` :
  - taille deduite depuis l'initialiseur si `[]` sans constante.
- `visitExprSizeof` :
  - retourne un `int` avec les controles semantiques necessaires.

### 3) Generation IR (`compiler/IR.*`, `compiler/IRGenVisitor.*`)

- Parametres : conversion coherente `T[]` -> `T*` cote IR.
- Appels de fonctions (`visitExprCall`) :
  - decay tableau local -> pointeur quand un parametre pointeur est attendu.
- Nouvel utilitaire CFG :
  - detection des tableaux source (`is_source_array`) et taille (`source_array_size`).
- `visitExprAddressOf` :
  - support de `&arr[i]` via calcul d'adresse d'element.
- Nouvelle operation IR : `array_addr` (adresse d'element indexe).
- `visitArray_decl` :
  - gestion de la taille deduite.
- `visitExprSizeof` :
  - emission de constante compile-time.
- `visitDeref_assign_stmt` :
  - correction du type ecrit (type pointe, pas type pointeur).

### 4) Backends (`compiler/backend/*`)

#### x86_64

- `array_read` / `array_write` :
  - base geree en mode "adresse locale" **ou** "pointeur deja charge".
- `array_addr` implemente.
- Correctif `char` (`ldconst` + `copy`) :
  - ecritures sur 1 octet (`movb`) pour eviter d'ecraser des variables voisines.

#### ARM

- `array_read` / `array_write` :
  - support base tableau local et base pointeur.
- `array_addr` implemente.

## Systeme de types (`compiler/type.h`)

Extension pour maintenir la compatibilite pointeurs :

- ajout de `INT_PTR_PTR` et `CHAR_PTR_PTR`
- mise a jour de :
  - `sizeOf`
  - `isPointer`
  - `pointedType`
  - `pointerTo`
  - `typeToString`

## Validation executee

Tests verifies apres modifications :

1. Cible critique
   - `testfiles/quicksort.c` -> OK
   - `testfiles/TestsOK/pointers/4_ptr_to_ptr.c` -> OK
   - `testfiles/TestsOK/functions/29_pointer_param_return.c` -> OK

2. Non-regression large
   - `python3 ifcc-test.py testfiles/TestsOK/functions testfiles/TestsOK/arrays testfiles/TestsOK/pointers`
   - Resultat : **65/65 tests passed**

## Impact utilisateur

Ce qui est maintenant supporte dans le compilateur :

- `int f(int a[]) { return a[0]; }`
- passage d'un tableau local a une fonction prenant un pointeur/parametre tableau
- `swap(&arr[i], &arr[j])`
- `for (int i = 0; i < n; i++) ...`
- `int arr[] = {1,2,3};`
- `sizeof(arr)` et `sizeof(arr[i])` (cas couverts par les tests)

## Notes

- Le correctif vise d'abord la robustesse sur les cas couverts par la suite de tests du projet.
- La syntaxe C complete (toutes variantes de declarateurs complexes) n'est pas l'objectif de ce patch.

