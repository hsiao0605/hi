
#include "campus/StudyStrategy.h"

namespace campus {

// 1. 標準難度：高壓時降低讀書效率
int StressAwareStudyStrategy::academicGain(
    const Player& p, int baseGain) const {

    if (p.getStress() > threshold_) {
        return baseGain / 2;
    }

    return baseGain;
}

// 2. 根據設定檔建立讀書策略
std::unique_ptr<StudyStrategy> makeStudyStrategy(
    const Config& cfg) {

    std::string difficulty =
        cfg.getString("rules.difficulty", "normal");

    if (difficulty == "easy") {
        return std::make_unique<NoPenaltyStudyStrategy>();
    }

    return std::make_unique<StressAwareStudyStrategy>();
}

} // namespace campus
