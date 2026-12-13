#include "campus/SaveManager.h"
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace campus {
namespace fs = std::filesystem;
using nlohmann::json;

bool SaveManager::exists() const {
    if (path_.empty()) return false;
    std::error_code error;
    return fs::is_regular_file(path_, error);
}

bool SaveManager::save(const Player& p) const {
    if (path_.empty()) return false;
    json data = {
        {"version", kVersion}, {"academic", p.getAcademic()}, {"health", p.getHealth()},
        {"stress", p.getStress()}, {"social", p.getSocial()}, {"money", p.getMoney()},
        {"actionPoints", p.getActionPoints()}, {"totalDay", p.totalDay()},
        {"daysPerWeek", p.daysPerWeek()}, {"lateNightToday", p.lateNightToday()},
        {"lateNightStreak", p.lateNightStreak()}, {"maxStressWeeks", p.maxStressWeeks()},
        {"pendingQuizDays", p.pendingQuizDays()}, {"items", p.items()}
    };
    std::string encoded;
    try {
        encoded = data.dump(2);
    } catch (const json::exception&) {
        return false;
    }

    // Reserve a unique staging directory beside the save so rename stays on the same filesystem.
    fs::path staging;
    std::error_code error;
    for (unsigned i = 0; ; ++i) {
        staging = path_ + ".tmp." + std::to_string(i);
        if (fs::create_directory(staging, error)) break;
        if (error) return false;
    }
    const auto temp = staging / "save.json";
    std::ofstream output(temp, std::ios::binary);
    output << encoded << '\n';
    output.close();
    if (output) fs::rename(temp, path_, error);
    const bool saved = output && !error;
    fs::remove(temp, error);
    fs::remove(staging, error);
    return saved;
}


namespace {
int readInt(const json& value, int minimum = 0, int maximum = std::numeric_limits<int>::max()) {
    if (!value.is_number_integer() || value < minimum || value > maximum)
        throw std::invalid_argument("invalid save integer");
    return value.get<int>();
}
} // namespace

bool SaveManager::load(Player& player) const {
    if (path_.empty()) return false;
    std::ifstream input(path_, std::ios::binary);
    if (!input) return false;
    try {
        const auto data = json::parse(input);
        if (readInt(data.at("version")) != kVersion) return false;
        Player restored(readInt(data.at("daysPerWeek"), 1));
        restored.stats().setAcademic(readInt(data.at("academic"), 0, 100));
        restored.stats().setHealth(readInt(data.at("health"), 0, 100));
        restored.stats().setStress(readInt(data.at("stress"), 0, 100));
        restored.stats().setSocial(readInt(data.at("social"), 0, 100));
        restored.setMoney(readInt(data.at("money")));
        restored.resetActionPoints(readInt(data.at("actionPoints")));
        restored.setTotalDay(readInt(data.at("totalDay")));
        restored.setLateNightToday(data.at("lateNightToday").get<bool>());
        restored.setLateNightStreak(readInt(data.at("lateNightStreak")));
        restored.setMaxStressWeeks(readInt(data.at("maxStressWeeks")));
        const auto& days = data.at("pendingQuizDays").get_ref<const json::array_t&>();
        for (const auto& day : days) restored.addPendingQuiz(readInt(day));
        restored.setItems(data.at("items").get<std::vector<std::string>>());
        player.restoreProgress(std::move(restored));
        return true;
    } catch (const json::exception&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

void SaveManager::remove() const {
    std::error_code error;
    if (exists()) fs::remove(path_, error);
}

} // namespace campus
