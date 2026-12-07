#pragma once
// Strategy 模式:把「壓力會影響讀書效率」獨立成可替換的算法。
// 想做不同難度,只要換一個 Strategy,StudyAction 不用改。
#include <memory>
#include "campus/Config.h"
#include "campus/Player.h"

namespace campus {

class StudyStrategy {
public:
    virtual ~StudyStrategy() = default;
    // baseGain:設定檔裡的基本學業增加量;回傳實際增加量
    virtual int academicGain(const Player& p, int baseGain) const = 0;
};

// 標準難度:壓力 > threshold 時,讀書效果減半
class StressAwareStudyStrategy : public StudyStrategy {
public:
    explicit StressAwareStudyStrategy(int stressThreshold = 70) : threshold_(stressThreshold) {}
    int academicGain(const Player& p, int baseGain) const override;
private:
    int threshold_;
};

// 簡單難度:壓力不影響讀書
class NoPenaltyStudyStrategy : public StudyStrategy {
public:
    int academicGain(const Player&, int baseGain) const override { return baseGain; }
};

// 依 rules.difficulty ("normal" / "easy") 建立對應的 Strategy
std::unique_ptr<StudyStrategy> makeStudyStrategy(const Config& cfg);

}  // namespace campus
