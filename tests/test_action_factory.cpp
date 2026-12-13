
#include "campus/ActionFactory.h"
#include "campus/Actions.h"
#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    Config cfg;
    Rng rng(2026);
    ActionFactory factory(cfg, rng);

    // Test 1: 確認六種行動的 ID 與順序
    const std::vector<std::string> expected = {
        "study", "lateNight", "sleep",
        "work", "club", "play"
    };

    assert(factory.ids() == expected);
    std::cout << "[PASS] Action IDs and order\n";

    // Test 2: 建立指定行動
    auto study = factory.create("study");

    assert(study != nullptr);
    assert(study->getName() == "讀書");
    assert(study->getCost() == 1);

    std::cout << "[PASS] Create action\n";

    // Test 3: 不存在的行動
    assert(factory.create("unknown") == nullptr);

    std::cout << "[PASS] Unknown action\n";

    // Test 4: 建立全部行動
    auto actions = factory.createAll();

    assert(actions.size() == 6);

    const std::vector<std::string> names = {
        "讀書", "熬夜讀電子學", "睡覺",
        "打工", "參加社團", "出去玩"
    };

    for (std::size_t i = 0; i < actions.size(); ++i) {
        assert(actions[i] != nullptr);
        assert(actions[i]->getName() == names[i]);
    }

    std::cout << "[PASS] Create all actions\n";

    // Test 5: 透過父類別指標執行行動
    Player p;
    p.resetActionPoints(3);

    assert(study->perform(p));
    assert(p.getAcademic() == 48);
    assert(p.getActionPoints() == 2);

    std::cout << "[PASS] Polymorphic action\n";

    // Test 6: 新增及重複註冊行動
    factory.registerAction("rest", [cfg] {
        return std::make_unique<SleepAction>(cfg);
    });

    assert(factory.ids().size() == 7);
    assert(factory.create("rest")->getName() == "睡覺");

    factory.registerAction("rest", [cfg] {
        return std::make_unique<WorkAction>(cfg);
    });

    assert(factory.ids().size() == 7);
    assert(factory.create("rest")->getName() == "打工");

    std::cout << "[PASS] Register and replace action\n";

    // Test 7: 不合法的註冊
    factory.registerAction("", [cfg] {
        return std::make_unique<SleepAction>(cfg);
    });

    factory.registerAction("invalid", {});

    assert(factory.ids().size() == 7);
    assert(factory.create("invalid") == nullptr);

    std::cout << "[PASS] Invalid registration\n";

    std::cout << "\nAll ActionFactory tests passed!\n";

    return 0;
}
