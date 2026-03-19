**Clearly not implemented**
- Multi-architecture retargeting: only x86-64 exists in backend, and `main` hardcodes `X86_64Backend` in main.cpp.
- `double` and implicit conversions: grammar only accepts `int`/`void` in ifcc.g4, and type parsing only handles those in CheckVisitor.cpp.
- Arrays: no array syntax in ifcc.g4.
- Pointers: no pointer declarators/dereference/address-of in ifcc.g4.
- String literals / char arrays: no string token or array support in ifcc.g4.
- `switch` / `case`: absent from ifcc.g4.
- Other numeric types from `inttypes.h`, and `float`: absent from ifcc.g4 and type.h.
- Extra operators like `<<` and `>>`: absent from ifcc.g4.  
  Note: `<=` and `>=` are actually implemented.
- Structures and unions: absent from ifcc.g4.
- Full `char` type support: you have `Type::CHAR` in type.h, and char literals in ifcc.g4, but no `char` declarations/params/returns in the grammar.

**Partially implemented / not matching the spec fully**
- Lazy `&&` / `||`: syntax and backend ops exist in ifcc.g4, IRGenVisitor.h, and X86_64Backend.cpp.  
  But `IRGenVisitor::evalBinary()` evaluates both operands first in IRGenVisitor.cpp, so they are **not truly short-circuit**.
- Constant propagation with data-flow: not implemented. You only have local constant folding/helpers in IRGenVisitor.cpp. There is no data-flow analysis pass.
- Simple constant propagation: partially there, but it is more “local folding” than a full propagation pass.

**Implemented now, even if your table says otherwise**
- `break` / `continue`: grammar + semantic checks + IR generation are present in ifcc.g4, CheckVisitor.cpp, and IRGenVisitor.cpp.
- `do ... while` and `for`: present in ifcc.g4, CheckVisitor.cpp, and IRGenVisitor.cpp.
- Global variables: present in ifcc.g4, CheckVisitor.cpp, and IRGenVisitor.cpp.
- Separate declaration/definition in one file: supported by `func_decl` / `func_def` in ifcc.g4 and checked in CheckVisitor.cpp.

So the main missing items are:
- multi-target backend
- `double` / floats / extra integer types
- arrays
- pointers
- strings
- `switch/case`
- structs/unions
- shifts and other remaining operators
- full `char` type
- real data-flow constant propagation
- true lazy semantics for `&&` / `||`

If you want, I can turn this into a clean checklist with 3 columns: **implemented / partial / missing**.

| Feature | Status | Notes |
|---|---|---|
| Single source file, preprocessor directives ignored | Implemented | `DIRECTIVE` is skipped in ifcc.g4 |
| Comments ignored | Implemented | `COMMENT` and `LINE_COMMENT` are skipped in ifcc.g4 |
| Basic type `int` | Implemented | Supported in grammar and semantic analysis: ifcc.g4, type.h |
| Variables in expressions | Implemented | `exprId` handled in ifcc.g4 and IRGenVisitor.cpp |
| Integer constants | Implemented | `CONST` in ifcc.g4 |
| Character constants | Partial | Char literals exist, but full `char` language support does not: ifcc.g4, type.h |
| Arithmetic `+`, `-`, `*` | Implemented | In grammar and backend |
| Division and modulo | Implemented | In grammar and backend |
| Bitwise `|`, `&`, `^` | Implemented | In grammar and backend |
| Comparisons `==`, `!=`, `<`, `>` | Implemented | In grammar and backend |
| Unary `!` and unary `-` | Implemented | In grammar and IR generation |
| Variable declaration anywhere | Implemented | `stmt` includes `decl` in ifcc.g4 |
| Assignment returning a value | Implemented | Fixed via right-associative assignment in ifcc.g4 |
| `putchar` / `getchar` | Implemented | Registered in CheckVisitor.cpp, emitted via call backend |
| Function definitions with params, return `int`/`void` | Implemented | In ifcc.g4 |
| Function call consistency checks | Implemented | In CheckVisitor.cpp |
| Block structure `{}` | Implemented | In ifcc.g4 |
| Scopes and shadowing | Implemented | Via `SymbolTable` in SymbolTable.h |
| `if`, `else`, `while` | Implemented | Grammar + semantic + IR support |
| `return expr` anywhere | Implemented | Supported in visitor/IR |
| Check variable declared before use | Implemented | In CheckVisitor.cpp and related methods |
| Check no duplicate declaration in same scope | Implemented | In CheckVisitor.cpp |
| Check declared variable is used | Implemented | Warnings emitted in CheckVisitor.cpp |
| Retargeting to x86 / MSP430 / ARM | Missing | Only x86-64 backend exists in backend |
| `double` and implicit conversions | Missing | No grammar/type support |
| Simple constant propagation | Partial | Local constant folding exists in IRGenVisitor.cpp, but not a full propagation pass |
| Constant variable propagation with data-flow | Missing | No data-flow analysis pass |
| One-dimensional arrays | Missing | No syntax or IR support |
| Pointers | Missing | No syntax or IR support |
| `break` and `continue` | Implemented | Present in grammar, check, and IR |
| Strings as `char[]` | Missing | No string literal token or array support |
| Initialization in declaration | Implemented | `declarator : ID ('=' expr)?` in ifcc.g4 |
| `switch ... case` | Missing | No grammar support |
| Lazy `||` and `&&` | Partial | Operators exist, but both operands are evaluated first in IRGenVisitor.cpp |
| `+=`, `-=`, `++`, `--` | Implemented | Present in grammar and IR |
| Global variables | Implemented | Supported in `prog`, semantic pass, and emitted in IRGenVisitor.cpp |
| Other `inttypes.h` types, `float` | Missing | No grammar/type support |
| Other operators like `<=`, `>=`, `<<`, `>>`, etc. | Partial | `<=` and `>=` exist, but shifts and others do not |
| `for`, `do ... while` | Implemented | Already added in grammar/check/IR |
| Separate declarations and definitions in distinct files | Missing | Only one source file is compiled in main.cpp |
| Full preprocessor support | Missing | Directives are ignored, not processed |
| Structs and unions | Missing | No grammar/type support |
| Full-width `char` type (8-bit language support) | Missing | Internal `Type::CHAR` exists, but no real `char` declarations/params/returns |

If you want, I can also produce the same checklist as:
- Markdown for README
- CSV
- a shorter “implemented vs missing” version.