
#include "campus/Rng.h"
#include <algorithm>

namespace campus {

// 初始化亂數產生器
Rng::Rng(unsigned seed)
    : seed_(seed), gen_(seed) {}

// 重新設定亂數種子
void Rng::reseed(unsigned seed) {
    seed_ = seed;
    gen_.seed(seed);
}

// 產生 lo 到 hi 的整數
int Rng::range(int lo, int hi) {
    if (lo > hi)
        std::swap(lo, hi);

    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(gen_);
}

// 依機率決定是否發生
bool Rng::chance(double probability) {
    if (!(probability > 0.0))
        return false;

    if (probability >= 1.0)
        return true;

    std::bernoulli_distribution dist(probability);
    return dist(gen_);
}

// 根據權重抽選索引
int Rng::weightedIndex(
    const std::vector<int>& weights) {

    std::vector<double> validWeights;
    bool hasPositive = false;

    for (int w : weights) {
        int value = std::max(0, w);
        validWeights.push_back(value);

        if (value > 0)
            hasPositive = true;
    }

    if (!hasPositive)
        return -1;

    std::discrete_distribution<int> dist(
        validWeights.begin(),
        validWeights.end()
    );

    return dist(gen_);
}

} // namespace campus
