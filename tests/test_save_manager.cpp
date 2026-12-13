#include "campus/SaveManager.h"
#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>

using namespace campus;
namespace fs = std::filesystem;
using nlohmann::json;

struct Counter : StatsObserver {
    int calls = 0;
    void onStatChanged(const std::string&, int, int) override { ++calls; }
};

int main() {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto dir = fs::temp_directory_path() / ("campus-save-test-" + std::to_string(stamp));
    assert(fs::create_directory(dir));
    SaveManager save((dir / "progress.json").string());
    Player original(4), loaded;
    SaveManager disabled("");
    assert(!disabled.exists());
    assert(!disabled.save(original));
    assert(!disabled.load(loaded));
    disabled.remove();
    Counter observer;
    loaded.addObserver(&observer);
    assert(!save.exists() && !save.load(loaded));
    original.stats().setAcademic(72);
    original.stats().setHealth(63);
    original.stats().setStress(84);
    original.stats().setSocial(51);
    original.setMoney(1234);
    original.resetActionPoints(2);
    original.setTotalDay(9);
    original.setLateNightToday(true);
    original.setLateNightStreak(3);
    original.setMaxStressWeeks(2);
    original.addPendingQuiz(14);
    original.addItem("筆記");
    assert(save.save(original) && save.exists());
    assert(save.load(loaded));
    assert(loaded.getAcademic() == 72 && loaded.getHealth() == 63);
    assert(loaded.getStress() == 84 && loaded.getSocial() == 51);
    assert(loaded.getMoney() == 1234 && loaded.getActionPoints() == 2);
    assert(loaded.totalDay() == 9 && loaded.week() == 3 && loaded.day() == 2);
    assert(loaded.lateNightToday() && loaded.lateNightStreak() == 3);
    assert(loaded.maxStressWeeks() == 2 && loaded.pendingQuizDays() == original.pendingQuizDays());
    assert(loaded.items() == original.items());
    loaded.addMoney(1);
    loaded.addHealth(1);
    assert(observer.calls == 2);

    assert(save.save(loaded));
    std::ifstream input(save.path());
    const auto valid = json::parse(input);
    input.close();
    auto reject = [&](const std::string& contents) {
        std::ofstream(save.path()) << contents;
        assert(!save.load(loaded));
        assert(loaded.getMoney() == 1235 && loaded.items() == original.items());
    };
    reject("{");
    auto bad = valid;
    bad["version"] = 2;
    reject(bad.dump());
    bad = valid;
    bad.erase("items");
    reject(bad.dump());
    bad = valid;
    bad["health"] = 101;
    reject(bad.dump());
    bad = valid;
    bad["money"] = 3.5;
    reject(bad.dump());

    save.remove();
    assert(!save.exists());
    save.remove();
    fs::remove(dir);
}
