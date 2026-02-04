#pragma once
#ifndef AI_STORYTELLER_H
#define AI_STORYTELLER_H

#include <string>
#include <iostream>
#include "StorytellerVisitor.h"
#include "Queue.h"
using namespace std;

class AIStoryteller
{
private:
    int threatLevel = 1;  // grows over time

public:
    AIStoryteller() {}

    void Evaluate(StorytellerVisitor& data, Queue<string>& eventQueue)
    {
        cout << "\n=== AI STORYTELLER EVALUATION ===\n";

        cout << "Ship Hull: " << data.shipHull << endl;
        cout << "Fuel: " << data.shipFuel << endl;
        cout << "System Danger: " << data.systemDanger << endl;
        cout << "Threat Level: " << threatLevel << endl;

        // RULE 1: player low hull → send friendly event
        if (data.shipHull < 40)
        {
            cout << "[Storyteller] Ship is damaged → scheduling a Merchant Encounter.\n";
            eventQueue.Enqueue("Merchant Rescue Ship");
        }

        // RULE 2: low fuel → send fuel cache event
        if (data.shipFuel < 3)
        {
            cout << "[Storyteller] Fuel is low → sending Fuel Cache event.\n";
            eventQueue.Enqueue("Fuel Cache Found");
        }

        // RULE 3: high system danger → spawn a hostile event
        if (data.systemDanger > 3)
        {
            cout << "[Storyteller] Dangerous system → scheduling Pirate Ambush.\n";
            eventQueue.Enqueue("Pirate Ambush");
        }

        // RULE 4: ramping threat over time
        threatLevel++;
        if (threatLevel % 3 == 0)
        {
            cout << "[Storyteller] Threat increasing → scheduling Dominion Patrol.\n";
            eventQueue.Enqueue("Dominion Patrol");
        }
    }
};

#endif
