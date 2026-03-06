# 實驗4: dlmopen 命名空間隔離測試

## 實驗目的
比較 `dlopen` 和 `dlmopen` 在符號可見性和命名空間隔離方面的差異，特別是 `-rdynamic` 對符號互換(symbol interposition)的影響。

## 關鍵概念

### dlopen vs dlmopen

#### dlopen(RTLD_GLOBAL)
- **行為**: 將共享庫載入到全域命名空間
- **符號可見性**: 可透過 `-rdynamic` 看到主程式的符號
- **狀態共享**: 與主程式共享靜態實例
- **互換風險**: 可能發生意外的符號互換

#### dlmopen(LM_ID_NEWLM)
- **行為**: 建立隔離的命名空間
- **符號隔離**: 無法看到主程式的符號（理論上）
- **狀態隔離**: 獨立的靜態實例
- **安全性**: 避免意外的符號互換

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

## 實驗結果分析

### 測試場景1: 無 visibility 限制

#### dlopen(RTLD_GLOBAL) 結果:
- ✅ 共享庫能看到主程式符號 (`_ZN6Logger7loader_E`, `main`)
- ✅ Logger 實例共享 (use_count: 2→3)
- ✅ 狀態連續性：ENGINE 能看到 LOADER

#### dlmopen(LM_ID_NEWLM) 結果:
- ❌ **實際上仍能看到主程式符號** (意外發現)
- ❌ 建立獨立的 Logger 實例
- ❌ ENGINE 看不到 LOADER (namespace isolation)

### 測試場景2: visibility=hidden

#### dlopen(RTLD_GLOBAL) 結果:
- ❌ 共享庫看不到主程式符號 (符號被隱藏)
- ❌ 建立獨立的 Logger 實例
- ❌ ENGINE 看不到 LOADER

#### dlmopen(LM_ID_NEWLM) 結果:
- ❌ 共享庫看不到主程式符號 (符號被隱藏)
- ❌ 建立完全獨立的 Logger 實例
- ❌ ENGINE 看不到 LOADER

## 重要發現

### 1. dlmopen 符號隔離的限制
```
預期: dlmopen 應該完全隔離符號
實際: 在我們的測試中，dlmopen 仍能通過 dlsym(NULL) 看到主程式符號
原因: dlsym(NULL) 總是搜索全域符號表，不受命名空間限制
```

### 2. 真正的隔離指標
```
地址差異分析:
- dlopen:   Loader: 0x560a948d52d0 → 0x560a948d52d0 (相同實例)
- dlmopen:  Loader: 0x55a88b7f82d0 → 0x7fde1742b3a0 (不同實例)
```

### 3. visibility=hidden 的影響
```
無 visibility 限制:
- 主程式符號透過 -rdynamic 導出
- dlopen 可以互換符號

有 visibility=hidden:
- 主程式符號被隱藏
- 即使用 dlopen 也無法互換
```

## 實際應用場景

### 使用 dlopen 的情況
- 需要與主程式共享狀態
- 插件需要訪問主程式的 API
- 傳統的動態載入模式

### 使用 dlmopen 的情況
- 需要完全隔離的執行環境
- 避免符號衝突
- 載入可能有命名衝突的庫
- 沙箱環境

### 使用 visibility=hidden 的情況
- 需要嚴格的符號控制
- 防止意外的符號互換
- 減少動態鏈接開銷
- 提高安全性

## 實驗結論

1. **dlmopen 提供實例隔離**，但不能完全阻止符號查找
2. **visibility=hidden 是更有效的符號隔離機制**
3. **-rdynamic + dlopen 組合容易造成意外互換**
4. **真正的隔離需要 dlmopen + visibility=hidden 組合使用**

## 安全建議

1. 對於安全敏感的應用，使用 `visibility=hidden`
2. 只有必要的符號才標記為 `visibility("default")`
3. 考慮使用 dlmopen 進行插件隔離
4. 謹慎使用 `-rdynamic`，只在確實需要符號導出時使用