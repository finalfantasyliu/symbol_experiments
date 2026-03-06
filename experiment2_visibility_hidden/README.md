# 實驗2: visibility=hidden 對符號導出的影響

## 實驗目的
測試 `-fvisibility=hidden` 編譯選項如何影響符號的可見性和跨模組共享行為。

## 編譯和運行
```bash
mkdir build && cd build
cmake ..
make
./main
```

## 關鍵概念

### -fvisibility=hidden 的影響

#### 符號可見性控制
```cpp
// 默認情況下所有符號都隱藏
class MyClass { }; // 隱藏

// 明確標記為可見
__attribute__((visibility("default"))) 
class PublicClass { }; // 可見
```

#### 函數可見性
```cpp
// 隱藏的函數
void hidden_function() { }

// 可見的函數
__attribute__((visibility("default"))) 
void public_function() { }

// extern "C" 也需要明確標記
extern "C" {
    __attribute__((visibility("default"))) 
    void c_function() { }
}
```

### 與 -rdynamic 的交互
- `-rdynamic` 導出符號到動態符號表
- `-fvisibility=hidden` 控制哪些符號被導出
- 隱藏的符號即使有 `-rdynamic` 也不會被導出

### 符號隔離的好處
1. **安全性**: 防止意外的符號衝突
2. **性能**: 減少動態符號表大小
3. **維護性**: 清楚的 API 邊界

## 預期結果

### 符號導出測試
- 大部分 Logger 符號應該顯示 "HIDDEN"
- 只有明確標記的符號才能被 dlsym 找到

### 跨模組共享測試
- Engine 應該看不到主程序的 Loader
- static 成員變量應該在各模組中獨立存在
- shared_ptr 不應該跨模組共享

### 錯誤處理
- 如果 lib_print_info 沒有正確標記，dlsym 會失敗
- dlerror() 會返回明確的錯誤信息

## 對比實驗1
與實驗1相比，這個實驗應該展現：
1. 符號完全隔離
2. 無跨模組共享
3. 更安全的模組邊界