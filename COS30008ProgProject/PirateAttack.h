#ifndef PIRATE_ATTACK_H
#define PIRATE_ATTACK_H

#include "Event.h"

class PirateAttack : public Event
{
public:
    virtual void Trigger(Ship& playerShip) override;
    virtual std::string GetName() const override;
};

#endif
