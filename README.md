# Terminal Roguelike

用 C 寫的終端機回合制 Roguelike。隨機生成地城，探索、戰鬥、收集物品，一層一層往下。

## 功能

- 隨機生成的房間與走廊
- 視野系統（只看得到視線內的格子，走過的地方會留下記憶）
- 回合制戰鬥：物理攻擊、魔法攻擊、防禦、使用物品、逃跑
- 背包與商店
- 樓梯換層

## 操作方式

**探索**

| 按鍵 | 動作 |
|---|---|
| `w` `a` `s` `d` | 上、左、下、右移動 |
| `b` | 打開背包 |
| `q` | 離開遊戲 |
| 走到怪物（`M`） | 進入戰鬥 |
| 走到商店（`$`） | 進入商店 |
| 走到樓梯 (`<`) | 出現確認選單 |

**戰鬥**

| 按鍵 | 指令 |
|---|---|
| `1` | 物理攻擊 |
| `2` | 魔法攻擊（消耗 MP） |
| `3` | 防禦（提高防禦力，持續到對方行動結束） |
| `4` | 使用背包內的物品 |
| `5` | 逃跑 |

按錯鍵不會消耗回合。

**背包確認**

| 按鍵 | 動作 |
|---|---|
| `1` | 使用回血藥水 |
| `2` | 使用回魔藥水 |
| `3` | 離開 |

**商店確認**

| 按鍵 | 動作 |
|---|---|
| `1` | 購買回血藥水 |
| `2` | 購買回魔藥水 |
| `3` | 離開 |

**樓梯確認**

| 按鍵 | 動作 |
|---|---|
| `1` | 前往下一層 |
| `2` | 取消 |

> 背包與商店的按鍵請依實際程式補充：`TODO`

## 地圖符號

| 符號 | 意思 |
|---|---|
| `@` | 玩家 |
| `#` | 牆 |
| `.` | 地板 |
| `M` | 怪物 |
| `$` | 商店 |
| `<` | 樓梯 |

## 編譯

### 需求

- Windows
- [MSYS2](https://www.msys2.org)，安裝在預設路徑 `C:\msys64`
- 在 MSYS2 UCRT64 終端機安裝套件：

  ```
  pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-pdcurses
  ```

- 把 `C:\msys64\ucrt64\bin` 加入系統 PATH，重開 PowerShell 後確認：

  ```
  gcc --version
  ```

測試環境：PDCurses 4.5.4

### 編譯（PowerShell）

在專案根目錄執行：

```
gcc (Get-ChildItem src\*.c).FullName -I.\include\ -IC:/msys64/ucrt64/include/pdcurses -o main.exe -lpdcurses
```

| 選項 | 作用 |
|---|---|
| `-I.\include\` | 專案自己的標頭檔（`rogue.h`） |
| `-IC:/msys64/ucrt64/include/pdcurses` | PDCurses 的 `curses.h` |
| `-lpdcurses` | 連結 PDCurses |

`PDC_WIDE` 與 `PDC_FORCE_UTF8` 已寫在 `rogue.h`，不需要另外加 `-D`。
指令中的 `Get-ChildItem` 是 PowerShell 語法，cmd 不能用。

### 執行

在 PowerShell 專案根目錄執行：

```
.\main.exe
```

**注意事項：**

本專案使用 PDCurses 動態連結函式庫。執行時需要能找到 `libpdcurses.dll`。

使用 MSYS2 UCRT64 預設安裝路徑時，DLL 位於：

```
C:\msys64\ucrt64\bin\libpdcurses.dll
```

若已將 `C:\msys64\ucrt64\bin` 加入 Windows PATH，通常不需要另外複製 DLL 至專案資料夾。

### 說明

- `PDC_WIDE` 與 `PDC_FORCE_UTF8` 定義在 `include/rogue.h`，要在 `#include <curses.h>` 之前。所有檔案必須透過 `rogue.h` 引入 curses，否則連結時會出現 `undefined reference to 'xxx_x64_4400'`。
- 終端機視窗需要足夠大，地圖為 100 × 25，右側另有資訊欄。

## 專案結構

```
.
├── include/
│   └── rogue.h        共用型別、常數、函式宣告
├── src/
│   ├── main.c         進入點、主迴圈
│   ├── player.c       玩家建立與移動
│   ├── monster.c      怪物建立
│   ├── battle.c       戰鬥規則與流程
│   ├── map.c          地圖與房間生成
│   ├── fov.c          視野計算
│   ├── draw.c         畫面繪製
│   └── ...            背包、商店、樓梯等
└── README.md
```

> 檔案清單請依實際專案調整。

## 設計重點

- **規則與畫面分離**：戰鬥與移動邏輯只改資料，繪製集中在 `draw.c`。
- **模組化**：每個 `.c` 只負責一類事，對外函式宣告在 `rogue.h`，內部函式用 `static`。
- **視野**：使用 Bresenham 直線判斷視線是否被牆擋住。

## 已知問題與待辦

- [ ] 怪物目前以地圖字元 `M` 判斷，沒有獨立的怪物資料
- [ ] 存檔功能
- [ ] 更多怪物種類與物品

