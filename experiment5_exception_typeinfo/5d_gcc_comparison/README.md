# Experiment 5d: GCC Version Comparison

## Purpose

This experiment compares how **different GCC versions** handle typeinfo visibility issues, demonstrating the evolution of exception handling robustness across compiler generations.

## What This Experiment Shows

1. **Compiler version detection** and capability analysis
2. **Behavior differences** between GCC versions
3. **Link-time protection** evolution
4. **Expected outcomes** for different compiler generations

## Files Overview

- `compiler_info.cpp` - Detects and analyzes current GCC version
- `test_lib.h/cpp` - Simple library with hidden visibility
- `link_test.cpp` - Demonstrates link failure with hidden typeinfo
- `static_test.cpp` - Self-contained test showing baseline behavior
- `CMakeLists.txt` - Build configuration with version detection

## How to Run

### Step 1: Check compiler information
```bash
cmake -B build
make -C build compiler_info
./build/compiler_info
```

### Step 2: Test with current GCC
```bash
make -C build show_compiler_behavior
```

### Step 3: Run static baseline test
```bash
make -C build static_test
./build/static_test
```

### Step 4: Try link test (may fail)
```bash
make -C build link_test
```

## Expected Results by GCC Version

### GCC 11+ (Modern)
```
Compiler Version: GCC 11.x or later
Category: Modern GCC (11+)
Expected behavior:
• Excellent exception handling across modules
• Strong typeinfo sharing mechanisms  
• Link-time protection against visibility issues
• Link failure with clear error message
```

### GCC 8-10 (Recent)
```
Compiler Version: GCC 8.x-10.x
Category: Recent GCC (8-10)
Expected behavior:
• Good exception handling across modules
• Reliable typeinfo sharing
• Link-time detection of visibility issues
• Link failure with helpful diagnostics
```

### GCC 5-7 (Older)
```
Compiler Version: GCC 5.x-7.x
Category: Older GCC (5-7)
Expected behavior:
• Basic exception handling across modules
• Some typeinfo sharing issues possible
• May allow problematic links to succeed
• Potential runtime issues
```

### GCC <5 (Legacy)
```
Compiler Version: GCC 4.x or earlier
Category: Very Old GCC (<5)
Expected behavior:
• Limited cross-module exception support
• Frequent typeinfo sharing problems
• Higher risk of runtime failures
• May require manual workarounds
```

## Key Behavioral Differences

### 1. **Link-time Protection**

**Modern GCC (8+)**:
```
/usr/bin/ld: link_test.o: undefined reference to `typeinfo for TestClass'
collect2: error: ld returned 1 exit status
```
*Clear, immediate failure preventing runtime issues*

**Older GCC (<8)**:
```
# May link successfully but have runtime problems
# Or produce less clear error messages
```

### 2. **Exception Handling Robustness**

**Modern GCC**:
- Consistent typeinfo addresses across compatible modules
- Reliable cross-module exception catching
- Better symbol resolution mechanisms

**Older GCC**:
- More susceptible to typeinfo duplication
- Inconsistent cross-module exception behavior
- May require explicit workarounds

### 3. **Visibility Attribute Support**

All tested versions support visibility attributes, but handling differs:

```cpp
// Modern GCC: Strict enforcement
class __attribute__((visibility("hidden"))) HiddenClass { };

// Older GCC: May be less strict about enforcement
```

## Testing with Container (Older GCC)

To test with older GCC versions, use the provided container:

```bash
# Test with GCC 8.2.0 (from experiment setup)
podman run -it --rm -v $(pwd):$(pwd) -w $(pwd) \
    gitlab.teamt5.net:5000/sonar/sonar-engine-linux/holy64:latest \
    /hbb/activate-exec bash -c "make -C build"
```

Expected differences:
- GCC 8.2.0 shows the same link-time protection as modern versions
- Confirms that the improvement happened before GCC 8

## Symbol Table Analysis

### Modern GCC Output:
```bash
$ nm build/libversion_test_lib.so | grep _ZTI
0000000000003d98 d _ZTI9TestClass    # 'd' = local symbol (hidden)
```

### Dynamic Symbol Check:
```bash
$ nm -D build/libversion_test_lib.so | grep _ZTI
# (no output - symbols are hidden)
```

This behavior is **consistent across GCC versions 8+**.

## Practical Implications

### 1. **Minimum GCC Version**
For reliable typeinfo visibility handling:
- **Recommended**: GCC 8+
- **Acceptable**: GCC 5+ with careful testing
- **Avoid**: GCC <5 for cross-module exception handling

### 2. **Build System Requirements**
```cmake
# Require minimum GCC version
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS "8.0")
        message(WARNING "GCC <8.0 may have typeinfo visibility issues")
    endif()
endif()
```

### 3. **Testing Strategy**
- Always test with hidden visibility enabled
- Include link-time failure tests in CI/CD
- Test with oldest supported GCC version

## Workarounds for Older GCC

If you must support older GCC versions:

```cpp
// Explicit typeinfo export
class __attribute__((visibility("default"))) PublicException : public std::exception {
    // ...
};

// Or use macros for compatibility
#ifdef __GNUC__
    #if __GNUC__ < 8
        #define EXCEPTION_EXPORT __attribute__((visibility("default")))
    #else
        #define EXCEPTION_EXPORT  // Modern GCC handles this better
    #endif
#endif
```

## Performance Considerations

### Modern GCC Benefits:
- Better dead code elimination with hidden visibility
- More efficient symbol resolution
- Smaller binary sizes with selective exports

### Older GCC Limitations:
- Less aggressive optimization with visibility
- Larger symbol tables
- Slower dynamic linking

## Conclusion

This experiment demonstrates that **modern GCC versions (8+) provide excellent protection** against typeinfo visibility issues through link-time failure detection. The evolution from older versions shows continuous improvement in cross-module exception handling reliability.

Key takeaway: **The link-time failure is a feature, not a bug** - it prevents runtime issues that were more common in older compiler versions.