#pragma once
#include "campus/Player.h"
#include <random>
#include <algorithm>

namespace campus {
class Day {
public:
    Day() { player.resetActionPoints(3); }
    enum class Lecture { Normal, RollCall, Quiz };

    int dailyLimit() const {
        return player.totalDay() == 3 ? 2 : 3;
    }

    bool hasColdMorning() const { return coldMorningPending; }
    Lecture morningLecture() const { return lecture; }

    bool resolveColdMorning(bool attend) {
        if (!coldMorningPending || player.getActionPoints() < 1) return false;
        coldMorningPending = false;
        player.useActionPoints(1);

        if (attend) {
            player.addAcademic(lecture == Lecture::Quiz ? 7 : 3);
            player.addHealth(-5);
        } else {
            recordSleep();
            player.addAcademic(-10);
            player.addHealth(6);
            player.addStress(-3);
            if (lecture == Lecture::RollCall) player.addStress(6);
            if (lecture == Lecture::Quiz) player.addAcademic(-4);
        }
        return true;
    }

    bool hasSupperInvite() const {
        return player.totalDay() == 1 && player.getActionPoints() == 0;
    }

    bool resolveSupper(bool goOut) {
        if (!hasSupperInvite()) return false;
        if (goOut && player.getMoney() < 80) return false;

        if (goOut) {
            player.addMoney(-80);
            player.addStress(-8);
            player.addSocial(6);
        } else {
            player.addAcademic(6);
            player.addStress(3);
        }
        beginNextDay();
        return true;
    }

    bool nextDay() {
        if (player.getActionPoints() != 0 || player.isWeekEnd() || hasSupperInvite()) return false;
        beginNextDay();
        if (player.totalDay() == 3) {
            const int roll = rollPercent();
            lecture = roll < 50 ? Lecture::Normal
                                : roll < 80 ? Lecture::RollCall : Lecture::Quiz;
            coldMorningPending = true;
        }
        return true;
    }

    enum class CramCard { Miracle, Familiar, Miss };

    bool isSleepDeprived() const { return sleepDeprived; }
    bool hadStudyBreakthrough() const { return breakthrough; }
    CramCard lastCramCard() const { return cramCard; }

    bool cramForQuiz() {
        if (!hasSupperInvite()) return false;
        const int roll = rollPercent();
        cramCard = roll < 25 ? CramCard::Miracle
                             : roll < 75 ? CramCard::Familiar : CramCard::Miss;
        const int gain = cramCard == CramCard::Miracle ? 12
                       : cramCard == CramCard::Familiar ? 4 : 0;
        player.addAcademic(gain);
        player.addHealth(-8);
        player.addStress(6);
        sleptToday = false;  // ??¬é??å®µï?????å¤©ä??å®???¡ç??ä¸?è¶³ã??
        beginNextDay();
        return true;
    }

    int quizTarget = 65;
    int quizScore() const { return midweekQuizScore; }

    int settleMidweekQuiz() {
        if (midweekQuizScore < 0) {
            midweekQuizScore = player.getAcademic();
            player.addAcademic(-5);
        }
        return midweekQuizScore;
    }

    bool canStudy() const {
        return player.getActionPoints() > 0 && player.getHealth() >= 20;
    }

    bool study() {
        if (!canStudy()) return false;
        const int baseGain = studyStreak == 1 ? 13 : 8;
        int gain = player.getStress() > 70 ? baseGain / 2 : baseGain;
        breakthrough = !sleepDeprived && studyStreak == 1 && rollPercent() < 15;
        if (sleepDeprived) gain = std::max(1, gain - 2);
        if (breakthrough) gain += 3;
        ++studyStreak;
        player.useActionPoints(1);
        player.addAcademic(gain);
        player.addHealth(-6);
        player.addStress(7);
        return true;
    }

    bool sleep() {
        if (player.getActionPoints() == 0) return false;
        player.useActionPoints(1);
        recordSleep();
        if (player.getAcademic() > 40) player.addAcademic(-1);
        const int health = player.getHealth();
        const int recovery = health < 50 ? 8 : health < 80 ? 5 : 3;
        player.addHealth(recovery);
        player.addStress(-4);
        return true;
    }
    Player player;

private:
    static int rollPercent() {
        static std::mt19937 rng(std::random_device{}());
        return std::uniform_int_distribution<int>(0, 99)(rng);
    }

    void beginNextDay() {
        sleepDeprived = !sleptToday;
        sleptToday = false;
        breakthrough = false;
        studyStreak = 0;
        player.advanceDay();
        player.resetActionPoints(dailyLimit());
    }

    void recordSleep() {
        sleptToday = true;
        sleepDeprived = false;
        studyStreak = 0;
        breakthrough = false;
    }

    bool sleptToday = false;
    bool sleepDeprived = false;
    bool breakthrough = false;
    CramCard cramCard = CramCard::Miss;
    int midweekQuizScore = -1;
    int studyStreak = 0;
    bool coldMorningPending = false;
    Lecture lecture = Lecture::Normal;
};
}
