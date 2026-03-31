# Analyse des echecs `testfiles/Invalid` (ifcc)

## Contexte
Commande utilisee :

```bash
python3 ifcc-test.py --verbose ./testfiles/Invalid/
```

Resultat : **0/20 tests passes**.

Le script classe les ecarts en 3 categories :
1. `your compiler rejects a valid program`
2. `your compiler accepts an invalid program`
3. `different results at execution`

## Vue d'ensemble
- **10** rejets de programmes valides
- **4** acceptations de programmes invalides
- **6** differences de resultat a l'execution

Interpretation : le probleme principal n'est pas "un bug unique", mais un mix de :
- couverture partielle du langage C (grammaire),
- checks semantiques incomplets,
- quelques divergences de generation de code.

---

## 1) Rejets de programmes valides (10 tests)

### Cause dominante : grammaire C incomplete (`compiler/ifcc.g4`)

Fonctionnalites absentes ou restreintes :
- **Pas de shift** `<<` / `>>`
- **Pas d'operateur ternaire** `?:`
- **Pas de litteraux chaine** (`"Hi!"`)
- **Pas de forme composee sur dereference** (`*p += x`)
- **Systeme de types limite** (`int`, `char`, `double` uniquement)

### Cas concernes
- `testfiles/Invalid/combined/19_dense_compare_bitwise_guard.c` (utilise `<<`)
- `testfiles/Invalid/comparisons/18_shift_le_ge_misc.c` (utilise `<<`/`>>`)
- `testfiles/Invalid/combined/20_dense_end_to_end_scoreboard.c` (utilise `?:`)
- `testfiles/Invalid/chars/13_string_char_array.c` (utilise une chaine)
- `testfiles/Invalid/combined/01_dense_loop_accumulator.c` (`*p += ...`, `*p -= ...`)
- `testfiles/Invalid/combined/20_complex_integration.c` (`*p += ...`)
- `testfiles/Invalid/pointers/13_dense_ptr_alias_updates.c` (`*p += ...`, `*q -= ...`)
- `testfiles/Invalid/doubleEtConversion/19_inttypes_and_float.c` (`int32_t`, `uint8_t`, `float`, cast C)

### Cas specifique `EOF`
- `testfiles/Invalid/combined/14_dense_putchar_getchar_flow.c`
- Le code utilise `EOF` (macro de `stdio.h`).
- Votre front-end ignore les directives (`#include ...`) et ne fait pas de vrai preprocesseur, donc `EOF` est vu comme identifiant ordinaire non declare.

---

## 2) Programmes invalides acceptes (4 tests)

### Cause dominante : checks semantiques manquants (`compiler/CheckVisitor.cpp`)

Points faibles observes :
- Dereferencement de non-pointeur accepte (`*x` alors que `x` est `int`)
- Affectation directe a un tableau non rejetee (`a = 0`)
- Formes syntaxiques invalides transformees en expressions legalement parsees puis pas bloquees semantiquement

### Cas concernes
- `testfiles/Invalid/invalid_semantic/09_invalid_dereference.c`
- `testfiles/Invalid/invalid_semantic/39_deref_non_pointer.c`
- `testfiles/Invalid/invalid_semantic/36_assign_to_array.c`
- `testfiles/Invalid/invalid_syntax/24_binop_missing_lhs.c`

---

## 3) Resultats d'execution differents (6 tests)

### 3.1 Initialisation partielle de tableaux
- Tests :
  - `testfiles/Invalid/arrays/10_partial_init.c`
  - `testfiles/Invalid/arrays/12_dense_partial_init_transform.c`
- Attendu C : les elements non fournis dans `{...}` sont initialises a 0.
- Cause probable : generation IR des tableaux (`compiler/IRGenVisitor.cpp`) n'initialise que les elements explicitement donnes.

### 3.2 `&&` / `||` sans vrai short-circuit
- Tests :
  - `testfiles/Invalid/land_lor/14_logical_lazy_ops.c`
  - `testfiles/Invalid/land_lor/18_dense_logical_shortcircuit_observer.c`
- Attendu C : evaluation paresseuse (la partie droite ne doit pas toujours etre evaluee).
- Cause probable : le visiteur IR evalue les deux operandes avant d'emettre `land`/`lor`.

### 3.3 Cas `char` / conversion
- Test : `testfiles/Invalid/chars/01_basic_int_char.c`
- Ecart observe : valeur de retour differente.
- Cause probable : details de stockage/conversion `char` vs `int` dans le backend x86_64.

### 3.4 Cas UB (comportement indefini)
- Test : `testfiles/Invalid/regression_knownbugs/1_uninit_var.c`
- Le code lit une variable locale non initialisee.
- En C, c'est du **comportement indefini** : GCC et ifcc peuvent diverger sans contradiction formelle.

---

## Focus oral : `14_dense_putchar_getchar_flow.c`
Fichier : `testfiles/Invalid/combined/14_dense_putchar_getchar_flow.c`

Code cle :
```c
if (c1 == EOF) c1 = 'A';
if (c2 == EOF) c2 = 'B';
```

Pourquoi ca casse chez ifcc :
- `EOF` est une macro fournie par les en-tetes C apres preprocessing.
- Votre pipeline ne remplace pas les macros de preprocesseur.
- Donc `EOF` est interprete comme variable non declaree.

Phrase simple pour l'oral :
> "Le programme est valide en C standard, mais notre compilateur ne gere pas encore le preprocessing, donc `EOF` n'est pas resolu en constante et provoque une erreur de symbole non declare." 

---

## Script oral (2 minutes)
> "Les 20 echecs viennent de trois familles. D'abord, notre grammaire C est partielle : certaines constructions valides comme `<<`, `>>`, `?:`, les chaines, ou `*p += x` ne sont pas encore supportees, ce qui fait rejeter des programmes valides. Ensuite, il manque des controles semantiques : on laisse passer certains cas invalides, notamment des dereferencements de non-pointeurs et l'affectation directe a un tableau. Enfin, on a des divergences d'execution dues a la generation de code, par exemple l'initialisation partielle des tableaux et le non-respect du short-circuit sur `&&` et `||`. Sur le test `14_dense_putchar_getchar_flow.c`, l'erreur vient de `EOF`, qui depend du preprocesseur C non implemente chez nous. En resume, c'est surtout un probleme de couverture du langage et de quelques checks manquants, pas un blocage unique." 

---

## Priorites de correction (ordre conseille)
1. **Front-end / grammaire** : shifts, ternaire, string literals, `*p op= expr`, types usuels/casts.
2. **Preprocessing minimal** : au moins macros critiques (`EOF`) ou passage prealable par `cpp`.
3. **Semantique** : interdire `*` sur non-pointeur, interdire `a = ...` si `a` est tableau.
4. **IR/codegen** : zero-fill des tableaux partiellement initialises, court-circuit strict de `&&`/`||`.

Ce plan permet d'expliquer clairement l'etat actuel a l'oral et de montrer une trajectoire d'amelioration concrete.
