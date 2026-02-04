#pragma once
#ifndef STORYTELLER_VISITOR_H
#define STORYTELLER_VISITOR_H

#include "Visitor.h"
#include <iostream>
using namespace std;

class StorytellerVisitor : public Visitor
{
public:
    int shipHull = 0;
    int shipFuel = 0;
    int systemDanger = 0;

    virtual void VisitShip(Ship* ship) override;
    virtual void VisitEnemy(EnemyShip* enemy) override {}
    virtual void VisitCrew(Crew* crew) override {}
    virtual void VisitSystem(StarSystem* system) override;
};

#endif
