#include "campus/SaveManager.h"
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace campus {
namespace fs = std::filesystem;
using nlohmann::json;

bool SaveManager::exists() const {
    std::error_code error;
    return fs::is_regular_file(path_, error);
}

bool SaveManager::save(const Player& p) const {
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

} // namespace campus
