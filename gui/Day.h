#pragma once
#include "campus/Player.h"

namespace campus {
class Day {
public:
    Day() { player.resetActionPoints(3); }
    bool nextDay() {
        if (player.getActionPoints() != 0 || player.isWeekEnd()) return false;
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
