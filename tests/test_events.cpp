
#include "campus/Events.h"
#include <cassert>
#include <iostream>

using namespace campus;

int main() {
    Config cfg;

    PopQuizEvent quiz(cfg);
    FriendInviteEvent invite(cfg);
    DeadlineEvent deadline(cfg);

    // Test 1: 小考事件權重
    {
        Player p;

        p.stats().setAcademic(40);
        assert(quiz.weight(p) == 20);

        p.stats().setAcademic(60);
        assert(quiz.weight(p) == 10);

        std::cout << "[PASS] Quiz weight\n";
    }

    // Test 2: 記錄一週後的小考
    {
        Player p(5);
        p.setTotalDay(2);

        quiz.applyChoice(0, p);

        assert(p.pendingQuizDays().size() == 1);
        assert(p.pendingQuizDays()[0] == 7);

        std::cout << "[PASS] Schedule quiz\n";
    }

    // Test 3: 小考及格
    {
        Player p;
        p.stats().setAcademic(60);

        quiz.resolveQuiz(p);

        assert(p.getAcademic() == 65);
        assert(p.getStress() == 20);

        std::cout << "[PASS] Pass quiz\n";
    }

    // Test 4: 小考不及格
    {
        Player p;
        p.stats().setAcademic(59);

        quiz.resolveQuiz(p);

        assert(p.getAcademic() == 59);
        assert(p.getStress() == 30);

        std::cout << "[PASS] Fail quiz\n";
    }

    // Test 5: 朋友邀約的社交門檻
    {
        Player p;

        p.stats().setSocial(39);
        assert(invite.weight(p) == 0);

        p.stats().setSocial(40);
        assert(invite.weight(p) == 10);

        std::cout << "[PASS] Invite weight\n";
    }

    // Test 6: 接受朋友邀約
    {
        Player p;
        p.resetActionPoints(3);

        invite.applyChoice(0, p);

        assert(p.getSocial() == 40);
        assert(p.getAcademic() == 35);
        assert(p.getActionPoints() == 2);

        std::cout << "[PASS] Accept invitation\n";
    }

    // Test 7: 拒絕朋友邀約
    {
        Player p;
        p.resetActionPoints(3);

        invite.applyChoice(1, p);

        assert(p.getStress() == 25);
        assert(p.getActionPoints() == 3);

        std::cout << "[PASS] Reject invitation\n";
    }

    // Test 8: Deadline 事件權重
    {
        Player p(5);

        // 第 3 週最後一天
        p.setTotalDay(14);
        assert(deadline.weight(p) == 0);

        // 第 4 週第一天
        p.setTotalDay(15);

        p.stats().setStress(20);
        assert(deadline.weight(p) == 12);

        p.stats().setStress(80);
        assert(deadline.weight(p) == 18);

        std::cout << "[PASS] Deadline weight\n";
    }

    // Test 9: 趕工作業
    {
        Player p;

        deadline.applyChoice(0, p);

        assert(p.getAcademic() == 45);
        assert(p.getHealth() == 70);

        std::cout << "[PASS] Rush deadline\n";
    }

    // Test 10: 重新安排時間
    {
        Player p;
        p.resetActionPoints(3);

        deadline.applyChoice(1, p);

        assert(p.getActionPoints() == 2);
        assert(p.getStress() == 30);

        std::cout << "[PASS] Reschedule deadline\n";
    }

    // Test 11: 不合法的選項
    {
        Player p;
        p.resetActionPoints(3);

        quiz.applyChoice(99, p);
        invite.applyChoice(99, p);
        deadline.applyChoice(99, p);

        assert(p.getAcademic() == 40);
        assert(p.getHealth() == 80);
        assert(p.getStress() == 20);
        assert(p.getSocial() == 30);
        assert(p.getActionPoints() == 3);
        assert(p.pendingQuizDays().empty());

        std::cout << "[PASS] Invalid choices\n";
    }

    std::cout << "\nAll Events tests passed!\n";

    return 0;
}
