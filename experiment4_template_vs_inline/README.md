# 實驗4: Template Static Variable vs Inline Variable 比較

## 實驗目的
深入比較 C++17 inline static variables 和 template static variables 的符號生成機制，特別是 GNU_UNIQUE_SYMBOL 的生成條件。

## 編譯和運行
```bash
mkdir build && cd build
cmake ..
make
./main
```

## 核心問題驗證
本實驗驗證以下關鍵假設：
1. **C++17 inline variables** 是否產生 GNU_UNIQUE_SYMBOL？
2. **Template static variables** 是否產生 GNU_UNIQUE_SYMBOL？  
3. **dlopen/dlclose** 對不同類型符號的影響？

## 測試類型詳解

### 1. C++17 Inline Static Variables
```cpp
class Logger {
    inline static int inline_counter = 0;
    inline static void increment_inline_counter() { ... }
};
```

**預期行為:**
- **符號類型**: 'u' (unique) - GNU_UNIQUE_SYMBOL
- **共享性**: 跨模組共享，全程序唯一
- **地址**: 所有模組中地址相同
- **計數**: 連續累加（主程序：1,2 → 共享庫：3,4）

### 2. Template Class Static Variables
```cpp
template<typename T>
class TemplateWithStatic {
    static int counter;
    static void templateStaticOperation() {
        static int* ptr = nullptr; // function-local static
    }
};
```

**預期行為:**
- **符號類型**: 'l' (local) - 普通符號
- **共享性**: 每個模組獨立實例
- **地址**: 不同模組中地址不同  
- **計數**: 獨立計數（主程序：1,2 → 共享庫：1,2）

### 3. Template Function Static Variables
```cpp
template<typename T>
void templateFunction() {
    static int counter = 0; // function-local static
}
```

**預期行為:**
- **符號類型**: 'l' (local)
- **實例化**: 每個類型 T 產生不同實例
- **模組隔離**: 各模組有獨立副本

### 4. 非模板對照組
```cpp
class NonTemplateWithStatic {
    static int counter;
};

void nonTemplateFunction() {
    static int counter = 0;
}
```

**預期行為:**
- **符號類型**: 'l' (local) - function static 或 'g' (global) - class static
- **行為**: 類似 template static，但沒有模板複雜性

## 符號分析命令

### 檢查符號類型
```bash
# 檢查 inline variable 符號（應該是 'u' 類型）
objdump -t ./main | grep inline_counter
objdump -t ./libuser_lib.so | grep inline_counter

# 檢查 template static 符號（應該是 'l' 類型）
objdump -t ./main | grep Template  
objdump -t ./libuser_lib.so | grep Template

# 檢查動態符號表
nm -D ./main | grep -E '(inline|Template)'
nm -D ./libuser_lib.so | grep -E '(inline|Template)'
```

### 符號類型含義
- **'u'**: unique global (GNU_UNIQUE_SYMBOL) - 保證全程序唯一
- **'l'**: local symbol - 局部於當前編譯單元
- **'w'**: weak symbol - 可被其他定義覆蓋
- **'g'**: global symbol - 普通全局符號

## 預期實驗結果

### Inline Variables (GNU_UNIQUE_SYMBOL)
```
MAIN EXECUTABLE:
INLINE counter: 1 (address: 0x12345)
INLINE counter: 2 (address: 0x12345)

SHARED LIBRARY:  
INLINE counter: 3 (address: 0x12345) ← 相同地址，繼續計數
INLINE counter: 4 (address: 0x12345)
```

### Template Static Variables (Local Symbols)
```
MAIN EXECUTABLE:
TEMPLATE counter: 1 (address: 0x12345)  
TEMPLATE counter: 2 (address: 0x12345)

SHARED LIBRARY:
TEMPLATE counter: 1 (address: 0x67890) ← 不同地址，重新開始
TEMPLATE counter: 2 (address: 0x67890)
```

## 關鍵觀察點

### 1. 地址比較
- **Inline variables**: 所有模組相同地址
- **Template statics**: 不同模組不同地址

### 2. 計數行為
- **Inline variables**: 跨模組連續計數
- **Template statics**: 各模組獨立計數

### 3. dlclose 影響
- **Inline variables**: dlclose 後狀態保持
- **Template statics**: dlclose 後各模組狀態獨立

### 4. 符號可見性
- **-rdynamic**: 影響符號的動態可見性
- **GNU_UNIQUE_SYMBOL**: 特殊的符號解析機制

## 實際意義
這個實驗揭示了為什麼：
1. **spdlog 的 registry 問題**: 如果使用 template static，會有分離問題
2. **C++17 inline variables 的優勢**: 真正的全程序唯一性
3. **符號可見性的複雜性**: 不同符號類型的不同行為
4. **dlopen/dlclose 的影響**: 對不同符號類型的不同影響

這解釋了現代 C++ 庫設計中的許多微妙問題和最佳實踐。