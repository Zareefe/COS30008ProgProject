#pragma once
#ifndef PIRATE_FIGHTER_H
#define PIRATE_FIGHTER_H

#include "EnemyShip.h"

class PirateFighter : public EnemyShip
{
public:
    PirateFighter()
        : EnemyShip("Pirate Fighter", 40, 8) {
    }

    // Could override behavior later
};

#endif
