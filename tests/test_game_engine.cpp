
#include "campus/GameEngine.h"
#include "campus/ConsoleUI.h"
#include <cassert>
#include <iostream>
#include <sstream>

using namespace campus;
using nlohmann::json;

int main() {

    // 使用簡短的學期設定，方便測試
    const Config cfg(json{
        {"rules", {
            {"weeks", 2},
            {"daysPerWeek", 2},
            {"apPerDay", 1}
        }},
        {"events", {{"chance", 0.0}}}
    });

    Rng rng(42);

    SaveManager save("test_game_engine_save.json");
    save.remove();

    // Test 1: 完整遊玩一個學期
    {
        std::istringstream in("1\n1\n1\n1\n1\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(cfg, ui, rng, save);

        assert(game.run() == 0);

        assert(game.player().totalDay() == 4);
        assert(game.player().getAcademic() == 62);
        assert(game.player().getHealth() == 68);
        assert(game.player().getStress() == 40);
        assert(game.player().getSocial() == 24);

        assert(out.str().find("平凡畢業")
               != std::string::npos);

        assert(!save.exists());
    }

    std::cout << "[PASS] Complete semester\n";

    // Test 2: 每週自動存檔與中途離開
    {
        std::istringstream in("1\n1\n1\nq\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(cfg, ui, rng, save);

        assert(game.run() == 0);
        assert(save.exists());

        Player loaded;
        assert(save.load(loaded));

        assert(loaded.week() == 2);
        assert(loaded.day() == 1);
        assert(loaded.getAcademic() == 51);
        assert(loaded.getHealth() == 74);
    }

    std::cout << "[PASS] Weekly autosave and quit\n";

    // Test 3: 讀檔並繼續遊戲
    {
        std::istringstream in("2\n1\n1\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(cfg, ui, rng, save);

        assert(game.run() == 0);
        assert(game.player().totalDay() == 4);
        assert(game.player().getAcademic() == 62);

        assert(out.str().find("平凡畢業")
               != std::string::npos);

        assert(!save.exists());
    }

    std::cout << "[PASS] Resume saved game\n";

    // Test 4: 隨機事件與延後小考結算
    {
        Config quizCfg(json{
            {"rules", {
                {"weeks", 2},
                {"daysPerWeek", 1},
                {"apPerDay", 1},
                {"weeklyDecay", 0}
            }},
            {"player", {{"academic", 60}}},
            {"events", {{"chance", 1.0}}}
        });

        std::istringstream in("1\n0\n1\n0\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(quizCfg, ui, rng, save);

        game.startNewGame();

        assert(game.play() != nullptr);
        assert(game.player().getAcademic() == 65);

        assert(out.str().find("突擊小考及格了")
               != std::string::npos);
    }

    std::cout << "[PASS] Event and delayed quiz\n";

    // Test 5: 提前結局——過勞住院
    {
        std::istringstream in("0\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(cfg, ui, rng, save);

        game.startNewGame();

        game.player().stats().setHealth(5);
        game.player().stats().setStress(100);

        assert(save.save(game.player()));

        const Ending* ending = game.play();

        assert(ending != nullptr);
        assert(ending->getTitle() == "過勞住院");

        assert(game.player().totalDay() == 0);
        assert(!save.exists());
    }

    std::cout << "[PASS] Early hospital ending\n";

    // Test 6: 提前結局——崩潰休學
    {
        std::istringstream in("0\n0\n0\n0\n");
        std::ostringstream out;
        ConsoleUI ui(in, out);

        GameEngine game(cfg, ui, rng, save);

        game.startNewGame();
        game.player().stats().setStress(100);

        const Ending* ending = game.play();

        assert(ending != nullptr);
        assert(ending->getTitle() == "崩潰休學");

        assert(game.player().maxStressWeeks() == 2);
        assert(game.player().getHealth() == 60);
        assert(!save.exists());
    }

    std::cout << "[PASS] Burnout ending\n";

    std::cout << "All GameEngine tests passed!\n";

    return 0;
}
