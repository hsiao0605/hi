# 大學生存日記 Campus Survival

**Advanced Object-Oriented Programming (AOOP) Final Project**

一款使用 C++17 與物件導向設計開發的回合制文字養成遊戲。

玩家將扮演一位大學生，在為期 16 週的學期中，分配有限的時間與資源，平衡學業、健康、壓力與社交，應付各種隨機事件，最終迎向不同的人生結局。

> 大學生活不是只有讀書，而是在有限的時間內，找到適合自己的生活方式。

## 1. 遊戲特色

- 四項核心數值：學業、健康、壓力、社交。
- 金錢與行動點管理。
- 六種可選擇的日常行動。
- 三種依照玩家狀態加權抽選的隨機事件。
- 七種不同的遊戲結局。
- 每週自動存檔與讀檔。
- JSON 遊戲數值設定與難度調整。
- 六種 AI Bot 遊玩策略與數值平衡模擬器。
- CMake、CTest 與 GitHub Actions 自動化測試。

## 2. 遊戲規則

正式遊戲共 16 週，每週 5 天，每天有 3 點行動點（AP）。

每天依序進行：

1. 早上：重設行動點、結算到期小考、抽選隨機事件。
2. 白天：玩家選擇並執行行動。
3. 晚上：更新熬夜紀錄與高壓懲罰，進行每日結算。
4. 每週結束：數值自然衰減、週結算及自動存檔。
5. 學期結束或觸發提前結局：顯示遊戲結果。

### 日常行動

| 編號 | 行動 | 預設效果 |
|---|---|---|
| 1 | 讀書 | 學業 +8、壓力 +5、健康 -3 |
| 2 | 熬夜讀電子學 | 學業 +15、壓力 +12、健康 -10 |
| 3 | 睡覺 | 健康 +15、壓力 -10 |
| 4 | 打工 | 金錢 +150、健康 -8、壓力 +6 |
| 5 | 參加社團 | 社交 +10、壓力 -4、健康 -5 |
| 6 | 出去玩 | 社交 +12、壓力 -12、學業 -4、金錢 -100 |
| 0 | 結束今天 | 提前進入每日結算 |
| q | 離開遊戲 | 保留上次週末存檔 |

每種行動預設消耗 1 AP，部分行動具有額外的健康或金錢限制。

讀書效率會受到難度與壓力影響，連續熬夜可能造成額外健康損失，參加社團則有機會獲得額外社交加成。

### 隨機事件

- 突擊小考：安排一週後的小考，依當時學業數值決定是否及格。
- 朋友邀約：選擇接受或拒絕邀約，影響社交、學業、壓力與行動點。
- Deadline：選擇趕工或重新分配時間，承擔不同的數值代價。

事件發生機率與抽選權重可透過 JSON 設定調整。

### 七種遊戲結局

| 優先順序 | 結局 | 預設觸發條件 |
|---|---|---|
| 1 | 過勞住院 | 健康歸零 |
| 2 | 崩潰休學 | 連續兩次週末結算時壓力達到 100 |
| 3 | 被當退學 | 期末學業低於 40 |
| 4 | 學霸畢業 | 學業 ≥ 85，壓力低於 60 |
| 5 | 社交達人 | 社交 ≥ 85，學業 ≥ 60 |
| 6 | 平衡人生 | 學業、健康、社交 ≥ 55，壓力 ≤ 45 |
| 7 | 平凡畢業 | 不符合其他結局 |

過勞住院與崩潰休學可在學期中提前觸發，其餘結局於學期末判定。

同時符合多種結局時，依照優先順序選擇第一個符合條件的結局。

## 3. 開發環境

- C++17
- GCC / g++ 或其他支援 C++17 的編譯器
- CMake 3.16 以上
- Git / GitHub
- Windows：VS Code + MSYS2 UCRT64 MinGW
- Linux：GCC + CMake
- nlohmann/json（已包含於專案的 include 目錄）

測試使用 C++ assert 與 CTest，無須另外安裝 GoogleTest。

## 4. 編譯與執行

### Windows（PowerShell）

在專案根目錄執行：

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path

cmake -S . -B build -G "MinGW Makefiles"
cmake --build build -j 4
```

執行正式遊戲：

```powershell
chcp 65001
.\build\campus_survival.exe
```

### Linux / Ubuntu

```bash
sudo apt install g++ cmake

cmake -S . -B build
cmake --build build -j 4

