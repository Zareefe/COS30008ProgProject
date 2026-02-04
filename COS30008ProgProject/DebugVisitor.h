#pragma once
#ifndef DEBUG_VISITOR_H
#define DEBUG_VISITOR_H

#include "Visitor.h"
#include <iostream>
using namespace std;

class DebugVisitor : public Visitor
{
public:
    virtual void VisitShip(Ship* ship) override;
    virtual void VisitEnemy(EnemyShip* enemy) override;
    virtual void VisitCrew(Crew* crew) override;
    virtual void VisitSystem(StarSystem* system) override;
};

#endif
