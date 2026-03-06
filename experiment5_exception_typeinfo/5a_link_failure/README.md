# Experiment 5a: Link-time Failure Demonstration

## Purpose

This experiment demonstrates how `-fvisibility=hidden` causes **link-time failures** when main programs try to use exception types defined in shared libraries. This is the most common and immediate manifestation of the typeinfo visibility issue.

## The Problem

When using `-fvisibility=hidden`, typeinfo symbols for exception classes become local to their compilation unit and are not exported in the shared library's dynamic symbol table. This causes:

```
undefined reference to `typeinfo for CustomException`
```

## Experiment Structure

### Files
- `exception_lib.h` - Exception class definition with visibility controls
- `exception_lib.cpp` - Implementation of exception class
- `main.cpp` - Main program that references the exception type
- `CMakeLists.txt` - Build configuration showing the issue

### Targets
1. **`link_failure_demo`** - Demonstrates the link failure (WILL NOT BUILD)
2. **`working_demo`** - Shows it works with visible symbols

## How to Run

### Step 1: Attempt to build the failing version
```bash
cmake -B build
make -C build link_failure_demo
```

**Expected Result**: Link failure with `undefined reference to typeinfo`

### Step 2: Build the working version
```bash
make -C build working_demo
./build/working_demo
```

**Expected Result**: Successful build and execution

## Key Insights

### 1. **Link-time Protection**
Modern compilers catch this issue at **link-time**, preventing runtime failures. This is actually a **good thing** - the compiler stops you from creating a broken executable.

### 2. **Root Cause Analysis**
```bash
# Check what's exported in the hidden library
nm -D build/libexception_lib.so | grep typeinfo
# Result: No typeinfo symbols exported

# Check what's exported in the visible library  
nm -D build/libexception_lib_visible.so | grep typeinfo
# Result: typeinfo symbols are exported
```

### 3. **Symbol Table Comparison**
```bash
# Hidden library - typeinfo is local
nm build/libexception_lib.so | grep "_ZTI.*CustomException"
# Shows: 'd' (local symbol)

# Visible library - typeinfo is global
nm build/libexception_lib_visible.so | grep "_ZTI.*CustomException"  
# Shows: 'V' (weak global symbol)
```

## Technical Details

### Compilation Flags Impact
- **Hidden library**: `-fvisibility=hidden -fvisibility-inlines-hidden`
- **Visible library**: Default visibility (or explicit `visibility("default")`)

### Symbol Types
- **`d`** = Local data symbol (hidden)
- **`V`** = Weak global symbol (properly exported)
- **`U`** = Undefined symbol (needs to be resolved)

## Real-world Implications

### 1. **Library Design**
- Always test your libraries with `-fvisibility=hidden`
- Explicitly export public exception types
- Use `__attribute__((visibility("default")))` for public APIs

### 2. **Build System Protection**
- Link-time failures prevent shipping broken libraries
- Better to fail at build time than runtime
- CI/CD systems will catch these issues early

### 3. **Migration Strategy**
When adding visibility controls to existing libraries:
1. Start with warnings-only mode
2. Identify all public types that need export
3. Add explicit visibility attributes
4. Enable full hidden visibility

## Solution

```cpp
// In your header file:
class __attribute__((visibility("default"))) CustomException : public std::exception {
    // ... implementation
};
```

Or use a macro:
```cpp
#define API_EXPORT __attribute__((visibility("default")))

class API_EXPORT CustomException : public std::exception {
    // ... implementation  
};
```

## Conclusion

This experiment shows that **modern compilers protect you** from the worst manifestations of typeinfo visibility issues by catching them at link-time. While this prevents runtime failures, it's still important to understand the underlying issue for proper library design.

The link-time failure is actually a **feature, not a bug** - it prevents you from shipping code that would have runtime problems.