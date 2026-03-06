# Experiment 5b: Symbol Visibility Analysis

## Purpose

This experiment provides **detailed analysis** of how `-fvisibility=hidden` affects C++ typeinfo symbols in shared libraries. It demonstrates the difference between hidden and visible symbol tables using real examples.

## What This Experiment Shows

1. **Symbol table differences** between hidden and visible libraries
2. **Dynamic vs static** symbol export behavior  
3. **TypeInfo symbol types** and their meanings
4. **Template instantiation** impact on symbols
5. **Multiple inheritance** symbol complexity

## Files Structure

- `exception_types.h/cpp` - Various exception types for analysis
- `analyze_symbols.cpp` - Automated symbol analysis tool
- `CMakeLists.txt` - Build configuration with custom analysis targets

## How to Run

### Step 1: Build the libraries
```bash
cmake -B build
make -C build
```

### Step 2: Run automated analysis
```bash
cd build
./analyze_symbols
```

### Step 3: Use custom analysis targets
```bash
make -C build full_analysis
```

## Expected Results

### Hidden Symbols Library
```
Static Symbol Table:
0000000000207188 d _ZTI13BasicException          # 'd' = local symbol
0000000000207120 d _ZTI16DiamondException         # 'd' = local symbol
0000000000207170 d _ZTI5BaseA                     # 'd' = local symbol

Dynamic Symbol Table:
(no typeinfo symbols exported)
```

### Visible Symbols Library  
```
Static Symbol Table:
0000000000208d40 V _ZTI13BasicException          # 'V' = weak global
0000000000208cd8 V _ZTI16DiamondException         # 'V' = weak global
0000000000208d28 V _ZTI5BaseA                     # 'V' = weak global

Dynamic Symbol Table:
0000000000208d40 V _ZTI13BasicException          # Exported!
0000000000208cd8 V _ZTI16DiamondException         # Exported!
0000000000208d28 V _ZTI5BaseA                     # Exported!
```

## Symbol Type Analysis

### Symbol Meanings
- **`d`** = Local data symbol (hidden, not shareable)
- **`V`** = Weak global symbol (visible, shareable)
- **`g`** = Strong global symbol
- **`U`** = Undefined symbol (needs external resolution)
- **`w`** = Weak symbol (can be overridden)

### Key Insights

1. **Hidden Libraries**:
   - TypeInfo symbols marked as local (`d`)
   - NOT exported in dynamic symbol table
   - Each module gets its own typeinfo copy
   - Leads to address mismatches

2. **Visible Libraries**:
   - TypeInfo symbols marked as weak global (`V`)
   - Properly exported in dynamic symbol table
   - Shared across modules
   - Consistent addresses

## Manual Analysis Commands

### Compare symbol tables directly:
```bash
# Check static symbols
nm build/libhidden_symbols.so | grep _ZTI
nm build/libvisible_symbols.so | grep _ZTI

# Check dynamic symbols
nm -D build/libhidden_symbols.so | grep _ZTI
nm -D build/libvisible_symbols.so | grep _ZTI

# Count total symbols
nm build/libhidden_symbols.so | grep _ZTI | wc -l
nm -D build/libhidden_symbols.so | grep _ZTI | wc -l
```

### Detailed symbol inspection:
```bash
# Look for specific exception types
objdump -t build/libhidden_symbols.so | grep Exception
objdump -T build/libvisible_symbols.so | grep Exception
```

## Template Symbol Analysis

The experiment includes template exceptions to show how template instantiation affects symbol visibility:

```cpp
template<typename T>
class TemplateException : public std::exception { ... };

// Explicit instantiation forces symbol generation
template class TemplateException<int>;
template class TemplateException<std::string>;
```

Expected symbols:
- `_ZTI17TemplateExceptionIiE` (TemplateException<int>)
- `_ZTI17TemplateExceptionINSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEEE` (TemplateException<std::string>)

## Real-world Implications

### 1. **Library Design**
- Always check symbol tables during development
- Use `nm -D` to verify public symbols are exported
- Include typeinfo analysis in CI/CD pipelines

### 2. **Debugging Issues**
```bash
# When exceptions don't catch properly:
nm -D your_library.so | grep _ZTI
# If empty, you have a visibility problem
```

### 3. **Performance Considerations**
- Hidden symbols reduce library size
- Faster symbol resolution (fewer exported symbols)
- But breaks cross-module type identity

## Technical Notes

### Symbol Name Mangling
C++ symbols are mangled according to the Itanium ABI:
- `_ZTI` prefix indicates typeinfo
- `13BasicException` = length + class name
- `17TemplateExceptionIiE` = template with int parameter

### Linking Behavior
- Static linker resolves undefined symbols at link time
- Dynamic linker resolves symbols at runtime
- Hidden typeinfo symbols cause resolution failures

## Conclusion

This experiment provides concrete evidence of how symbol visibility affects typeinfo export. The analysis tools help visualize the problem and verify solutions. Understanding these symbol tables is crucial for debugging cross-module exception handling issues.