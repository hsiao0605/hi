
#include "campus/EndingEvaluator.h"
#include "campus/Endings.h"
#include <algorithm>
#include <utility>

namespace campus {

// 1. 初始化七種結局
EndingEvaluator::EndingEvaluator(const Config& cfg) {

    addEnding(std::make_unique<HospitalEnding>());
    addEnding(std::make_unique<BurnoutEnding>(cfg));
    addEnding(std::make_unique<DropoutEnding>(cfg));
    addEnding(std::make_unique<TopStudentEnding>(cfg));
    addEnding(std::make_unique<SocialStarEnding>(cfg));
    addEnding(std::make_unique<BalancedEnding>(cfg));
    addEnding(std::make_unique<OrdinaryEnding>());
}

// 2. 新增結局並依照優先順序排列
void EndingEvaluator::addEnding(
    std::unique_ptr<Ending> ending) {

    if (!ending)
        return;

    endings_.push_back(std::move(ending));

    std::stable_sort(
        endings_.begin(),
        endings_.end(),
        [](const auto& a, const auto& b) {
            return a->order() < b->order();
        }
    );
}

// 3. 判定玩家的結局
const Ending* EndingEvaluator::evaluate(
    const Player& p, EndingType phase) const {

    for (const auto& ending : endings_) {

        // 學期中只檢查提早結局
        if (phase == EndingType::Early &&
            ending->type() != EndingType::Early) {
            continue;
        }

        // 回傳第一個符合條件的結局
        if (ending->isMatch(p)) {
            return ending.get();
        }
    }

    // 沒有符合的結局
    return nullptr;
}

} // namespace campus
