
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
    const int oldValue = field;

    // 使用 long long 避免整數加法溢位
    field = clamp(
        static_cast<long long>(field) + delta
    );

    // 數值沒有改變時不通知
    if (field == oldValue)
        return;

    // 保留本次數值變化
    const int newValue = field;

    // 複製 Observer 清單，避免迭代器失效
    const auto observerList = observers_;

    for (StatsObserver* observer : observerList) {
        if (observer != nullptr) {
            observer->onStatChanged(
                label, oldValue, newValue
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
