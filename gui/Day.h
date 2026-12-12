#pragma once
#include "campus/Player.h"

namespace campus {
class Day {
public:
    Day() { player.resetActionPoints(3); }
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
