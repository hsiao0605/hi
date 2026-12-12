
#include "campus/Action.h"
#include <cassert>
#include <iostream>

using namespace campus;

// 測試用的 Action 子類別
class TestAction : public Action {
public:
    TestAction(int cost = 1, int minHealth = 20)
        : Action("測試行動", cost, minHealth) {}

    std::string describe() const override {
        return formatEffects({
            {"學業", 8},
            {"壓力", 5},
            {"健康", -3}
        });
    }

protected:
    void apply(Player& p) override {
        p.addAcademic(8);
        p.addStress(5);
        p.addHealth(-3);
    }
};

int main() {
    Player p;
    TestAction action;

    p.stats().setAcademic(40);
    p.stats().setHealth(80);
    p.stats().setStress(20);
    p.resetActionPoints(2);

    // Test 1: 基本行動資訊
    assert(action.getName() == "測試行動");
    assert(action.getCost() == 1);
    std::cout << "[PASS] Action information\n";

    // Test 2: 符合行動條件
    assert(action.canDo(p));
    std::cout << "[PASS] canDo\n";

    // Test 3: 成功執行行動
    assert(action.perform(p));
    assert(p.getAcademic() == 48);
    assert(p.getStress() == 25);
    assert(p.getHealth() == 77);
    assert(p.getActionPoints() == 1);
    std::cout << "[PASS] Perform action\n";

    // Test 4: 行動點不足
    p.resetActionPoints(0);
    assert(!action.canDo(p));
    assert(!action.perform(p));
    assert(p.getAcademic() == 48);
    assert(p.getStress() == 25);
    assert(p.getHealth() == 77);
    assert(p.getActionPoints() == 0);
    std::cout << "[PASS] Insufficient action points\n";

    // Test 5: 健康不足
    p.resetActionPoints(2);
    p.stats().setHealth(10);
    assert(!action.canDo(p));
    assert(!action.perform(p));
    assert(p.getActionPoints() == 2);
    assert(p.getHealth() == 10);
    assert(p.getAcademic() == 48);
    assert(p.getStress() == 25);
    std::cout << "[PASS] Insufficient health\n";

    // Test 6: 失敗訊息
    auto notes = p.takeNotes();
    assert(notes.size() == 2);
    assert(p.takeNotes().empty());
    std::cout << "[PASS] Failure notes\n";

    // Test 7: 邊界條件
    p.stats().setHealth(20);
    p.resetActionPoints(1);
    assert(action.canDo(p));
    assert(action.perform(p));
    assert(p.getActionPoints() == 0);
    std::cout << "[PASS] Boundary conditions\n";

    // Test 8: 效果文字格式
    assert(action.describe() ==
           "學業 +8、壓力 +5、健康 -3");
    std::cout << "[PASS] Format effects\n";

    // Test 9: 不合法的負數成本
    TestAction invalidAction(-1);
    p.resetActionPoints(2);
    p.stats().setHealth(80);
    assert(!invalidAction.canDo(p));
    assert(!invalidAction.perform(p));
    assert(p.getActionPoints() == 2);
    std::cout << "[PASS] Invalid action cost\n";

    std::cout << "\nAll Action tests passed!\n";

    return 0;
}
