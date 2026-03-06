# C++ Symbol Visibility & Dynamic Loading Experiment Suite

A systematic collection of experiments exploring C++ symbol sharing, visibility control, dynamic loading, and cross-module behavior on Linux.

## Environment

- **Compiler**: GCC 15.1.1
- **C++ Standard**: C++17
- **Platform**: Linux (Arch Linux)
- **Tools**: CMake, objdump, nm, dlopen/dlsym

## Experiment List

### Experiment 0: No -rdynamic Baseline

**Purpose**: Test the baseline behavior when `-rdynamic` is **not** used — verifying that the main program's symbols are invisible to dynamically loaded shared libraries.

**Key Concepts**: dlopen, dlsym, dlerror, symbol export, `-rdynamic` absence

**What it Demonstrates**:
- Without `-rdynamic`, the main executable's symbols are not exported to the dynamic symbol table
- `dlsym(NULL, ...)` from within a shared library cannot find the main program's static members
- Establishes the baseline for comparison with Experiment 1

---

### Experiment 1: Basic shared_ptr Address Test (with -rdynamic)

**Purpose**: Test whether static `shared_ptr` instances are shared between the main executable and dynamically loaded libraries when `-rdynamic` is used.

**Key Concepts**: dlopen, dlsym, dlerror, `-rdynamic`, shared_ptr use_count, C++ name mangling

**What it Demonstrates**:
- With `-rdynamic`, main program symbols are exported and accessible via `dlsym`
- Static member variables (shared_ptr) can be shared across module boundaries
- Reference counting (`use_count`) reflects the shared ownership correctly
- Establishes the working baseline for subsequent experiments

---

### Experiment 2: -fvisibility=hidden Impact

**Purpose**: Test how `-fvisibility=hidden` affects symbol export and cross-module sharing.

**Key Concepts**: `-fvisibility=hidden`, `__attribute__((visibility("default")))`, symbol isolation

**What it Demonstrates**:
- `-fvisibility=hidden` hides all symbols by default, preventing cross-module access
- Symbols must be explicitly marked with `visibility("default")` to be exported
- Comparison of behavior with and without visibility restrictions
- Demonstrates fine-grained control over which symbols are accessible

---

### Experiment 3: Inline Function/Variable Symbol Sharing

**Purpose**: Deep dive into C++17 inline variables and the GNU_UNIQUE_SYMBOL mechanism.

**Key Concepts**: C++17 inline variables, GNU_UNIQUE_SYMBOL, `'u'` type symbols, dlclose segfault risk

