# Experiment 9: -Bsymbolic vs LD_PRELOAD Injection (C++)

This experiment tests whether the `-Bsymbolic` linker flag can prevent LD_PRELOAD injection attacks in C++ programs.

## Theory

The `-Bsymbolic` flag tells the linker to bind global symbol references to their definitions within the shared object, potentially making them harder to override via LD_PRELOAD.

## Files

- `target.cpp`: Simple C++ program with a function that can be targeted for injection
- `inject.cpp`: Shared library that overrides the target function
- `libvuln.cpp`: Vulnerable shared library (normal and -Bsymbolic versions)
- `main_shared.cpp`: Main program that uses the shared library
- `CMakeLists.txt`: CMake build configuration

## Usage

```bash
mkdir build && cd build
cmake ..
make
make run_test
```

## Expected Behavior

- **Executable injection**: Neither version should be injectable (symbols resolved at link time)
- **Shared library injection**: 
  - `vuln_normal.so`: Should be vulnerable to LD_PRELOAD injection
  - `vuln_bsymbolic.so`: Should resist LD_PRELOAD injection

## Analysis

The results show that `-Bsymbolic` **successfully blocks LD_PRELOAD injection** for shared libraries by binding symbol references within the library at link time, preventing runtime symbol interposition.