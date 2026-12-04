#pragma once
// EventManager:決定今天要不要發生事件、發生哪一個,並處理「過幾天才結算」的事件。
#include <memory>
#include <vector>
#include "campus/Config.h"
#include "campus/Events.h"
#include "campus/Rng.h"

namespace campus {

class EventManager {
public:
    EventManager(const Config& cfg, Rng& rng);

    // 先擲「今天有沒有事件」(預設 40%),有的話再依各事件的權重抽一個;沒事回傳 nullptr
    const GameEvent* pickEvent(const Player& p);

    // 結算已經到期的突擊小考(每天早上呼叫)
    void resolvePending(Player& p);

    // 新增事件:加進清單即可,不用改 GameEngine
    void registerEvent(std::unique_ptr<GameEvent> event);
    size_t eventCount() const { return events_.size(); }

private:
    double chance_;
    Rng& rng_;
    std::vector<std::unique_ptr<GameEvent>> events_;
    const PopQuizEvent* quiz_ = nullptr;  // 指向 events_ 裡的小考事件
};

}  // namespace campus