**What it Demonstrates**:
- C++17 inline static variables generate GNU_UNIQUE_SYMBOL (`'u'` type in nm)
- These unique symbols are shared across all modules (main + dlopen'd libraries)
- dlclose after using inline variables can cause segfault — function pointers may reference unloaded code
- The "nodelete" semantic effect of GNU_UNIQUE symbols

---

### Experiment 4a: Template Static vs Inline Variable Comparison

**Purpose**: Compare symbol generation differences between template static variables and inline variables.

**Key Concepts**: template static vs inline variable, `'u'` vs `'l'` symbol types, dlopen symbol resolution

**What it Demonstrates**:
- Template static variables do **not** produce GNU_UNIQUE_SYMBOL — they use ordinary local symbols (`'l'`)
- Inline variables **do** produce GNU_UNIQUE_SYMBOL (`'u'`)
- Template statics are independent per module; inline variables are shared across modules
- Different symbol types lead to fundamentally different cross-module behavior

---

### Experiment 4b: dlmopen Namespace Isolation

**Purpose**: Compare `dlopen()` (global namespace) vs `dlmopen()` (isolated namespace) for controlling symbol interposition.

**Key Concepts**: dlmopen, LM_ID_NEWLM, RTLD_GLOBAL, namespace isolation, symbol interposition

**What it Demonstrates**:
- **dlopen + RTLD_GLOBAL**: Shared library sees executable symbols via `-rdynamic`; static instances are shared (same address)
- **dlmopen + LM_ID_NEWLM**: Creates an independent namespace; static instances are duplicated (different addresses)
- **With -fvisibility=hidden**: Both dlopen and dlmopen fail to see executable symbols
- `dlmopen` alone is insufficient for full isolation — `dlsym(NULL)` still searches the global table
- Three viable isolation strategies: dlmopen only, visibility=hidden only, or both combined

---

### Experiment 5: Exception TypeInfo Visibility Issues

**Purpose**: Demonstrate and analyze C++ exception handling failures caused by `-fvisibility=hidden` hiding typeinfo symbols. Organized into four sub-experiments.

**Key Concepts**: TypeInfo symbols (`_ZTI*`), RTTI, exception type matching, link-time vs runtime failures

**Sub-Experiments**:

| Sub | Title | What it Tests |
|-----|-------|---------------|
| 5a | Link-time Failure | Modern GCC (8+) protects by failing at link time with `undefined reference to 'typeinfo for CustomException'` |
| 5b | Symbol Visibility Analysis | Compares symbol table entries: hidden symbols are `'d'` (local) and absent from dynamic table; visible symbols are `'V'` (weak global) |
| 5c | Runtime TypeInfo Address Comparison | Compares typeinfo addresses between main and libraries; shows that base class catching (`std::exception`) still works as fallback |
| 5d | GCC Version Comparison | Older GCC versions are prone to silent runtime failures; GCC 8+ has link-time protection |

**Key Findings**:
- Modern GCC (8+) catches typeinfo visibility issues at link time — this is a **protective** mechanism
- Proper fix: mark public exception classes with `__attribute__((visibility("default")))`
- Link-time failure is always better than silent runtime failure

---

### Experiment 6: STD_GNU_UNIQUE with Inline & Template Statics

**Purpose**: Test how inline function statics and template function statics behave across main executable and multiple dlopen'd libraries.

**Key Concepts**: STD_GNU_UNIQUE, inline function statics, template function statics, static inline, symbol resolution context

**What it Demonstrates**:
- Static variables exist in **three separate memory spaces**: main executable, dlopen library 1, dlopen library 2
- **Between dlopen'd libraries**: STD_GNU_UNIQUE properly unifies inline function statics (same address)
- **Main vs dlopen'd libraries**: Regular inline function statics are **not** shared (different addresses)
- **Template function statics**: Properly share across **all** contexts (main + both libraries) — the one case where STD_GNU_UNIQUE works as expected
- **Static inline functions**: Intentionally create separate instances per compilation unit (by design)
- `-fvisibility=hidden` does **not** solve the main/dlopen duplication issue

---

### Experiment 7a: Class Symbol Visibility

**Purpose**: Investigate how inline class member functions and static member functions interact with symbol visibility and ODR across shared libraries.

**Key Concepts**: inline member functions, static member functions (implicitly inline), ODR, symbol override behavior

**What it Demonstrates**:
- Inline functions defined in headers are embedded at compile time — they don't create exportable symbols in the normal sense
- When the same header is included in both executable and shared library, ODR compliance depends on symbol visibility and binding
- Static member functions have implicit inline semantics and follow similar rules

---

### Experiment 7b: Static Variable Lifecycle with GNU_UNIQUE

**Purpose**: Reproduce a critical crash scenario with singleton static variables when shared libraries are loaded/unloaded multiple times. Based on real `STB_GNU_UNIQUE` issues in the GNU toolchain.

**Key Concepts**: STB_GNU_UNIQUE, singleton lifetime, dlopen/dlclose cycles, `-fno-gnu-unique`, version scripts

**What it Demonstrates**:
- **Default (GNU_UNIQUE)**: Crashes on third load — the singleton is destroyed when the second library unloads, but `STB_GNU_UNIQUE` prevents re-initialization on reload
- **Version script**: Hides symbols, allowing independent singleton instances per library load
- **`-fno-gnu-unique`**: Converts to weak symbols; each load creates independent instances, preventing crashes but violating ODR
- **Root cause**: `STB_GNU_UNIQUE` has a "nodelete" effect — `dlclose()` doesn't truly unload the library, causing stale static variable access
- **Solution**: Early initialization ensures the singleton survives the entire program lifetime

---

### Experiment 8: Compiler Symbol Generation for Class Methods

**Purpose**: Investigate when the compiler actually generates symbols for inline class member functions — specifically, the difference between used and unused inline functions.

**Key Concepts**: inline symbol generation, `__attribute__((used))`, compiler optimization, object file analysis

**What it Demonstrates**:
- Inline functions only generate symbols when they are **actually called**
- `__attribute__((used))` forces the compiler to emit and retain the symbol even if the function is never referenced
- Demonstrates GCC's symbol generation heuristics and dead code elimination behavior
- Analysis is done at the object file (`.o`) level, before linking

---

### Experiment 9: -Bsymbolic vs LD_PRELOAD Injection

**Purpose**: Test whether the `-Bsymbolic` linker flag can defend against LD_PRELOAD symbol interposition attacks. A security-focused experiment.

**Key Concepts**: LD_PRELOAD injection, `-Bsymbolic`, symbol binding, early binding vs lazy binding

**What it Demonstrates**:
- **Executable**: Neither normal nor `-Bsymbolic` versions are injectable — executables resolve symbols at link time
- **Shared library (normal)**: Vulnerable to LD_PRELOAD injection — attacker can override `vulnerable_function`
- **Shared library (-Bsymbolic)**: Resists LD_PRELOAD injection — `-Bsymbolic` forces internal references to bind at link time, preventing runtime interposition
- **Conclusion**: `-Bsymbolic` is an effective defense for shared libraries against LD_PRELOAD attacks

---

## Core Findings Summary

### GNU_UNIQUE_SYMBOL ('u') Generation Rules

| Type | Generates GNU_UNIQUE? |
|------|-----------------------|
| C++17 inline static variable | Yes |
| Template static variable | No (uses local 'l' symbols) |
| Template function static variable | No |
| Regular static variable | No |

### Cross-Module Sharing Behavior

| Type | Symbol Type | Cross-Module Shared | Same Address | dlopen Behavior |
|------|-------------|---------------------|--------------|-----------------|
| C++17 inline static | 'u' (unique) | Yes | Yes | State persists |
| Template static | 'l' (local) | No | No | Independent state |
| Regular static | 'l'/'g' | No | No | Independent state |

### Symbol Visibility Controls

| Mechanism | Effect |
|-----------|--------|
| `-rdynamic` | Exports main program symbols to dynamic symbol table |
| `-fvisibility=hidden` | Hides all symbols by default; requires explicit `visibility("default")` |
| `-Bsymbolic` | Binds internal symbol references at link time; prevents LD_PRELOAD interposition |
| `dlmopen(LM_ID_NEWLM)` | Creates isolated namespace for loaded library |
| `-fno-gnu-unique` | Disables GNU_UNIQUE; uses weak symbols instead |
| Version script | Fine-grained control over which symbols are exported |

### Safety Risks

- **dlclose segfault**: Function pointers referencing code in an unloaded shared library
- **Unintended state sharing**: Inline variables shared across modules may cause race conditions
- **Symbol pollution**: Excessive symbol export leads to name collisions
- **STB_GNU_UNIQUE lifecycle**: Prevents proper re-initialization across dlopen/dlclose cycles
- **TypeInfo hiding**: `-fvisibility=hidden` can break cross-module exception catching

## dlopen Function Family Reference

### dlopen()
```cpp
void* dlopen(const char* filename, int flags);
```
- `filename`: Library path (`"./libname.so"`) or `NULL` (current program's symbol table)
- `flags`: `RTLD_LAZY` (deferred resolution) | `RTLD_NOW` (immediate) | `RTLD_GLOBAL` (symbols visible globally) | `RTLD_LOCAL` (default, symbols local)
- Returns: handle on success, `NULL` on failure

### dlmopen()
```cpp
void* dlmopen(Lmid_t nsid, const char* filename, int flags);
```
- `nsid`: `LM_ID_BASE` (default namespace) | `LM_ID_NEWLM` (new isolated namespace)
- Creates fully isolated symbol namespace — loaded library gets its own copy of libc, etc.

### dlsym()
```cpp
void* dlsym(void* handle, const char* symbol);
```
- `handle`: Handle from dlopen, or `RTLD_DEFAULT` / `RTLD_NEXT`
- `symbol`: Symbol name (C++ functions require mangled names or `extern "C"`)
- Returns: symbol address, or `NULL` on failure

### dlclose()
```cpp
int dlclose(void* handle);
```
- Decrements reference count; unloads library when it reaches zero
- **Caution**: Does not unload libraries with GNU_UNIQUE symbols (implicit nodelete)

### dlerror()
```cpp
char* dlerror(void);
```
- Returns last error message string, then clears error state
- Returns `NULL` if no error; thread-safe

### Usage Pattern
```cpp
dlerror();  // Clear previous errors
void* handle = dlopen("./lib.so", RTLD_LAZY);
if (!handle) { fprintf(stderr, "%s\n", dlerror()); return; }

void* sym = dlsym(handle, "function_name");
const char* error = dlerror();
if (error) { fprintf(stderr, "%s\n", error); dlclose(handle); return; }

// Use sym...
dlclose(handle);
```

## Symbol Type Reference (nm / objdump)

| Symbol | Meaning | Typical Source |
|--------|---------|----------------|
| `u` | GNU unique global | C++17 inline variables |
| `w` / `W` | Weak symbol | Inline functions, template instantiations |
| `l` | Local (STB_LOCAL) | Function-local statics, template class statics |
| `g` / `T` | Global | Regular exported functions |
| `d` | Local data | Hidden visibility variables |
| `V` | Weak global object | Visible inline variables |

```bash
# View all symbols
nm ./executable
objdump -t ./executable

# View dynamic (exported) symbols only
nm -D ./executable
objdump -T ./executable

# Filter by name
nm ./executable | grep symbol_name
```

## Practical Recommendations

### Library Design
- Use `-fvisibility=hidden` as default; explicitly mark public API with `visibility("default")`
- Avoid inline variables in public API headers if cross-module singleton behavior is undesired
- Mark public exception classes with `visibility("default")` to prevent typeinfo issues
- Consider `-Bsymbolic` to harden shared libraries against LD_PRELOAD attacks

### Dynamic Loading
- Always check `dlerror()` after dlopen/dlsym
- Clean up all callback/function pointers before `dlclose()`
- Use `RTLD_LAZY` unless immediate resolution is required
- Be aware that `dlclose()` may not actually unload libraries with GNU_UNIQUE symbols
- Use `dlmopen` for true namespace isolation when needed

### Debugging
- Use `nm` / `objdump` to inspect symbol types and binding
- Compare addresses across modules to verify sharing behavior
- Check both static (`-t`) and dynamic (`-T`) symbol tables
- Test dlclose behavior explicitly — don't assume unloading happens

## spdlog Case Study

Based on experiment results, spdlog's cross-DLL registry problem stems from:

1. `registry::instance()` uses a function-local static (not a C++17 inline variable)
2. No GNU_UNIQUE_SYMBOL is generated — each module gets its own registry instance
3. No unified symbol visibility strategy across modules

**Solutions**:
- Use the compiled library version instead of header-only
- Explicitly register loggers across module boundaries
- Apply consistent `-fvisibility` settings across all modules

## Build & Run

```bash
# Build all experiments
./build_all.sh

# Build a single experiment
cd experiment1_basic_shared_ptr
mkdir build && cd build
cmake .. && make

# Run
./main

# Analyze symbols
nm ./main | grep <symbol_name>
objdump -T ./libplugin.so | grep <symbol_name>
```
