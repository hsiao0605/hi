
#include "campus/EventManager.h"
#include <algorithm>
#include <utility>

namespace campus {

// 1. 初始化事件管理器
EventManager::EventManager(
    const Config& cfg, Rng& rng)
    : chance_(std::clamp(
          cfg.getDouble("events.chance", 0.4),
          0.0, 1.0)),
      rng_(rng) {

    registerEvent(
        std::make_unique<PopQuizEvent>(cfg));

    registerEvent(
        std::make_unique<FriendInviteEvent>(cfg));

    registerEvent(
        std::make_unique<DeadlineEvent>(cfg));
}

// 2. 註冊新的事件
void EventManager::registerEvent(
    std::unique_ptr<GameEvent> event) {

    if (!event)
        return;

    events_.push_back(std::move(event));

    // 保留小考事件的指標，供日後結算使用
    if (!quiz_) {
        quiz_ = dynamic_cast<const PopQuizEvent*>(
            events_.back().get());
    }
}

// 3. 隨機抽選事件
const GameEvent* EventManager::pickEvent(
    const Player& p) {

    // 判斷今天是否發生事件
    if (!rng_.chance(chance_))
        return nullptr;

    // 收集所有事件的權重
    std::vector<int> weights;
    weights.reserve(events_.size());

    for (const auto& event : events_) {
        weights.push_back(
            std::max(0, event->weight(p)));
    }

    // 根據權重抽選事件
    const int index = rng_.weightedIndex(weights);

    if (index < 0 ||
        static_cast<std::size_t>(index)
            >= events_.size()) {
        return nullptr;
    }

    return events_[index].get();
}

// 4. 結算到期的小考
void EventManager::resolvePending(Player& p) {

    if (!quiz_)
        return;

    std::vector<int> future;

    const int today = p.totalDay();
    int dueCount = 0;

    // 區分到期與尚未到期的小考
    for (int dueDay : p.pendingQuizDays()) {

        if (dueDay <= today) {
            ++dueCount;
        } else {
            future.push_back(dueDay);
        }
    }

    // 玩家只保留尚未到期的小考
    p.setPendingQuizDays(std::move(future));

    // 逐一結算已到期的小考
    for (int i = 0; i < dueCount; ++i) {
        quiz_->resolveQuiz(p);
    }
}

} // namespace campus
