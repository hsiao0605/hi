
#include "campus/Actions.h"
#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    Config cfg;
    Rng rng(2026);

    // Test 1: 讀書
    {
        Player p;
        p.resetActionPoints(3);

        StudyAction action(cfg, makeStudyStrategy(cfg));

        assert(action.perform(p));
        assert(p.getAcademic() == 48);
        assert(p.getHealth() == 77);
        assert(p.getStress() == 25);
        assert(p.getActionPoints() == 2);

        std::cout << "[PASS] Study\n";
    }

    // Test 2: 高壓力讀書
    {
        Player p;
        p.resetActionPoints(3);
        p.stats().setStress(80);

        StudyAction action(cfg, makeStudyStrategy(cfg));

        assert(action.perform(p));
        assert(p.getAcademic() == 44);
        assert(p.getStress() == 85);

        std::cout << "[PASS] High stress study\n";
    }

    // Test 3: 熬夜
    {
        Player p;
        p.resetActionPoints(3);

        LateNightStudyAction action(cfg);

        assert(action.perform(p));
        assert(p.getAcademic() == 55);
        assert(p.getHealth() == 70);
        assert(p.getStress() == 32);
        assert(p.lateNightToday());

        std::cout << "[PASS] Late night study\n";
    }

    // Test 4: 連續熬夜與健康限制
    {
        Player p;
        p.resetActionPoints(3);
        p.setLateNightStreak(2);

        LateNightStudyAction action(cfg);

        assert(action.perform(p));
        assert(p.getHealth() == 65);

        p.stats().setHealth(29);
        assert(!action.perform(p));
        assert(p.getActionPoints() == 2);
        assert(p.getHealth() == 29);

        std::cout << "[PASS] Late night penalty\n";
    }

    // Test 5: 睡覺
    {
        Player p;
        p.resetActionPoints(3);
        p.stats().setHealth(10);

        SleepAction action(cfg);

        assert(action.perform(p));
        assert(p.getHealth() == 25);
        assert(p.getStress() == 10);
        assert(p.getActionPoints() == 2);

        std::cout << "[PASS] Sleep\n";
    }

    // Test 6: 打工
    {
        Player p;
        p.resetActionPoints(3);

        WorkAction action(cfg);

        assert(action.perform(p));
        assert(p.getMoney() == 650);
        assert(p.getHealth() == 72);
        assert(p.getStress() == 26);

        std::cout << "[PASS] Work\n";
    }

    // Test 7: 社團及隨機加成
    {
        // 設定機率為 100%，確保測試結果固定
        Config clubCfg(nlohmann::json{
            {"actions", {
                {"club", {
                    {"eventChance", 1.0}
                }}
            }}
        });

        Player p;
        p.resetActionPoints(3);

        ClubAction action(clubCfg, rng);

        assert(action.perform(p));
        assert(p.getSocial() == 45);
        assert(p.getHealth() == 75);
        assert(p.getStress() == 16);

        std::cout << "[PASS] Club\n";
    }

    // Test 8: 出去玩及金錢限制
    {
        Player p;
        p.resetActionPoints(3);

        PlayAction action(cfg);

        assert(action.perform(p));
        assert(p.getMoney() == 400);
        assert(p.getAcademic() == 36);
        assert(p.getSocial() == 42);
        assert(p.getStress() == 8);

        p.setMoney(50);

        assert(!action.perform(p));
        assert(p.getMoney() == 50);
        assert(p.getActionPoints() == 2);

        std::cout << "[PASS] Play\n";
    }

    std::cout << "\nAll Actions tests passed!\n";

    return 0;
}
