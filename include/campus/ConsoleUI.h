#pragma once
// ConsoleUI:文字介面,顯示數值、事件、選單,並讀取玩家輸入。
#include <iostream>
#include "campus/IUserInterface.h"

namespace campus {

class ConsoleUI : public IUserInterface {
public:
    ConsoleUI(std::istream& in = std::cin, std::ostream& out = std::cout)
        : in_(in), out_(out) {}

    void onStatChanged(const std::string& label, int oldValue, int newValue) override;

    MainMenuChoice showMainMenu(bool hasSave) override;
    void showMessage(const std::string& msg) override;
    void showDayStart(const Player& p) override;
    void showEvent(const GameEvent& e) override;
    int chooseEventOption(const GameEvent& e) override;
    int chooseAction(const Player& p, const std::vector<const Action*>& actions) override;
    void showEvening(const Player& p) override;
    void showWeekSummary(const Player& p, const StatSnapshot& weekStart) override;
    void showEnding(const Ending& e, const Player& p) override;

    static std::string bar(int value, int width = 20);  // 例如 "[########............]"

private:
    void printStatus(const Player& p);
    bool readLine(std::string& line);

    std::istream& in_;
    std::ostream& out_;
};

}  // namespace campus
