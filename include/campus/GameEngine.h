#pragma once
// GameEngine:遊戲主迴圈,控制每週、每天的流程。
//   早上:隨機事件 → 白天:用行動點做事 → 晚上:結算 → 週末:摘要 + 自動存檔 → 第 16 週後:判定結局
#include <memory>
#include <vector>
#include "campus/ActionFactory.h"
#include "campus/Config.h"
#include "campus/EndingEvaluator.h"
#include "campus/EventManager.h"
#include "campus/IUserInterface.h"
#include "campus/Player.h"
#include "campus/Rng.h"
#include "campus/SaveManager.h"

namespace campus {

class GameEngine {
public:
    // cfg / ui / rng / save 的生命週期都要比 GameEngine 長
    GameEngine(const Config& cfg, IUserInterface& ui, Rng& rng, SaveManager& save);

    // 完整流程:主選單 → 開新遊戲或讀檔 → 玩到結局。回傳 0 表示正常結束
    int run();

    // ---- 下面是 run() 拆開的步驟,測試與模擬器會直接用 ----
    void startNewGame();
    bool loadGame();  // 讀檔失敗回傳 false
    // 從目前狀態玩到結局;玩家中途離開則回傳 nullptr
    const Ending* play();

    Player& player() { return player_; }
    const Player& player() const { return player_; }
    int totalWeeks() const { return weeks_; }

private:
    enum class DayResult { Continue, Ended, Quit };

    DayResult playDay();
    void flushNotes();
    const Ending* checkEarlyEnding();     // 有提早結局就記到 result_ 並回傳
    void endOfWeek(const StatSnapshot& weekStart);

    const Config& cfg_;
    IUserInterface& ui_;
    Rng& rng_;
    SaveManager& save_;

    ActionFactory factory_;
    std::vector<std::unique_ptr<Action>> actions_;
    EventManager events_;
    EndingEvaluator endings_;
    Player player_;

    int weeks_, apPerDay_, burnoutThreshold_, burnoutPenalty_, weeklyDecay_, weeklySocialDecay_;
    const Ending* result_ = nullptr;
};

}  // namespace campus