./build/campus_survival
```

請在專案根目錄執行遊戲，以便讀取 balance.json。

### 命令列參數

| 參數 | 功能 |
|---|---|
| --seed N | 指定亂數種子 |
| --config PATH | 指定遊戲設定檔 |
| --save PATH | 指定存檔位置 |
| --help | 顯示使用說明 |

### 期末展示版本

展示版縮短為 2 週、每週 2 天、每天 2 AP，並提高小考事件發生機率，以方便展示完整遊戲流程。

Windows：

```powershell
.\build\campus_survival.exe --config balance_demo.json --seed 42 --save build/demo_save.json
```

Linux：

```bash
./build/campus_survival --config balance_demo.json --seed 42 --save build/demo_save.json
```

展示版使用獨立存檔，避免覆蓋正式遊戲的進度。

## 5. 存檔機制

- 每週結束後自動將下一週的起始進度儲存至 save.json。
- 主選單可選擇開始新遊戲、繼續遊戲或離開。
- 中途離開時保留最近一次週末存檔，未存檔的當週進度不會保留。
- 開始新遊戲或觸發任何結局後，會移除該局使用的存檔。
- 存檔使用 JSON 格式，並包含版本及資料驗證機制。
- 模擬器使用空存檔路徑停用存讀檔。

## 6. 專案架構

```text
Campus Survival/
├── .github/
│   └── workflows/
│       └── ci.yml
├── include/
│   ├── campus/           # Class 標頭檔
│   └── nlohmann/         # JSON 函式庫
├── src/                  # 14 個核心模組
├── tests/                # 14 份測試程式
├── main.cpp              # 正式遊戲入口
├── simulate.cpp          # 數值平衡模擬器
├── balance.json          # 正式遊戲設定
├── balance_demo.json     # 短版展示設定
├── CMakeLists.txt
├── .gitignore
└── README.md
```

### 核心模組

| 模組 | 功能 |
|---|---|
| Stats | 玩家數值管理與通知 |
| Player | 玩家狀態、金錢、時間及待處理事件 |
| Config | JSON 設定讀取與預設值 |
| Rng | 亂數生成及加權抽樣 |
| SaveManager | 存讀檔及資料驗證 |
| Action | 行動抽象類別 |
| Actions | 六種具體行動 |
| ActionFactory | 行動建立及註冊 |
| StudyStrategy | 可替換的讀書效率策略 |
| Events | 三種具體事件 |
| EventManager | 事件管理、抽選與小考結算 |
| EndingEvaluator | 結局優先順序及判定 |
| ConsoleUI | 文字介面與輸入處理 |
| GameEngine | 完整遊戲流程控制 |

## 7. 物件導向設計

### Encapsulation（封裝）

Stats 與 Player 管理玩家內部狀態，透過公開函式修改數值，避免其他模組直接操作內部資料。

### Inheritance & Polymorphism（繼承與多型）

Action、GameEvent、Ending 與 IUserInterface 提供共用的抽象介面，讓不同子類別具有各自的實作。

### Factory Pattern（工廠模式）

ActionFactory 統一管理具體行動的建立，讓 GameEngine 不需要直接依賴每一種行動類別。

### Strategy Pattern（策略模式）

StudyStrategy 將讀書效率的計算方式獨立出來，可依照遊戲難度選擇不同策略。

### Observer Pattern（觀察者模式）

Stats 在數值發生變化時通知 Observer，ConsoleUI 因此能即時顯示玩家數值的變動。

### Template Method Pattern（樣板方法模式）

Action::perform() 統一規範條件檢查、扣除行動點及執行效果的流程，各子類別只需實作自己的行動效果。

### Dependency Injection（依賴注入）

GameEngine 接收外部提供的 IUserInterface、Rng 與 SaveManager，使遊戲邏輯與操作介面分離。

正式遊戲使用 ConsoleUI，數值模擬器使用 BotUI，兩者共用相同的核心遊戲引擎。

## 8. 自動化測試

專案使用 CTest 管理單元測試與整合測試。

```bash
ctest --test-dir build --output-on-failure
```

測試範圍包含：

- 玩家數值及邊界限制。
- JSON 設定與亂數系統。
- 存讀檔及停用存檔機制。
- 六種行動及行動工廠。
- 讀書策略。
- 隨機事件與延後小考。
- 七種結局及優先順序。
- ConsoleUI 輸入驗證。
- GameEngine 完整遊戲流程。

GitHub Actions 會在程式碼更新時自動建置專案並執行測試。

## 9. 數值平衡模擬

為了驗證不同遊玩策略對結局的影響，設計 BotUI 模擬六種玩家策略。

Windows：

```powershell
.\build\simulate.exe --runs 200 --config balance.json --seed 42
```

Linux：

```bash
./build/simulate --runs 200 --config balance.json --seed 42
```

每種策略模擬 200 局，總計 1,200 局。

### 模擬結果

| 策略 | 學霸畢業 | 平衡人生 | 社交達人 | 平凡畢業 | 被當退學 | 崩潰休學 | 過勞住院 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 只熬夜 | 0 | 0 | 0 | 22 | 0 | 92 | 86 |
| 只讀書 | 0 | 0 | 0 | 1 | 0 | 199 | 0 |
| 學霸策略 | 63 | 0 | 0 | 137 | 0 | 0 | 0 |
| 平衡策略 | 22 | 87 | 91 | 0 | 0 | 0 | 0 |
| 社交策略 | 10 | 0 | 162 | 28 | 0 | 0 | 0 |
| 隨機亂玩 | 69 | 0 | 19 | 0 | 1 | 0 | 111 |
| 合計 | 164 | 87 | 272 | 188 | 1 | 291 | 197 |

### 結果分析

- 只讀書策略有 99.5% 的模擬結果為崩潰休學。
- 只熬夜策略有 89% 的模擬結果為休學或住院。
- 學霸策略全部順利完成學期，其中 31.5% 達成學霸畢業。
- 平衡策略全部順利完成學期，其中 43.5% 達成平衡人生。
- 社交策略有 81% 達成社交達人。
- 七種結局皆在模擬過程中成功出現。

這些結果顯示，玩家採取的策略會影響遊戲結局，也反映本遊戲鼓勵適度休息與平衡生活的核心理念。

以上數據為特定機器人策略及設定下的模擬結果，不代表真實玩家的結局機率。

## 10. 未來擴充方向

- 新增更多日常行動與隨機事件。
- 增加不同科系及難度設定。
- 持續調整遊戲數值平衡。
- 開發圖形化操作介面（GUI）。
- 新增更多角色、成就與遊戲結局。

## 結語

Campus Survival 不僅是一款文字養成遊戲，也是將物件導向程式設計、設計模式、模組化開發、自動化測試與團隊協作整合至實際專題的成果。