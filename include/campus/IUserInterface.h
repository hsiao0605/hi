#pragma once
// 使用者介面層的抽象介面。GameEngine 只認得這個介面,
// 所以 ConsoleUI 之後可以換成 Qt / SFML 圖形介面,遊戲邏輯完全不用動。
#include <string>
#include <vector>
#include "campus/Action.h"
#include "campus/Ending.h"
#include "campus/GameEvent.h"
#include "campus/Observer.h"
#include "campus/Player.h"

namespace campus {

constexpr int kEndDay = -1;  // chooseAction 的特殊回傳值:結束這一天
constexpr int kQuit = -2;    // chooseAction 的特殊回傳值:離開遊戲

enum class MainMenuChoice { NewGame, Continue, Quit };

// 同時是 StatsObserver:數值一變,介面就會收到通知
class IUserInterface : public StatsObserver {
public:
    ~IUserInterface() override = default;

    virtual MainMenuChoice showMainMenu(bool hasSave) = 0;
    virtual void showMessage(const std::string& msg) = 0;
    virtual void showDayStart(const Player& p) = 0;
    virtual void showEvent(const GameEvent& e) = 0;
    virtual int chooseEventOption(const GameEvent& e) = 0;  // 回傳選項索引(從 0)
    // 回傳 actions 的索引,或 kEndDay / kQuit
    virtual int chooseAction(const Player& p, const std::vector<const Action*>& actions) = 0;
    virtual void showEvening(const Player& p) = 0;
    virtual void showWeekSummary(const Player& p, const StatSnapshot& weekStart) = 0;
    virtual void showEnding(const Ending& e, const Player& p) = 0;
};

}  // namespace campus
