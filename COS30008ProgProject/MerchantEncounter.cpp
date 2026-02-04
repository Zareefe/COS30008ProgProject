#include "MerchantEncounter.h"
#include "Ship.h"
#include <iostream>
using namespace std;

void MerchantEncounter::Trigger(Ship& playerShip)
{
    cout << "\n=== EVENT: MERCHANT ENCOUNTER ===\n";
    cout << "You meet a friendly trader in deep space.\n";
    cout << "They offer minor repairs and a bit of fuel.\n";

    // Simple fixed buff for now
    playerShip.Repair(10);
    // crude hack: directly touch fuel for now (later, add method)
    cout << "Your hull after repairs: " << playerShip.GetHull() << endl;
}

std::string MerchantEncounter::GetName() const
{
    return "Merchant Encounter";
}
