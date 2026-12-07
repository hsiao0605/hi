
#include <iostream>
#include <cassert>
#include <string>
#include "campus/Stats.h"

using namespace campus;

// 測試用的 Observer
class TestObserver : public StatsObserver {
public:
    int count = 0;

    void onStatChanged(
        const std::string& label,
        int oldValue,
        int newValue
    ) override {
        count++;

        std::cout << label << ": "
                  << oldValue << " -> "
                  << newValue << std::endl;
    }
};

int main() {
    Stats player;
    TestObserver observer;

    // Test 1: 初始數值
    assert(player.getAcademic() == 40);
    assert(player.getHealth() == 80);
    assert(player.getStress() == 20);
    assert(player.getSocial() == 30);

    std::cout << "Test 1 passed!\n";

    // 註冊 Observer
    player.addObserver(&observer);
    player.addObserver(&observer);

    // Test 2: 學業增加
    player.addAcademic(10);
    assert(player.getAcademic() == 50);

    std::cout << "Test 2 passed!\n";

    // Test 3: 數值不能超過 100
    player.addAcademic(100);
    assert(player.getAcademic() == 100);

    std::cout << "Test 3 passed!\n";

    // Test 4: 數值不能低於 0
    player.addHealth(-200);
    assert(player.getHealth() == 0);

    std::cout << "Test 4 passed!\n";

    // Test 5: 沒有變化時不通知
    player.addStress(0);
    assert(observer.count == 3);

    std::cout << "Test 5 passed!\n";

    std::cout << "\nAll Stats tests passed!\n";

    return 0;
}
