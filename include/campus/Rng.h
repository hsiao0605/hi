#pragma once
// 亂數產生器:可固定種子,讓隨機事件在測試時每次結果都一樣。
#include <random>
#include <vector>

namespace campus {

class Rng {
public:
    explicit Rng(unsigned seed = std::random_device{}());

    void reseed(unsigned seed);
    unsigned seed() const { return seed_; }

    int range(int lo, int hi);           // [lo, hi] 的整數
    bool chance(double probability);     // 以 probability 的機率回傳 true
    // 依權重抽一個索引;權重全為 0 時回傳 -1
    int weightedIndex(const std::vector<int>& weights);

private:
    unsigned seed_;
    std::mt19937 gen_;
};

}  // namespace campus
