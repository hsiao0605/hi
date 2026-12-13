
#include "campus/EndingEvaluator.h"
#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    Config cfg;
    EndingEvaluator evaluator(cfg);

    // 確認七種結局及排序
    assert(evaluator.endings().size() == 7);

    for (std::size_t i = 0; i < 7; ++i) {
        assert(evaluator.endings()[i]->order()
               == static_cast<int>(i + 1));
    }

    // 共用的結局檢查函式
    auto expect = [&](const Player& p,
                      EndingType phase,
                      const std::string& title) {

        const Ending* result =
            evaluator.evaluate(p, phase);

        assert(result != nullptr);
        assert(result->getTitle() == title);
    };

    // Test 1: 過勞住院
    {
        Player p;
        p.stats().setHealth(0);

        expect(p, EndingType::Early, "過勞住院");

        std::cout << "[PASS] Hospital\n";
    }

    // Test 2: 崩潰休學
    {
        Player p;

        p.setMaxStressWeeks(1);
        assert(evaluator.evaluate(
            p, EndingType::Early) == nullptr);

        p.setMaxStressWeeks(2);
        expect(p, EndingType::Early, "崩潰休學");

        std::cout << "[PASS] Burnout\n";
    }

    // Test 3: 被當退學
    {
        Player p;

        p.stats().setAcademic(39);
        expect(p, EndingType::Final, "被當退學");

        // 學期中不會直接退學
        assert(evaluator.evaluate(
            p, EndingType::Early) == nullptr);

        p.stats().setAcademic(40);
        expect(p, EndingType::Final, "平凡畢業");

        std::cout << "[PASS] Dropout boundary\n";
    }

    // Test 4: 學霸畢業
    {
        Player p;

        p.stats().setAcademic(85);
        p.stats().setStress(59);

        expect(p, EndingType::Final, "學霸畢業");

        p.stats().setStress(60);
        expect(p, EndingType::Final, "平凡畢業");

        std::cout << "[PASS] Top student boundary\n";
    }

    // Test 5: 社交達人
    {
        Player p;

        p.stats().setSocial(85);
        p.stats().setAcademic(60);

        expect(p, EndingType::Final, "社交達人");

        std::cout << "[PASS] Social star\n";
    }

    // Test 6: 平衡人生
    {
        Player p;

        p.stats().setAcademic(55);
        p.stats().setHealth(55);
        p.stats().setSocial(55);
        p.stats().setStress(45);

        expect(p, EndingType::Final, "平衡人生");

        p.stats().setStress(46);
        expect(p, EndingType::Final, "平凡畢業");

        std::cout << "[PASS] Balanced boundary\n";
    }

    // Test 7: 平凡畢業與學期中判定
    {
        Player p;

        expect(p, EndingType::Final, "平凡畢業");

        assert(evaluator.evaluate(
            p, EndingType::Early) == nullptr);

        std::cout << "[PASS] Ordinary and early phase\n";
    }

    // Test 8: 結局優先順序
    {
        Player p;

        p.stats().setAcademic(90);
        p.stats().setSocial(90);

        // 同時符合學霸與社交達人
        expect(p, EndingType::Final, "學霸畢業");

        // 同時符合過勞住院與崩潰休學
        p.setMaxStressWeeks(2);
        p.stats().setHealth(0);

        expect(p, EndingType::Early, "過勞住院");
        expect(p, EndingType::Final, "過勞住院");

        std::cout << "[PASS] Ending priority\n";
    }

    std::cout << "\nAll EndingEvaluator tests passed!\n";

    return 0;
}
