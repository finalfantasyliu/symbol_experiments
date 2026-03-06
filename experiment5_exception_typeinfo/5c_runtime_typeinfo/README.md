# Experiment 5c: Runtime TypeInfo Address Comparison

## Purpose

This experiment demonstrates **runtime behavior** of typeinfo objects across module boundaries, showing how address differences affect exception handling and providing tools to analyze typeinfo consistency.

## What This Experiment Tests

1. **TypeInfo address consistency** between main program and shared library
2. **Exception handling behavior** with different typeinfo addresses
3. **Dynamic loading impact** on typeinfo resolution
4. **Cross-module exception catching** reliability

## Files Overview

- `typeinfo_lib.h/cpp` - Main library with explicit symbol visibility
- `typeinfo_c_lib.h/cpp` - C interface for safer dlopen testing
- `main.cpp` - Basic typeinfo comparison and exception handling
- `dlopen_test.cpp` - Dynamic loading scenarios
- `address_analyzer.cpp` - Detailed typeinfo consistency analysis

## How to Run

### Step 1: Build all components
```bash
cmake -B build
make -C build
```

### Step 2: Run basic comparison
```bash
cd build
./typeinfo_comparison
```

### Step 3: Test dynamic loading
```bash
./dlopen_typeinfo_test
```

### Step 4: Detailed analysis
```bash
./address_analyzer
```

## Expected Results

### Successful Case (Visible Symbols)
```
=== TypeInfo Address Comparison ===
Main program TypeInfo address: 0x55d1a2b3c4d0
Library TypeInfo address: 0x55d1a2b3c4d0
Addresses match: YES

✅ SUCCESS: TypeInfo sharing is working correctly!

=== Cross-Module Exception Handling Test ===
Main: ✅ SUCCESS - Caught TestException: Cross-module test
```

### Problem Case (Hidden Symbols)
```
=== TypeInfo Address Comparison ===
Main program TypeInfo address: 0x55d1a2b3c4d0
Library TypeInfo address: 0x7f8b9c5d6e2f
Addresses match: NO

❌ WARNING: TypeInfo addresses differ!

=== Cross-Module Exception Handling Test ===
Main: ⚠️ PARTIAL - Caught as std::exception: Cross-module test
This suggests typeinfo mismatch!
```

## Key Analysis Features

### 1. **Address Comparison Table**
The address analyzer creates a detailed comparison:
```
Location             Address           Name                     Hash
--------------------------------------------------------------------------------
Main (type)          0x55d1a2b3c4d0   13TestException          15234567890
Main (instance)      0x55d1a2b3c4d0   13TestException          15234567890
Library              0x55d1a2b3c4d0   13TestException          15234567890
Caught exception     0x55d1a2b3c4d0   13TestException          15234567890
```

### 2. **Exception Identity Testing**
Tests various exception handling scenarios:
- Local exception catching
- Library exception catching  
- Cross-module exception catching
- Type identity verification

### 3. **Dynamic Loading Analysis**
Compares behavior with different loading modes:
- `RTLD_LOCAL` (default) - symbols stay local
- `RTLD_GLOBAL` - symbols available globally

## Technical Insights

### TypeInfo Address Significance
- **Same addresses** = Shared typeinfo object = Reliable exception handling
- **Different addresses** = Duplicate typeinfo objects = Potential catching failures

### Exception Handling Fallback
Even with address mismatches, `std::exception` base class catching usually works:
```cpp
try {
    throwTestException("test");
} catch (const TestException& e) {
    // This might fail with address mismatch
} catch (const std::exception& e) {
    // This usually still works
}
```

### Hash Code Behavior
TypeInfo hash codes should be identical even with different addresses if the type is the same. Hash differences indicate more serious problems.

## Debugging TypeInfo Issues

### 1. **Quick Check**
```cpp
void* main_ti = &typeid(YourException);
void* lib_ti = getLibraryTypeInfo();
if (main_ti != lib_ti) {
    std::cout << "TypeInfo mismatch detected!" << std::endl;
}
```

### 2. **Detailed Analysis**
```cpp
const std::type_info& ti = typeid(YourException);
std::cout << "Address: " << &ti << std::endl;
std::cout << "Name: " << ti.name() << std::endl;
std::cout << "Hash: " << ti.hash_code() << std::endl;
```

### 3. **Symbol Table Verification**
```bash
# Check if typeinfo symbols are exported
nm -D your_library.so | grep _ZTI.*YourException

# Compare symbol types
nm your_library.so | grep _ZTI.*YourException
```

## Real-world Applications

### 1. **Library Debugging**
Use this experiment's techniques when:
- Exceptions aren't being caught properly
- Cross-module type checking fails
- Plugin systems have type identity issues

### 2. **Build System Validation**
Include typeinfo address checks in test suites:
```cpp
// In your unit tests
ASSERT_EQ(getMainTypeInfo(), getLibraryTypeInfo());
```

### 3. **Plugin Architecture**
For plugin systems, ensure consistent typeinfo:
```cpp
// Verify plugin compatibility
bool isCompatible(void* plugin_typeinfo) {
    return plugin_typeinfo == &typeid(PluginInterface);
}
```

## Modern GCC Behavior

This experiment shows that **modern GCC (8.2.0+) is quite resilient**:
- Exception handling usually works even with address mismatches
- Base class catching provides reliable fallback
- The most serious issue is link-time failure (prevented by experiment 5a)

However, understanding these mechanics is still crucial for:
- Complex type hierarchies
- Plugin architectures  
- Cross-language interfaces
- Performance-critical applications

## Conclusion

Runtime typeinfo address comparison provides valuable insights into cross-module type identity. While modern compilers handle many edge cases gracefully, understanding the underlying mechanisms helps design robust cross-module interfaces and debug subtle type-related issues.