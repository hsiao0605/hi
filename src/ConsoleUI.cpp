
#include "campus/ConsoleUI.h"
#include <algorithm>
#include <sstream>

namespace campus {

// 共用的輸入檢查函式
namespace {

bool parseNumber(const std::string& line, int& value) {
    std::istringstream input(line);
    char extra;

    return (input >> value) && !(input >> extra);
}

bool isQuit(const std::string& line) {
    std::istringstream input(line);
    std::string word, extra;

    return (input >> word) &&
           (word == "q" || word == "Q") &&
           !(input >> extra);
}

}

// ==================================================
// 1. 讀取玩家輸入
// ==================================================

bool ConsoleUI::readLine(std::string& line) {
    out_ << "> " << std::flush;
    return static_cast<bool>(std::getline(in_, line));
}

// ==================================================
// 2. 產生數值進度條
// ==================================================

std::string ConsoleUI::bar(int value, int width) {

    value = std::clamp(value, 0, 100);
    width = std::max(0, width);

    int filled = static_cast<int>(
        1LL * value * width / 100
    );

    return "[" + std::string(filled, '#') +
           std::string(width - filled, '.') + "]";
}

// ==================================================
// 3. 顯示玩家目前數值
// ==================================================

void ConsoleUI::printStatus(const Player& p) {

    out_ << "學業 " << bar(p.getAcademic())
         << ' ' << p.getAcademic() << "/100\n"

         << "健康 " << bar(p.getHealth())
         << ' ' << p.getHealth() << "/100\n"

         << "壓力 " << bar(p.getStress())
         << ' ' << p.getStress() << "/100\n"

         << "社交 " << bar(p.getSocial())
         << ' ' << p.getSocial() << "/100\n"

         << "金錢：" << p.getMoney()
         << "　剩餘行動點："
         << p.getActionPoints() << '\n';
}

// ==================================================
// 4. Observer：顯示數值變化
// ==================================================

void ConsoleUI::onStatChanged(
    const std::string& label,
    int oldValue, int newValue) {

    out_ << "  " << label << "："
         << oldValue << " -> "
         << newValue << '\n';
}

// ==================================================
// 5. 遊戲主選單
// ==================================================

MainMenuChoice ConsoleUI::showMainMenu(bool hasSave) {

    out_ << "\n===== 大學生存日記 =====\n"
         << "1. 開始新遊戲\n"
         << "2. 繼續遊戲"
         << (hasSave ? "" : "（沒有存檔）") << '\n'
         << "0. 離開遊戲\n";

    std::string line;

    while (readLine(line)) {

        if (isQuit(line))
            return MainMenuChoice::Quit;

        int choice;

        if (parseNumber(line, choice)) {

            if (choice == 1)
                return MainMenuChoice::NewGame;

            if (choice == 2 && hasSave)
                return MainMenuChoice::Continue;

            if (choice == 0)
                return MainMenuChoice::Quit;
        }

        showMessage("請輸入可用的選項。");
    }

    return MainMenuChoice::Quit;
}

// ==================================================
// 6. 顯示一般訊息
// ==================================================

void ConsoleUI::showMessage(const std::string& msg) {
    out_ << msg << '\n';
}

// ==================================================
// 7. 每天開始
// ==================================================

void ConsoleUI::showDayStart(const Player& p) {

    out_ << "\n===== 第 " << p.week()
         << " 週・第 " << p.day()
         << " 天 =====\n";

    printStatus(p);
}

// ==================================================
// 8. 顯示隨機事件
// ==================================================

void ConsoleUI::showEvent(const GameEvent& e) {

    out_ << "\n【隨機事件】"
         << e.getTitle() << '\n'
         << e.getDescription() << '\n';
}

// ==================================================
// 9. 選擇事件選項
// ==================================================

int ConsoleUI::chooseEventOption(const GameEvent& e) {

    const auto choices = e.getChoices();

    if (choices.empty())
        return kQuit;

    for (std::size_t i = 0; i < choices.size(); ++i) {

        out_ << i + 1 << ". "
             << choices[i] << '\n';
    }

    out_ << "q. 離開遊戲\n";

    std::string line;

    while (readLine(line)) {

        if (isQuit(line))
            return kQuit;

        int choice;

        if (parseNumber(line, choice) &&
            choice >= 1 &&
            static_cast<std::size_t>(choice)
                <= choices.size()) {

            return choice - 1;
        }

        showMessage("請輸入有效的事件選項。");
    }

    return kQuit;
}

// ==================================================
// 10. 選擇行動
// ==================================================

int ConsoleUI::chooseAction(
    const Player& p,
    const std::vector<const Action*>& actions) {

    out_ << "\n【行動選單】剩餘行動點："
         << p.getActionPoints() << '\n';

    for (std::size_t i = 0; i < actions.size(); ++i) {

        const Action* action = actions[i];

        if (!action)
            continue;

        out_ << i + 1 << ". "
             << action->getName()
             << "（" << action->getCost() << " AP） "
             << action->describe();

        if (!action->canDo(p)) {
            out_ << " [目前不可執行]";
        }

        out_ << '\n';
    }

    out_ << "0. 結束今天\n"
         << "q. 離開遊戲\n";

    std::string line;

    while (readLine(line)) {

        if (isQuit(line))
            return kQuit;

        int choice;

        if (parseNumber(line, choice)) {

            if (choice == 0)
                return kEndDay;

            if (choice > 0 &&
                static_cast<std::size_t>(choice)
                    <= actions.size()) {

                const Action* action =
                    actions[choice - 1];

                if (action && action->canDo(p)) {
                    return choice - 1;
                }
            }
        }

        showMessage("請選擇目前可執行的行動。");
    }

    return kQuit;
}

// ==================================================
// 11. 每日結算
// ==================================================

void ConsoleUI::showEvening(const Player& p) {

    out_ << "\n【今日結算】\n";

    printStatus(p);
}

// ==================================================
// 12. 每週結算
// ==================================================

void ConsoleUI::showWeekSummary(
    const Player& p,
    const StatSnapshot& weekStart) {

    const auto now = p.snapshot();

    out_ << "\n【本週變化】\n";

    onStatChanged("學業",
        weekStart.academic, now.academic);

    onStatChanged("健康",
        weekStart.health, now.health);

    onStatChanged("壓力",
        weekStart.stress, now.stress);

    onStatChanged("社交",
        weekStart.social, now.social);

    onStatChanged("金錢",
        weekStart.money, now.money);

    printStatus(p);
}

// ==================================================
// 13. 顯示遊戲結局
// ==================================================

void ConsoleUI::showEnding(
    const Ending& e, const Player& p) {

    out_ << "\n===== 遊戲結局 =====\n"
         << e.getTitle() << '\n'
         << e.getDescription() << '\n';

    printStatus(p);
}

} // namespace campus
