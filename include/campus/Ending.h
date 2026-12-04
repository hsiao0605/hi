#pragma once
// Ending:所有結局的抽象父類別,定義「條件是否成立」和「檢查順序」。
#include <string>
#include "campus/Player.h"

namespace campus {

enum class EndingType { Early, Final };  // 提早結局 / 期末結局

class Ending {
public:
    virtual ~Ending() = default;

    virtual bool isMatch(const Player& p) const = 0;
    virtual int order() const = 0;               // 數字越小越先檢查
    virtual EndingType type() const = 0;
    virtual std::string getTitle() const = 0;
    virtual std::string getDescription() const = 0;
};

}  // namespace campus
