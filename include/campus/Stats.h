#pragma once
// Stats:學業、健康、壓力、社交四項數值。
// 封裝重點:只能透過 addXxx() 修改,範圍 0~100 的檢查集中在 clamp() 一個地方。
#include <algorithm>
#include <vector>
#include "campus/Observer.h"

namespace campus {

class Stats {
public:
    Stats(int academic = 40, int health = 80, int stress = 20, int social = 30);

    int getAcademic() const { return academic_; }
    int getHealth() const { return health_; }
    int getStress() const { return stress_; }
    int getSocial() const { return social_; }

    void addAcademic(int delta) { change(academic_, delta, "學業"); }
    void addHealth(int delta) { change(health_, delta, "健康"); }
    void addStress(int delta) { change(stress_, delta, "壓力"); }
    void addSocial(int delta) { change(social_, delta, "社交"); }

    // 直接設定(讀檔、測試用),同樣會被限制在範圍內
    void setAcademic(int v) { academic_ = clamp(v); }
    void setHealth(int v) { health_ = clamp(v); }
    void setStress(int v) { stress_ = clamp(v); }
    void setSocial(int v) { social_ = clamp(v); }

    void addObserver(StatsObserver* observer);
    void clearObservers() { observers_.clear(); }

    static constexpr int kMin = 0;
    static constexpr int kMax = 100;

private:
    static int clamp(long long v) {
    return static_cast<int>(
        std::clamp<long long>(v, kMin, kMax)
    );
}
    void change(int& field, int delta, const char* label);

    int academic_, health_, stress_, social_;
    std::vector<StatsObserver*> observers_;
};

}  // namespace campus
