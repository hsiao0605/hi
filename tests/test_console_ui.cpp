
#include "campus/ConsoleUI.h"
#include "campus/Actions.h"
#include "campus/Events.h"
#include "campus/Endings.h"
#include <cassert>
#include <iostream>
#include <sstream>

using namespace campus;

int main() {
    Config cfg;

    // 1. 進度條及邊界測試
    assert(ConsoleUI::bar(40, 10) == "[####......]");
    assert(ConsoleUI::bar(-1, 4) == "[....]");
    assert(ConsoleUI::bar(101, 4) == "[####]");
    assert(ConsoleUI::bar(50, 0) == "[]");

    std::cout << "[PASS] Progress bar\n";

    // 2. 主選單：錯誤輸入及沒有存檔
    {
        std::istringstream in("abc\n2\n1abc\n1\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        assert(ui.showMainMenu(false)
               == MainMenuChoice::NewGame);

        assert(out.str().find("請輸入可用的選項")
               != std::string::npos);
    }

    // 3. 繼續遊戲與離開遊戲
    {
        std::istringstream in("2\n0\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        assert(ui.showMainMenu(true)
               == MainMenuChoice::Continue);

        assert(ui.showMainMenu(true)
               == MainMenuChoice::Quit);
    }

    std::cout << "[PASS] Main menu\n";

    // 4. 隨機事件選項
    {
        std::istringstream in("99\n0\n2\nq\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        FriendInviteEvent event(cfg);

        ui.showEvent(event);

        assert(ui.chooseEventOption(event) == 1);
        assert(ui.chooseEventOption(event) == kQuit);

        assert(out.str().find(event.getTitle())
               != std::string::npos);
    }

    std::cout << "[PASS] Event options\n";

    // 5. 行動選項、不可執行的行動
    {
        std::istringstream in("1\n99\n2\n0\nq\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        Player p;
        p.setMoney(0);
        p.resetActionPoints(3);

        PlayAction play(cfg);
        SleepAction sleep(cfg);

        std::vector<const Action*> actions{
            &play, &sleep
        };

        assert(ui.chooseAction(p, actions) == 1);

        assert(ui.chooseAction(p, actions)
               == kEndDay);

        assert(ui.chooseAction(p, actions)
               == kQuit);

        assert(out.str().find("目前不可執行")
               != std::string::npos);

        // UI 只負責選擇，不應扣除行動點
        assert(p.getActionPoints() == 3);
    }

    std::cout << "[PASS] Action options\n";

    // 6. 輸入結束時避免無限迴圈
    {
        std::istringstream in("");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        Player p;
        PopQuizEvent event(cfg);

        assert(ui.showMainMenu(false)
               == MainMenuChoice::Quit);

        assert(ui.chooseEventOption(event) == kQuit);
        assert(ui.chooseAction(p, {}) == kQuit);
    }

    std::cout << "[PASS] EOF handling\n";

    // 7. Observer 及結算畫面
    {
        std::istringstream in("");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        Player p;
        p.addObserver(&ui);

        const auto start = p.snapshot();

        ui.showDayStart(p);

        p.addHealth(-5);

        assert(out.str().find("80 -> 75")
               != std::string::npos);

        ui.showEvening(p);
        ui.showWeekSummary(p, start);

        OrdinaryEnding ending;
        ui.showEnding(ending, p);

        assert(out.str().find("今日結算")
               != std::string::npos);

        assert(out.str().find("本週變化")
               != std::string::npos);

        assert(out.str().find(ending.getTitle())
               != std::string::npos);

        p.clearObservers();
    }

    std::cout << "[PASS] Observer and displays\n";
    std::cout << "All ConsoleUI tests passed!\n";

    return 0;
}
