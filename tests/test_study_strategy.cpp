
#include "campus/StudyStrategy.h"
#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    Player p;
    StressAwareStudyStrategy normal;
    NoPenaltyStudyStrategy easy;

    // Test 1: 一般壓力
    p.stats().setStress(50);
    assert(normal.academicGain(p, 8) == 8);
    std::cout << "[PASS] Normal stress\n";

    // Test 2: 剛好等於門檻
    p.stats().setStress(70);
    assert(normal.academicGain(p, 8) == 8);
    std::cout << "[PASS] Threshold boundary\n";

    // Test 3: 高壓力，讀書效率減半
    p.stats().setStress(71);
    assert(normal.academicGain(p, 8) == 4);
    assert(normal.academicGain(p, 9) == 4);
    std::cout << "[PASS] High stress penalty\n";

    // Test 4: 簡單難度不受壓力影響
    p.stats().setStress(100);
    assert(easy.academicGain(p, 8) == 8);
    std::cout << "[PASS] Easy mode\n";

    // Test 5: 自訂壓力門檻
    StressAwareStudyStrategy custom(90);

    p.stats().setStress(80);
    assert(custom.academicGain(p, 8) == 8);

    p.stats().setStress(91);
    assert(custom.academicGain(p, 8) == 4);
    std::cout << "[PASS] Custom threshold\n";

    // Test 6: 根據 Config 建立正確策略
    Config normalCfg(nlohmann::json{
        {"rules", {{"difficulty", "normal"}}}
    });

    Config easyCfg(nlohmann::json{
        {"rules", {{"difficulty", "easy"}}}
    });

    Config unknownCfg(nlohmann::json{
        {"rules", {{"difficulty", "unknown"}}}
    });

    assert(makeStudyStrategy(normalCfg)
           ->academicGain(p, 8) == 4);

    assert(makeStudyStrategy(easyCfg)
           ->academicGain(p, 8) == 8);

    assert(makeStudyStrategy(Config{})
           ->academicGain(p, 8) == 4);

    assert(makeStudyStrategy(unknownCfg)
           ->academicGain(p, 8) == 4);

    std::cout << "[PASS] Strategy factory\n";

    std::cout << "All StudyStrategy tests passed!\n";

    return 0;
}
