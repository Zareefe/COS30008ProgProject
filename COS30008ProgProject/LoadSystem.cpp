#include "LoadSystem.h"
#include <fstream>
#include <iostream>
using namespace std;

bool LoadSystem::Load(const string& filename,
    Ship& ship,
    GameProgress& prog,
    string& outSystemName)
{
    ifstream in(filename);
    if (!in.is_open())
    {
        cout << "Could not open save file.\n";
        return false;
    }

    string header;
    while (in >> header)
    {
        if (header == "[Ship]")
        {
            int hull, shields, fuel, laser;
            int mk2, regen, lmk2, overcharge;

            if (!(in >> hull >> shields >> fuel >> laser
                >> mk2 >> regen >> lmk2 >> overcharge))
            {
                cout << "Error reading ship data.\n";
                return false;
            }

            ship.SetHull(hull);
            ship.SetShields(shields);
            ship.SetFuel(fuel);
            ship.SetLaserDamage(laser);

            ship.m_HasShieldMK2 = (mk2 == 1);
            ship.m_HasShieldRegen = (regen == 1);
            ship.m_HasLaserMK2 = (lmk2 == 1);
            ship.m_HasLaserOvercharge = (overcharge == 1);
        }
        else if (header == "[System]")
        {
            string sys;
            int danger;

            // Read 1-line system name
            in >> std::ws;    // eat whitespace
            std::getline(in, sys);
            in >> danger;

            outSystemName = sys;
        }
        else if (header == "[Progress]")
        {
            if (!(in >> prog.chapter
                >> prog.beaconsFound
                >> prog.inNebulaCorridor
                >> prog.nebulaJumpsSurvived
                >> prog.finalChaseStarted))
            {
                cout << "Error reading progress.\n";
                return false;
            }
        }
        else
        {
            cout << "Unknown save section: " << header << endl;
        }
    }

    return true;
}
