#pragma once
#include "campus/Player.h"

namespace campus {
class Day {
public:
    Day() { player.resetActionPoints(3); }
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
        player.advanceDay();
        player.resetActionPoints(3);
        return true;
    }

    bool nextDay() {
        if (player.getActionPoints() != 0 || player.isWeekEnd() || hasSupperInvite()) return false;
        player.advanceDay();
        player.resetActionPoints(3);
        return true;
    }

    bool canStudy() const {
        return player.getActionPoints() > 0 && player.getHealth() >= 20;
    }

    bool study() {
        if (!canStudy()) return false;
        const int gain = player.getStress() > 70 ? 4 : 8;
        player.useActionPoints(1);
        player.addAcademic(gain);
        player.addHealth(-3);
        player.addStress(5);
        return true;
    }

    bool sleep() {
        if (player.getActionPoints() == 0) return false;
        player.useActionPoints(1);
        player.addHealth(15);
        player.addStress(-8);
        return true;
    }
    Player player;
};
}
