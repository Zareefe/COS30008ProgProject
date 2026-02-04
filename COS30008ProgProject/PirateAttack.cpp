#include "PirateAttack.h"
#include "Ship.h"
#include <iostream>
using namespace std;

void PirateAttack::Trigger(Ship& playerShip)
{
    cout << "\n=== EVENT: PIRATE ATTACK! ===\n";
    cout << "A pirate raider opens fire on your ship!\n";

    // For now, simple fixed damage.
    playerShip.TakeDamage(20);

    cout << "Your hull is now: " << playerShip.GetHull() << endl;
    cout << "Your shields are now: " << playerShip.GetShields() << endl;
}

std::string PirateAttack::GetName() const
{
    return "Pirate Attack";
}
