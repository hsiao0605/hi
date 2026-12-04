#pragma once
// EndingEvaluator:依 order 由小到大檢查每個結局,回傳第一個符合的。
#include <memory>
#include <vector>
#include "campus/Config.h"
#include "campus/Ending.h"

namespace campus {

class EndingEvaluator {
public:
    explicit EndingEvaluator(const Config& cfg);  // 內建七種結局

    // 學期中(Early):只檢查提早結局,都不符合回傳 nullptr
    // 學期末(Final):檢查全部,因為有「平凡畢業」保底,一定有結果
    const Ending* evaluate(const Player& p, EndingType phase) const;

    // 新增結局:加進去後會自動依 order 重新排序
    void addEnding(std::unique_ptr<Ending> ending);
    const std::vector<std::unique_ptr<Ending>>& endings() const { return endings_; }

private:
    std::vector<std::unique_ptr<Ending>> endings_;  // 已依 order 排好
};

}  // namespace campus
