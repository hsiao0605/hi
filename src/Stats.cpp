
#include "campus/Stats.h"
#include <algorithm>

namespace campus {

// 初始化玩家數值
Stats::Stats(int academic, int health,
             int stress, int social)
    : academic_(clamp(academic)),
      health_(clamp(health)),
      stress_(clamp(stress)),
      social_(clamp(social)) {}

// 修改數值並通知觀察者
void Stats::change(int& field, int delta,
                   const char* label) {
    int oldValue = field;

    field = clamp(field + delta);

    if (field == oldValue)
        return;

    for (StatsObserver* observer : observers_) {
        if (observer != nullptr) {
            observer->onStatChanged(
                label, oldValue, field
            );
        }
    }
}

// 註冊觀察者
void Stats::addObserver(StatsObserver* observer) {
    if (observer == nullptr)
        return;

    // 避免重複註冊
    if (std::find(observers_.begin(),
                  observers_.end(),
                  observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

} // namespace campus
