#pragma once
#ifndef VISITOR_H
#define VISITOR_H

class Ship;
class EnemyShip;
class Crew;
class StarSystem;
class GameProgress;

class Visitor
{
public:
    virtual ~Visitor() {}

    // Pure virtual functions (required)
    virtual void VisitShip(Ship* ship) = 0;
    virtual void VisitEnemy(EnemyShip* enemy) = 0;
    virtual void VisitCrew(Crew* crew) = 0;
    virtual void VisitSystem(StarSystem* system) = 0;

    // Optional (non-pure) — Progress does NOT use Accept()
    virtual void Visit(GameProgress* gp) {}
};

#endif
