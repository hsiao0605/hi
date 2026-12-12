
#include "campus/Action.h"
#include <sstream>

namespace campus {

// 1. 執行行動（Template Method Pattern）
bool Action::perform(Player& p) {
    if (!canDo(p)) {
        p.addNote("無法執行「" + name_ +
                  "」：不符合行動條件。");
        return false;
    }

    // 扣除行動點
    p.useActionPoints(cost_);

    // 執行子類別定義的效果
    apply(p);

    return true;
}

// 2. 檢查是否可以執行行動
bool Action::canDo(const Player& p) const {
    return cost_ >= 0 &&
           p.getHealth() >= minHealth_ &&
           p.getActionPoints() >= cost_;
}

// 3. 將行動效果轉換成文字
std::string Action::formatEffects(
    const std::vector<std::pair<std::string, int>>& effects) {

    std::ostringstream result;
    bool first = true;

    for (const auto& effect : effects) {
        if (!first) {
            result << "、";
        }

        result << effect.first << " ";

        if (effect.second > 0) {
            result << "+";
        }

        result << effect.second;

        first = false;
    }

    return result.str();
}

} // namespace campus
