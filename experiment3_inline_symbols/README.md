# 實驗3: inline function/variable 符號共享測試

## 實驗目的
深入測試 C++17 inline static variables 和 inline functions 的符號共享行為，特別是 GNU_UNIQUE_SYMBOL 機制。

## 編譯和運行

### 無 visibility 限制（默認）
```bash
mkdir build && cd build
cmake ..
make
./main
```

### 有 visibility=hidden
```bash
mkdir build && cd build
cmake -DUSE_VISIBILITY_HIDDEN=ON ..
make
./main
```

## 關鍵概念

### C++17 inline static variables
```cpp
inline static int global_counter = 0;
```
**特性:**
- 整個程序保證只有一份實例（ODR - One Definition Rule）
- 編譯器生成 GNU_UNIQUE_SYMBOL（符號類型 'u'）
- 鏈接器會合併所有實例為單一實例
- 即使在不同編譯單元中，也會共享同一地址

### inline functions 行為
```cpp
inline static void increment_counter() { ... }
```
**特性:**
- 可以在多個編譯單元中定義
- 編譯器/鏈接器選擇其中一個實現
- 通常生成 weak symbol（符號類型 'w'）

### GNU_UNIQUE_SYMBOL 機制
- **符號類型**: `u` (unique)
- **目的**: 確保全程序唯一性
- **適用**: C++17 inline variables, 某些模板實例
- **行為**: 即使有 `-fvisibility=hidden`，仍可能被共享

## 符號類型分析

使用以下命令查看符號類型：
```bash
objdump -t ./main | grep -E "(global_counter|increment_counter|dangerous)"
objdump -t ./libuser_lib.so | grep -E "(global_counter|increment_counter|dangerous)"
```

**符號類型含義:**
- `u`: unique global (GNU_UNIQUE_SYMBOL)
- `w`: weak symbol
- `l`: local symbol  
- `g`: global symbol

## 測試場景

### 場景1: 正常符號共享
- **預期**: inline variable 跨模組共享
- **觀察**: 計數器持續累加（1,2 → 3,4）
- **符號**: global_counter 應為 'u' 類型

### 場景2: visibility=hidden 影響
- **預期**: 需要 `__attribute__((visibility("default")))` 才能共享
- **觀察**: 有/無屬性標記的差異
- **符號**: 檢查符號是否仍被導出

### 場景3: function-local static
```cpp
inline static void dangerous_shared_operation() {
    static int* shared_ptr = nullptr; // 這個會共享嗎？
}
```
- **複雜性**: function-local static 的共享行為更複雜
- **風險**: dlclose 後訪問可能導致 segfault

## 危險性演示

### dlclose 後的 segfault
```cpp
Logger::SetCleanupCallback(dangerous_callback); // 指向共享庫代碼
dlclose(handle); // 卸載共享庫
Logger::CallCleanup(); // SEGFAULT! 調用已卸載的代碼
```

**原因:**
1. `dangerous_callback` 位於共享庫地址空間
2. `dlclose` 卸載共享庫，代碼被移除
3. 函數指針變成野指針
4. 調用導致訪問無效內存

## 預期結果對比

### 無 visibility 限制
- inline variables: 完全共享
- inline functions: 共享實現
- 符號: 完全可見

### 有 visibility=hidden
- 未標記符號: 隱藏，各模組獨立
- 標記符號: 仍然共享
- 更安全的模組隔離

## 實際應用影響
這個實驗揭示了現代 C++ 庫（如 spdlog）可能遇到的問題：
1. 意外的跨模組狀態共享
2. dlclose 導致的懸空指針
3. 符號可見性控制的重要性