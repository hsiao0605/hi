
#include <iostream>
#include <cassert>
#include <vector>
#include "campus/Rng.h"

using namespace campus;

int main() {

    Rng rng(12345);

    // Test 1: 亂數種子
    assert(rng.seed() == 12345);
    std::cout << "Test 1 passed!\n";

    // Test 2: 隨機整數範圍
    for (int i = 0; i < 1000; i++) {
        int n = rng.range(1, 10);
        assert(n >= 1 && n <= 10);
    }
    std::cout << "Test 2 passed!\n";

    // Test 3: 反向範圍
    for (int i = 0; i < 100; i++) {
        int n = rng.range(10, 1);
        assert(n >= 1 && n <= 10);
    }
    std::cout << "Test 3 passed!\n";

    // Test 4: 0% 機率
    for (int i = 0; i < 100; i++) {
        assert(rng.chance(0.0) == false);
    }
    std::cout << "Test 4 passed!\n";

    // Test 5: 100% 機率
    for (int i = 0; i < 100; i++) {
        assert(rng.chance(1.0) == true);
    }
    std::cout << "Test 5 passed!\n";

    // Test 6: 全部權重為 0
    std::vector<int> zero = {0, 0, 0};
    assert(rng.weightedIndex(zero) == -1);
    std::cout << "Test 6 passed!\n";

    // Test 7: 只有一個正權重
    std::vector<int> weights = {0, 0, 10, 0};

    for (int i = 0; i < 100; i++) {
        assert(rng.weightedIndex(weights) == 2);
    }
    std::cout << "Test 7 passed!\n";

    // Test 8: 固定種子能重現相同結果
    rng.reseed(2026);
    std::vector<int> first;

    for (int i = 0; i < 10; i++) {
        first.push_back(rng.range(1, 100));
    }

    rng.reseed(2026);

    for (int i = 0; i < 10; i++) {
        assert(rng.range(1, 100) == first[i]);
    }

    std::cout << "Test 8 passed!\n";

    std::cout << "\nAll Rng tests passed!\n";

    return 0;
}
