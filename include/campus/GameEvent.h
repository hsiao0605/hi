#pragma once
// GameEvent:所有隨機事件的抽象父類別,定義觸發條件(權重)和選項效果。
#include <string>
#include <vector>
#include "campus/Player.h"

namespace campus {

class GameEvent {
public:
    virtual ~GameEvent() = default;

    virtual std::string getTitle() const = 0;
    virtual std::string getDescription() const = 0;
    // 依玩家目前狀態回傳「這件事有多容易發生」;0 代表現在不會發生
    virtual int weight(const Player& p) const = 0;
    virtual std::vector<std::string> getChoices() const = 0;
    // 玩家選了第 choice 個選項(從 0 開始)
    virtual void applyChoice(int choice, Player& p) const = 0;
};

}  // namespace campus
