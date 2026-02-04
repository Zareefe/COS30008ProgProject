#include "DebugVisitor.h"
#include "Ship.h"
#include "StarSystem.h"
#include <iostream>
using namespace std;

void DebugVisitor::VisitShip(Ship* ship)
{
    cout << "\n[DEBUG] Ship Inspection\n";
    cout << "Name: " << ship->GetName() << "\n";
    cout << "Hull: " << ship->GetHull() << "\n";
    cout << "Shields: " << ship->GetShields() << "\n";
    cout << "Fuel: " << ship->GetFuel() << "\n";
}

void DebugVisitor::VisitEnemy(EnemyShip* enemy)
{
    cout << "\n[DEBUG] EnemyShip Inspection (placeholder)\n";
}

void DebugVisitor::VisitCrew(Crew* crew)
{
    cout << "\n[DEBUG] Crew Inspection (placeholder)\n";
}

void DebugVisitor::VisitSystem(StarSystem* system)
{
    cout << "\n[DEBUG] StarSystem Inspection\n";
    cout << "System: " << system->GetName() << "\n";
    cout << "Danger Level: " << system->GetDanger() << "\n";
}
