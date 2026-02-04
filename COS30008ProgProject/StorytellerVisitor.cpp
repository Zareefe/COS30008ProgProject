#include "StorytellerVisitor.h"
#include "Ship.h"
#include "StarSystem.h"

void StorytellerVisitor::VisitShip(Ship* ship)
{
    shipHull = ship->GetHull();
    shipFuel = ship->GetFuel();
}

void StorytellerVisitor::VisitSystem(StarSystem* system)
{
    systemDanger = system->GetDanger();
}
