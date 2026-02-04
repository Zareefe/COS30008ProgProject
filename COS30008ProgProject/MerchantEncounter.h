#pragma once
#ifndef MERCHANT_ENCOUNTER_H
#define MERCHANT_ENCOUNTER_H

#include "Event.h"

class MerchantEncounter : public Event
{
public:
    virtual void Trigger(Ship& playerShip) override;
    virtual std::string GetName() const override;
};

#endif
