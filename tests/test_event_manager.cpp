
#include "campus/EventManager.h"
#include <cassert>
#include <iostream>

using namespace campus;
using nlohmann::json;

int main() {
    Rng rng(2026);

    // Test 1: 初始化三種事件
    {
        EventManager manager(Config{}, rng);

        assert(manager.eventCount() == 3);

        std::cout << "[PASS] Event registration\n";
    }

    // Test 2: 事件機率為 0%
    {
        Config cfg(json{
            {"events", {{"chance", 0.0}}}
        });

        EventManager manager(cfg, rng);
        Player p;

        assert(manager.pickEvent(p) == nullptr);

        std::cout << "[PASS] No event\n";
    }

    // Test 3: 事件機率為 100%
    {
        Config cfg(json{
            {"events", {{"chance", 1.0}}}
        });

        EventManager manager(cfg, rng);
        Player p;

        // 第一週、社交不足40，只會抽中小考
        const GameEvent* event = manager.pickEvent(p);

        assert(event != nullptr);
        assert(event->getTitle() == "突擊小考");

        // 執行事件，安排一週後的小考
        event->applyChoice(0, p);

        assert(p.pendingQuizDays().size() == 1);
        assert(p.pendingQuizDays()[0] == 5);

        std::cout << "[PASS] Pick and apply event\n";
    }

    // Test 4: 所有事件權重為 0
    {
        Config cfg(json{
            {"events", {
                {"chance", 1.0},
                {"quiz", {
                    {"baseWeight", 0},
                    {"lowBonus", 0}
                }}
            }}
        });

        EventManager manager(cfg, rng);
        Player p;

        assert(manager.pickEvent(p) == nullptr);

        std::cout << "[PASS] Zero event weights\n";
    }

    // Test 5: 尚未到期的小考
    {
        EventManager manager(Config{}, rng);
        Player p;

        p.addPendingQuiz(5);
        p.setTotalDay(4);

        manager.resolvePending(p);

        assert(p.pendingQuizDays().size() == 1);
        assert(p.getAcademic() == 40);
        assert(p.getStress() == 20);

        std::cout << "[PASS] Future quiz\n";
    }

    // Test 6: 小考到期且及格
    {
        EventManager manager(Config{}, rng);
        Player p;

        p.stats().setAcademic(60);
        p.addPendingQuiz(5);
        p.setTotalDay(5);

        manager.resolvePending(p);

        assert(p.getAcademic() == 65);
        assert(p.pendingQuizDays().empty());

        // 再次結算，不應重複加分
        manager.resolvePending(p);
        assert(p.getAcademic() == 65);

        std::cout << "[PASS] Resolve passed quiz\n";
    }

    // Test 7: 小考到期且不及格
    {
        EventManager manager(Config{}, rng);
        Player p;

        p.addPendingQuiz(5);
        p.setTotalDay(5);

        manager.resolvePending(p);

        assert(p.getStress() == 30);
        assert(p.pendingQuizDays().empty());

        std::cout << "[PASS] Resolve failed quiz\n";
    }

    // Test 8: 多場小考與逾期結算
    {
        EventManager manager(Config{}, rng);
        Player p;

        p.stats().setAcademic(60);
        p.addPendingQuiz(3);
        p.addPendingQuiz(5);
        p.addPendingQuiz(5);
        p.addPendingQuiz(8);

        p.setTotalDay(5);

        manager.resolvePending(p);

        assert(p.getAcademic() == 75);
        assert(p.pendingQuizDays().size() == 1);
        assert(p.pendingQuizDays()[0] == 8);

        std::cout << "[PASS] Multiple pending quizzes\n";
    }

    // Test 9: 擴充事件與空指標檢查
    {
        Config cfg;
        EventManager manager(cfg, rng);

        manager.registerEvent(
            std::make_unique<FriendInviteEvent>(cfg));

        assert(manager.eventCount() == 4);

        manager.registerEvent(nullptr);
        assert(manager.eventCount() == 4);

        std::cout << "[PASS] Register additional event\n";
    }

    std::cout << "\nAll EventManager tests passed!\n";

    return 0;
}
