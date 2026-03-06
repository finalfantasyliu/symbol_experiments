# Experiment 5: Exception TypeInfo Visibility Issues

## Overview

This experiment comprehensively demonstrates and analyzes the **C++ exception handling issues** that occur when using `-fvisibility=hidden` with typeinfo symbols, as discussed in various C++ communities and technical forums.

## The Core Problem

When compiling with `-fvisibility=hidden`, C++ typeinfo symbols for exception classes become **local to their compilation unit** and are not exported in shared libraries. This causes:

1. **Link-time failures**: `undefined reference to 'typeinfo for ExceptionClass'`
2. **Runtime type identity issues**: Different typeinfo addresses for the same type
3. **Exception handling failures**: Catch handlers may not match thrown exceptions
4. **Cross-module compatibility problems**: Libraries can't share exception types reliably

## Modern Compiler Behavior (Key Finding)

**Modern GCC (8.2.0+) provides excellent protection** against these issues by:
- ✅ **Detecting the problem at link-time** (preventing broken executables)
- ✅ **Providing clear error messages** about missing typeinfo symbols
- ✅ **Maintaining exception handling robustness** within compatible modules

**This is actually a good thing!** The link-time failure prevents runtime issues that were more problematic in older compiler versions.

## Experiment Structure

This experiment is organized into **four focused sub-experiments**:

### [5a: Link-time Failure Demonstration](5a_link_failure/)
**Primary Issue**: Shows how modern compilers protect you from typeinfo visibility problems

- Demonstrates the `undefined reference to typeinfo` link error
- Compares hidden vs visible symbol libraries
- Shows that **link-time failure is protective, not problematic**

**Key Learning**: Modern GCC catches this issue early and prevents broken executables.

### [5b: Symbol Visibility Analysis](5b_symbol_analysis/)
**Technical Deep-dive**: Analyzes the underlying symbol table differences

- Compares static vs dynamic symbol tables
- Shows `d` (local) vs `V` (weak global) symbol types  
- Provides automated analysis tools for symbol inspection

**Key Learning**: Understanding symbol tables helps debug and prevent visibility issues.

### [5c: Runtime TypeInfo Address Comparison](5c_runtime_typeinfo/)
**Behavioral Analysis**: Tests runtime behavior when typeinfo sharing works

- Compares typeinfo addresses across module boundaries
- Tests exception handling with different typeinfo addresses
- Demonstrates modern exception handling resilience

**Key Learning**: Even with address differences, modern exception handling often works.

### [5d: GCC Version Comparison](5d_gcc_comparison/)
**Historical Context**: Shows how the issue has evolved across compiler versions

- Compares behavior across different GCC versions
- Shows evolution of link-time protection
- Provides version-specific recommendations

**Key Learning**: The issue has been significantly mitigated in modern compiler versions.

## Quick Start Guide

### 1. Test the Primary Issue (Link Failure)
```bash
cd 5a_link_failure
cmake -B build
make -C build link_failure_demo  # This WILL FAIL - demonstrating the issue
make -C build working_demo       # This works with visible symbols
./build/working_demo
```

### 2. Analyze Symbol Tables
```bash
cd 5b_symbol_analysis
cmake -B build
make -C build
./build/analyze_symbols
```

### 3. Test Runtime Behavior
```bash
cd 5c_runtime_typeinfo
cmake -B build
make -C build
./build/typeinfo_comparison
./build/address_analyzer
```

### 4. Compare GCC Versions
```bash
cd 5d_gcc_comparison
cmake -B build
make -C build compiler_info
./build/compiler_info
```

## Key Findings Summary

### ✅ **What Works Well (Modern GCC 8+)**

1. **Link-time Protection**: Prevents broken executables from being created
2. **Clear Error Messages**: `undefined reference to typeinfo` is descriptive
3. **Robust Exception Handling**: Base class catching (`std::exception`) works reliably
4. **Symbol Analysis Tools**: Easy to diagnose and understand the issue

### ⚠️ **What Requires Attention**

1. **Library Design**: Must explicitly export exception types if using hidden visibility
2. **Build Systems**: Need to test with realistic visibility settings
3. **Cross-module APIs**: Require careful symbol export strategy

### 🎯 **Practical Solutions**

```cpp
// Solution 1: Explicit visibility for public exception types
class __attribute__((visibility("default"))) PublicException : public std::exception {
    // This will be properly exported
};

// Solution 2: Use macros for consistency
#define API_EXPORT __attribute__((visibility("default")))
class API_EXPORT PublicException : public std::exception {
    // Consistent across your codebase
};

// Solution 3: Selective visibility in build system
target_compile_options(your_library PRIVATE 
    -fvisibility=hidden 
    -fvisibility-inlines-hidden
)
# But mark public headers appropriately
```

## Historical Context

This issue was **more problematic in older compiler versions** where:
- Link-time detection was less reliable
- Runtime type identity failures occurred more frequently
- Exception handling across modules was less robust
- `std::terminate` could be triggered more easily

**Modern compilers (GCC 8+, Clang 6+)** have significantly improved the situation through:
- Better link-time diagnostics
- More robust exception unwinding
- Improved typeinfo handling
- Clearer error messages

## Real-world Impact

### When This Issue Appears
1. **Cross-platform libraries** using aggressive symbol hiding
2. **Plugin architectures** where plugins throw exceptions to host
3. **Mixed build systems** with inconsistent visibility settings
4. **Legacy code migration** to modern visibility practices

### Why It's Important to Understand
1. **Debugging**: Helps diagnose "exception not caught" issues
2. **Library Design**: Informs API design decisions
3. **Build Configuration**: Guides visibility flag usage
4. **Code Review**: Helps identify potential issues

## Testing with Older GCC (Container)

To test behavior with older GCC versions:

```bash
# Use provided container with GCC 8.2.0
podman run -it --rm -v $(pwd):$(pwd) -w $(pwd) \
    gitlab.teamt5.net:5000/sonar/sonar-engine-linux/holy64:latest \
    /hbb/activate-exec bash -c "cd 5a_link_failure && cmake -B build && make -C build"
```

This shows that even GCC 8.2.0 has the protective link-time behavior.

## Integration with Other Experiments

This experiment complements the other symbol sharing experiments:

- **Experiment 1-2**: Basic shared_ptr and visibility concepts
- **Experiment 3**: inline variables and GNU_UNIQUE_SYMBOL behavior  
- **Experiment 4**: Template vs inline variable comparison
- **Experiment 5** (this): Exception-specific typeinfo issues

Together, they provide a comprehensive understanding of C++ symbol sharing complexity.

## Conclusion

**The typeinfo visibility issue is real and important to understand**, but **modern compilers provide excellent protection** through link-time failure detection. This experiment demonstrates:

1. **The problem exists** and can be reproduced
2. **Modern toolchains handle it well** through early detection
3. **Proper solutions are straightforward** with explicit visibility
4. **Historical context helps** understand why it was more problematic

**Bottom line**: The link-time failure you see with `-fvisibility=hidden` is **protective behavior** that prevents runtime issues. Understanding the underlying mechanics helps you design better cross-module APIs and debug related issues when they occur.

## Further Reading

- [GCC Visibility Documentation](https://gcc.gnu.org/wiki/Visibility)
- [Itanium C++ ABI](https://itanium-cxx-abi.github.io/cxx-abi/)
- [Symbol Versioning and Visibility](https://www.akkadia.org/drepper/symbol-versioning)

---

**Note**: This experiment demonstrates defensive security research and educational analysis of C++ compilation behavior. All code is designed for understanding compiler mechanics and improving software reliability.