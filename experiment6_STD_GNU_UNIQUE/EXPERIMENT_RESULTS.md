# STD_GNU_UNIQUE Symbol Experiment Results

## Experiment Overview
This experiment tests the behavior of STD_GNU_UNIQUE symbols with dlopen, focusing on inline static functions and template functions with static variables, and how `-fvisibility` settings affect this behavior.

## Key Findings

### 1. Static Variable Duplication Issue
**CRITICAL FINDING**: When using dlopen with inline functions containing static variables, separate instances of static variables are created in different memory locations, leading to inconsistent state.

#### Evidence from Runtime Output:

**Normal Visibility (`libtest.so`):**
- Main executable static variables: Different addresses from dynamically loaded library
- Example: `increment_inline_counter` static counter:
  - Main: address `0x558d58f3f0c0`, values: 1 → 2 → 3
  - dlopen library: address `0x7f89720b31e0`, values: 1 (reset!)

**Static Inline Functions Show Different Behavior:**
- `static inline` functions have separate instances even within same address space
- Main: `0x556886078098` vs Library: `0x7f925afda1d0`

### 2. Symbol Analysis Results

**Normal Library (libtest.so):**
- Exports inline functions as WEAK symbols (W)
- Static variables appear as unique symbols (u)
- Template static variables have guard symbols with `u` linkage

**Hidden Visibility Library (libtest_hidden.so):**
- MOST inline function symbols are HIDDEN - not exported
- Only standard library symbols and a few weak symbols remain
- **This prevents symbol collision but creates separate static variable instances**

**Default Visibility Library (libtest_default.so):**
- Identical behavior to normal library
- Same symbol export pattern

### 3. STD_GNU_UNIQUE Symbol Presence

From symbol analysis, we can see unique symbols (`u`) for:
```
_ZGVZ29template_function_with_staticIdEvvE10static_ptr
_ZGVZ29template_function_with_staticIiEvvE10static_ptr
_ZZ24increment_inline_countervE7counter
_ZZ25get_inline_static_countervE7counter
```

These are guard variables and static variables from inline/template functions that should have UNIQUE linkage for proper merging.

### 4. Visibility Impact

**-fvisibility=hidden Effect:**
- ✅ Reduces symbol export (security benefit)
- ❌ Does NOT solve the static variable duplication issue
- ❌ Still creates separate instances when dlopen loads the library
- The static variables are still duplicated between main executable and dlopen'd library

**-fvisibility=default Effect:**
- Identical behavior to no visibility flag
- All inline function symbols exported as WEAK
- Same duplication issue persists

## Memory Address Analysis

### Template Function Static Variables
- **Consistent**: Template function static variables (`std::unique_ptr`) maintain same addresses
- Main: `0x558d8c8d12c0` (int), `0x558d8c8d12e0` (double)
- After dlopen: Same addresses continue to be used
- **This suggests proper STD_GNU_UNIQUE behavior for template statics**

### Inline Function Static Variables  
- **Inconsistent**: Separate memory locations created
- Creates data inconsistency and potential bugs

## Conclusions

1. **STD_GNU_UNIQUE symbols work correctly for template functions** - their static variables are properly shared between executable and dlopen'd library.

2. **Inline function static variables are NOT properly unified** - this creates a serious issue where the same logical static variable exists in multiple memory locations.

3. **-fvisibility settings do NOT resolve the duplication issue** - they only affect symbol export visibility, not the fundamental problem of static variable duplication.

4. **Static inline functions behave differently** - they create separate instances even within the same address space.

## Implications

This experiment demonstrates a critical issue where dlopen can break the expected behavior of static variables in inline functions, potentially leading to:
- Data inconsistency
- Logic errors
- Hard-to-debug issues in applications using dlopen with libraries containing inline functions

The STD_GNU_UNIQUE mechanism works for template instantiations but appears insufficient for regular inline function static variables.

## Multi-Library Experiment Results

### Key Discovery: Shared Symbol Resolution Between Libraries

The second experiment with two dynamically loaded libraries (`libtest.so` and `libtest2.so`) reveals **crucial new behavior**:

**Static Variables Are Shared Between Dynamically Loaded Libraries:**
- Library1 inline static counter: `0x7f0aec0941dc` (values: 1→4)
- Library2 inline static counter: **Same address** `0x7f0aec0941dc` (values: 2→3)
- Template function static variables: **Same addresses** continue incrementing

**Evidence of Proper STD_GNU_UNIQUE Behavior:**
1. **Between dlopen'd libraries**: Static variables are properly unified and shared
2. **Template functions**: Always share static variables correctly (even with main executable)
3. **Regular inline functions**: Share correctly between dlopen'd libraries

### Three-Way Memory Spaces

The experiment reveals **three distinct memory spaces** for static variables:

1. **Main executable space**: `0x55dac6043xxx` addresses
2. **dlopen library space**: `0x7f0aec094xxx` addresses  
3. **Shared between libraries**: Libraries 1 and 2 share the same dlopen space

### Static Inline Functions: Different Behavior

**Static inline functions show separate instances even within dlopen space:**
- Library1: `0x7f0aec0941d0` 
- Library2: `0x7f0aec08c1d0` (different address!)

This confirms that `static inline` creates truly separate instances per compilation unit.

## Refined Conclusions

1. **STD_GNU_UNIQUE works correctly WITHIN the same symbol resolution context** (between dlopen'd libraries)

2. **The main issue is the separation between main executable and dlopen'd libraries** - they exist in separate symbol resolution contexts

3. **Template functions are the exception** - they properly share static variables across ALL contexts, demonstrating that STD_GNU_UNIQUE can work when properly implemented

4. **Static inline functions behave as expected** - they create separate instances per compilation unit by design

5. **The core problem**: Executables and dlopen'd libraries don't share the same symbol resolution table for regular inline function static variables, but they do for template function static variables