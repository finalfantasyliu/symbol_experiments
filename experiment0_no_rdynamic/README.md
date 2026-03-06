# 實驗1: 基本 shared_ptr 地址測試

## 實驗目的
測試在使用 `-rdynamic` 但無任何 visibility 限制的情況下，shared_ptr 靜態變量是否會在主程序和共享庫之間共享。

## 編譯和運行
```bash
mkdir build && cd build
cmake ..
make
./main
```

## 關鍵概念

### dlopen 函數族詳解

#### dlopen()
```cpp
void* dlopen(const char* filename, int flags);
```
- **filename**: 共享庫路徑，NULL 表示主程序
- **flags**: 加載標誌
  - `RTLD_LAZY`: 延遲綁定
  - `RTLD_NOW`: 立即解析所有符號
  - `RTLD_GLOBAL`: 符號全局可見
  - `RTLD_LOCAL`: 符號局部可見（默認）

#### dlsym()
```cpp
void* dlsym(void* handle, const char* symbol);
```
- **handle**: dlopen 返回的句柄
- **symbol**: 符號名稱（函數名或變量名）
- **返回值**: 符號地址，失敗返回 NULL

#### dlerror()
```cpp
char* dlerror(void);
```
- 返回最後一次錯誤信息
- 調用後會清除錯誤狀態
- 無錯誤時返回 NULL

### -rdynamic 的作用
- 讓主程序的符號在運行時對動態加載的庫可見
- 相當於 `--export-dynamic` 鏈接選項
- 允許共享庫通過 dlsym 訪問主程序的符號

## 預期結果
1. **符號導出**: 主程序的 Logger 靜態成員應該可見
2. **地址共享**: Engine 應該能看到主程序創建的 Loader
3. **引用計數**: shared_ptr 的 use_count 應該反映實際共享情況

## 核心測試點
- Logger::loader_, Logger::engine_ 等靜態成員的符號可見性
- shared_ptr 實例是否真正共享（地址相同）
- 跨模組的 Logger 創建是否影響其他模組的實例