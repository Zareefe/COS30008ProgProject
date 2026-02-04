#pragma once
#ifndef SAVE_VISITOR_H
#define SAVE_VISITOR_H

#include <fstream>
#include "Visitor.h"
#include "Ship.h"
#include "StarSystem.h"
#include "GameProgress.h"

class SaveVisitor : public Visitor
{
private:
    std::ofstream& out;

public:
    SaveVisitor(std::ofstream& o) : out(o) {}

    // Override EXACT names
    void VisitShip(Ship* s) override
    {
        out << "[Ship]\n";
        out << s->GetHull() << "\n"
            << s->GetShields() << "\n"
            << s->GetFuel() << "\n"
            << s->GetLaserDamage() << "\n"
            << s->HasShieldMK2() << "\n"
            << s->HasShieldRegen() << "\n"
            << s->HasLaserMK2() << "\n"
            << s->HasLaserOvercharge() << "\n";
    }

    void VisitSystem(StarSystem* sys) override
    {
        out << "[System]\n";
        out << sys->GetName() << "\n"
            << sys->GetDanger() << "\n";
    }

    // Required, even if empty
    void VisitEnemy(EnemyShip* enemy) override {}
    void VisitCrew(Crew* crew) override {}

    void Visit(GameProgress* gp) override
    {
        out << "[Progress]\n";
        out << gp->chapter << "\n"
            << gp->beaconsFound << "\n"
            << gp->inNebulaCorridor << "\n"
            << gp->nebulaJumpsSurvived << "\n"
            << gp->finalChaseStarted << "\n";
    }
};

#endif
