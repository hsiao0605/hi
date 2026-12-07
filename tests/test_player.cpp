
#include <iostream>
#include <cassert>
#include <string>
#include "campus/Player.h"

using namespace campus;

// 暫時模擬 Config::getInt()
// 等同學完成 Config.cpp 後就改用真正的版本
int campus::Config::getInt(
    const std::string&,
    int defaultValue
) const {
    return defaultValue;
}

// 測試 Observer
class TestObserver : public StatsObserver {
public:
    int count = 0;

    void onStatChanged(
        const std::string&,
        int,
        int
    ) override {
        count++;
    }
};

int main() {
    Player p;

    // Test 1: 初始化
    assert(p.getMoney() == 500);
    assert(p.getAcademic() == 40);
    assert(p.getHealth() == 80);
    std::cout << "Test 1 passed!\n";

    // Test 2: 金錢不能小於 0
    p.addMoney(-600);
    assert(p.getMoney() == 0);

    p.addMoney(200);
    assert(p.getMoney() == 200);
    std::cout << "Test 2 passed!\n";

    // Test 3: 行動點
    p.resetActionPoints(3);
    p.useActionPoints(1);
    assert(p.getActionPoints() == 2);

    p.useActionPoints(10);
    assert(p.getActionPoints() == 0);
    std::cout << "Test 3 passed!\n";

    // Test 4: 日期計算
    p.setTotalDay(4);
    assert(p.week() == 1);
    assert(p.day() == 5);
    assert(p.isWeekEnd());

    p.advanceDay();
    assert(p.week() == 2);
    assert(p.day() == 1);
    std::cout << "Test 4 passed!\n";

    // Test 5: 突擊小考
    p.addPendingQuiz(8);
    p.addPendingQuiz(13);
    p.removePendingQuiz(8);

    assert(p.pendingQuizDays().size() == 1);
    assert(p.pendingQuizDays()[0] == 13);
    std::cout << "Test 5 passed!\n";

    // Test 6: 訊息
    p.addNote("Exam tomorrow!");
    auto notes = p.takeNotes();

    assert(notes.size() == 1);
    assert(notes[0] == "Exam tomorrow!");
    assert(p.takeNotes().empty());
    std::cout << "Test 6 passed!\n";

    // Test 7: Observer
    TestObserver observer;
    p.addObserver(&observer);
    p.addObserver(&observer);

    p.addAcademic(10);
    p.addMoney(50);

    assert(observer.count == 2);

    p.clearObservers();
    p.addAcademic(5);
    assert(observer.count == 2);
    std::cout << "Test 7 passed!\n";

    // Test 8: Snapshot
    StatSnapshot s = p.snapshot();

    assert(s.academic == p.getAcademic());
    assert(s.money == p.getMoney());
    assert(s.health == p.getHealth());
    std::cout << "Test 8 passed!\n";

    std::cout << "\nAll Player tests passed!\n";
    return 0;
}
