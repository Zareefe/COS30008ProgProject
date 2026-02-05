#include "GameEngine.h"
#include "PirateAttack.h"
#include "MerchantEncounter.h"
#include <random>
#include "EnemyShip.h"
#include "GameProgress.h"
#include "PirateFighter.h"
#include "StorytellerVisitor.h"
#include "AIStoryteller.h"
#include "SaveVisitor.h"
#include "LoadSystem.h"
#include "Ship.h"
#include <iostream>
#include <chrono>
#include <thread>

using namespace std;

GameEngine::GameEngine()
    : m_PlayerShip("Star Voyager", 100, 50, 10),
    m_Rng(std::random_device{}())
{
    // Initialize some test events
    m_Events[0] = new PirateAttack();
    m_Events[1] = new MerchantEncounter();

    // Setup star map
    m_StarMap.Add(StarSystem("Earth", 1));
    m_StarMap.Add(StarSystem("Alpha Centauri", 2));
    m_StarMap.Add(StarSystem("Sirius", 3));
    m_StarMap.Add(StarSystem("Nebula X", 4));
    m_StarMap.Add(StarSystem("Outpost Zeta", 5));

    // Setup Weapon Database (Hash Table)
    m_WeaponDB.Insert("LaserBlaster", Weapon("Laser Blaster", 12, 1));
    m_WeaponDB.Insert("PlasmaCannon", Weapon("Plasma Cannon", 20, 2));
    m_WeaponDB.Insert("IonBeam", Weapon("Ion Beam", 8, 1));
    m_WeaponDB.Insert("ProtonTorpedo", Weapon("Proton Torpedo", 35, 3));

    // Build upgrade tree
    m_UpgradeTree.BuildBasicTree();

    // Add some sample items to inventory
    m_Inventory.AddItem(InventoryItem("Medkit", "Health"));
    m_Inventory.AddItem(InventoryItem("Fuel Cell", "Fuel"));
    m_Inventory.AddItem(InventoryItem("Titanium Plate", "Material"));
    m_Inventory.AddItem(InventoryItem("Laser Module", "Weapon Part"));

    //Debugging Purposes
    auto safeLoadMusic = [&](sf::Music& m, const std::string& file) {
        if (!m.openFromFile(file)) {
            std::cout << "AUDIO ERROR: Failed to load " << file << "\n";
        }
        };

    auto safeLoadSound = [&](sf::SoundBuffer& b, sf::Sound& s, const std::string& file) {
        if (!b.loadFromFile(file)) {
            std::cout << "AUDIO ERROR: Failed to load " << file << "\n";
        }
        s.setBuffer(b);
        };

    // ===== LOAD AUDIO SAFELY =====
    safeLoadMusic(mainMenuMusic, "main_menu.ogg");
    safeLoadMusic(introMusic, "textintro.wav");

    safeLoadSound(laserBuffer, laserSound, "laser.ogg");
    safeLoadSound(explosionBuffer, explosionSound, "explosion.ogg");
    safeLoadSound(alarmBuffer, alarmSound, "imperial_alarm.ogg");
    safeLoadSound(warpBuffer, warpSound, "warp.wav");
}

GameEngine::~GameEngine()
{
    // Clean up event pointers
    for (int i = 0; i < 2; ++i)
    {
        delete m_Events[i];
        m_Events[i] = nullptr;
    }
}

void TypeText(const string& text, int delayMs = 20)
{
    for (char c : text)
    {
        cout << c << flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
}

void ShowStarshipASCII()
{
    TypeText(
        "                           /\\\n"
        "                          /  \\\n"
        "                         /    \\\n"
        "                        /______\\\n"
        "                /\\      \\      /      /\\\n"
        "               /  \\      \\    /      /  \\\n"
        "              /____\\      \\  /      /____\\\n"
        "             /      \\      \\/      /      \\\n"
        "            /        \\     ||     /        \\\n"
        "           /          \\    ||    /          \\\n"
        "          /    /\\      \\   ||   /      /\\    \\\n"
        "         /    /  \\      \\  ||  /      /  \\    \\\n"
        "        /    /    \\______\\ || /______/    \\    \\\n"
        "       /____/             \\  /             \\____\\\n"
        "      /    /   .--------.  \\/   .--------.  \\    \\\n"
        "     |    /   /          \\     /          \\  \\    |\n"
        "     |   |   |  ( )   ( ) |   |  ( )   ( ) |  |   |\n"
        "     |    \\   \\          /     \\          /   /    |\n"
        "      \\    \\   '--------'        '--------'   /    /\n"
        "       \\    \\________________________________/    /\n"
        "        \\                                        /\n"
        "         \\______________________________________/\n"
        "                  /__|__\\     /__|__\\\n"
        "                 |___  ___|  |___  ___|\n"
        "                     \\/          \\/\n",
        0.5  // Fast typing speed for ASCII
    );
}

void GameEngine::ShowBackstory()
{
    system("cls"); // optional (Windows)

    // stop menu music before intro
    mainMenuMusic.stop();

    // play intro typewriter / ambience
    introMusic.setLoop(false);
    introMusic.play();

    cout << "\n=== Galaxy Escape Intro ===\n";
    cout << "Press ENTER to play the intro.\n";
    cout << "Press 's' then ENTER to skip it.\n\n";

    // Clear leftover newline from previous input
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    string input;
    getline(cin, input);

    bool skip = false;
    if (!input.empty() && (input[0] == 's' || input[0] == 'S'))
    {
        skip = true;
        cout << "\n[Intro Skipped]\n\n";
    }

    // If player chooses to skip, go directly to the end message
    if (skip)
    {
        TypeText("====================================================\n", 5);
        TypeText("Press ENTER to begin your escape...", 50);
        cin.get();
        return;
    }

    // Otherwise, play the full story typing text
    TypeText("====================================================\n", 5);
    TypeText("                GALAXY ESCAPE – BACKSTORY\n", 5);
    TypeText("====================================================\n\n", 5);

    TypeText("Year 2279.\n\n");
    TypeText("The United Colonial Republic has fallen.\n\n");
    TypeText("The Dominion Armada has seized control of the major star lanes,\n", 10);
    TypeText("and their patrols now hunt down every remaining Republic vessel.\n\n", 10);

    TypeText("Most of the fleet has been destroyed… but a few ships escaped.\n\n", 10);

    TypeText("You are the captain of the Star Voyager, a mid-class scout ship.\n", 10);
    TypeText("Your last mission was to evacuate civilians from Arcadia Prime,\n", 10);
    TypeText("but the Dominion arrived sooner than expected.\n\n", 10);

    TypeText("The evacuation failed.\n", 20);
    TypeText("Arcadia Prime burned.\n\n", 20);

    TypeText("Your only option now is to flee into the Outer Rim —\n", 10);
    TypeText("a lawless frontier filled with pirates, storms, lost colonies,\n", 10);
    TypeText("ancient artifacts, and strange anomalies.\n\n", 10);

    TypeText("Your ship took damage during the escape.\n", 15);
    TypeText("Hull is compromised, fuel is limited, and the crew is exhausted.\n", 15);
    TypeText("But rumors speak of a hidden sanctuary far beyond the Nebula X region:\n", 15);
    TypeText("The Free Systems Collective — the last safe haven.\n\n", 15);

    TypeText("Every jump is a risk.\n", 30);
    TypeText("Every system hides danger… or opportunity.\n\n", 30);

    TypeText("Your journey begins now.\n", 40);
    TypeText("====================================================\n\n", 5);

    TypeText("Press ENTER to begin your escape...", 50);
    cin.get();
    introMusic.stop();
}


void GameEngine::ShowControls()
{
    cout << "\n=== COMMANDS ===\n";
    cout << " j = jump forward\n";
    cout << " b = jump backward\n";
    cout << " i = inspect ship/system\n";
    cout << " u = use inventory item\n";
    cout << " s = view scheduled events\n";
    cout << " h = view travel history\n";
    cout << " v = Save Game\n";
    cout << " l = Load Game\n";
    cout << " q = quit game\n";
}

void GameEngine::ShowMainMenu()
{
    if (mainMenuMusic.getStatus() != sf::Music::Playing)
    {
        mainMenuMusic.setLoop(true);
        mainMenuMusic.play();
    }

    ShowStarshipASCII();
    cout << "\n";
    cout << "=============================\n";
    cout << "      GALAXY ESCAPE (WIP)   \n";
    cout << "=============================\n";
    cout << "1. Continue Game\n";
    cout << "2. Start New Game\n";
    cout << "3. Save Game\n";
    cout << "4. Load Game\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

void GameEngine::StartNewGame()
{
    ResetGameState();

    mainMenuMusic.stop();
    cout << "\nStarting new game...\n";
    cout << "Your ship: " << m_PlayerShip.GetName() << endl;
    cout << "Hull: " << m_PlayerShip.GetHull()
        << ", Shields: " << m_PlayerShip.GetShields()
        << ", Fuel: " << m_PlayerShip.GetFuel() << endl;

    // Reset travel history and ensure current star is at beginning of star map.
    // (If your DoublyLinkedList doesn't provide reset, just rely on constructor.)
    // Start main interactive gameplay loop:
    ShowBackstory();
    StartGameLoop();
}

void GameEngine::StartGameLoop()
{
    m_IsRunning = true;

    while (m_IsRunning && !m_PlayerShip.IsDestroyed())
    {
        cout << "\n=====================================\n";
        cout << "Current System: " << m_StarMap.GetCurrent().GetName() << endl;
        cout << "Hull: " << m_PlayerShip.GetHull()
            << " | Shields: " << m_PlayerShip.GetShields()
            << " | Fuel: " << m_PlayerShip.GetFuel() << endl;
        cout << "=====================================\n";

        // 🔥 ALWAYS show controls EVERY loop:
        ShowControls();

        cout << "\nEnter command: ";
        char cmd;
        cin >> cmd;

        switch (cmd)
        {
        case 'j': // jump forward
            TravelForward();
            break;
        case 'b': // back
            TravelBackward();
            break;
        case 'i': // inspect with DebugVisitor
        {
            DebugVisitor dbg;
            m_PlayerShip.Accept(&dbg);
            m_StarMap.GetCurrent().Accept(&dbg);
            break;
        }
        case 's':
            cout << "\nScheduled events queue:\n";
            m_EventQueue.Print();
            break;
        case 'u':
            UseInventoryItem();
            break;
        case 'h':
            m_TravelHistory.Print();
            break;
        case 'v':
            SaveGame();
            break;
        case 'l':
            LoadGame();
            break;
        case 'q':
            cout << "Quitting to main menu...\n";
            m_IsRunning = false;
            break;
        default:
            cout << "Unknown command.\n";
            break;
        }

        // check if ship destroyed
        if (m_PlayerShip.IsDestroyed())
        {
            cout << "\nYour ship has been destroyed. Game over.\n";
            m_IsRunning = false;
        }
    }

    cout << "Exiting gameplay loop.\n";
}

void GameEngine::TravelForward()
{
    // consume fuel
    if (m_PlayerShip.GetFuel() <= 0)
    {
        cout << "Not enough fuel to jump forward.\n";
        return;
    }

    m_PlayerShip.ConsumeFuel(1);
    // record current into travel history BEFORE moving
    m_TravelHistory.Add(m_StarMap.GetCurrent());
    if (m_StarMap.MoveNext())
    {
        cout << "Jumped to: " << m_StarMap.GetCurrent().GetName() << endl;
        warpSound.play();
    }
    else
    {
        cout << "You are at the last known system. Can't jump forward.\n";
    }

    // After arrival, process events
    ProcessArrivalEvents();
}

void GameEngine::TravelBackward()
{
    if (m_StarMap.MovePrev())
    {
        cout << "Moved back to: " << m_StarMap.GetCurrent().GetName() << endl;
        warpSound.play();

        // small fuel penalty
        m_PlayerShip.ConsumeFuel(1);
        m_TravelHistory.Add(m_StarMap.GetCurrent());
        ProcessArrivalEvents();
    }
    else
    {
        cout << "Can't move backward from here.\n";
    }
}

void GameEngine::ProcessArrivalEvents()
{
    // Step 1: Storyteller evaluation
    m_PlayerShip.Accept(&m_StoryVisitor);
    m_StarMap.GetCurrent().Accept(&m_StoryVisitor);
    m_Storyteller.Evaluate(m_StoryVisitor, m_EventQueue);

    // Step 2: Check scheduled events
    if (!m_EventQueue.IsEmpty())
    {
        string ev;
        if (m_EventQueue.Dequeue(ev))
        {
            cout << "\n[Scheduled Event Triggered] " << ev << endl;
            HandleScheduledEventString(ev);
            CheckStoryProgress();
            return;
        }
    }

    // Step 3: No scheduled event → roll a random one
    std::uniform_int_distribution<int> dist(0, 4);
    int roll = dist(m_Rng);

    // 0 or 1 → existing custom Event objects
    if (roll < 2 && m_Events[roll] != nullptr)
    {
        cout << "\n[Random Event] Triggering: " << m_Events[roll]->GetName() << endl;
        m_Events[roll]->Trigger(m_PlayerShip);
    }
    else if (roll == 2)
    {
        // Pirate ambush with flavour lines
        cout << "\n[Random Event] Pirate Ambush detected!\n";

        // random pirate taunts
        std::vector<std::string> pirateTaunts = {
            "Pirate: \"Hand over your cargo and we might let you limp away.\"",
            "Pirate: \"Just another Republic slob. Prepare to be boarded!\"",
            "Pirate: \"Your hull looks tasty — we'll take it.\"",
            "Pirate: \"Surrender and we'll be merciful... maybe.\""
        };
        std::uniform_int_distribution<int> t(0, (int)pirateTaunts.size() - 1);
        cout << pirateTaunts[t(m_Rng)] << "\n\n";

        cout << "1. Fight\n";
        cout << "2. Attempt to flee immediately (50% success)\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;

        if (choice == 2)
        {
            std::uniform_int_distribution<int> fleeChance(0, 1);
            if (fleeChance(m_Rng) == 1)
            {
                cout << "\nYou successfully escaped the pirates!\n";
                CheckStoryProgress();
                return;
            }
            else
            {
                cout << "\nFlee failed! Prepare for battle.\n";
            }
        }

        PirateFighter pirate;
        BattleWithEnemy(&pirate);
    }
    else if (roll == 3)
    {
        // ⭐ Distress Signal Event ⭐
        cout << "\n[Random Event] Distress Signal Detected!\n";
        cout << "A civilian transport is under attack.\n\n";
        cout << "1. Respond to the distress call (risk battle)\n";
        cout << "2. Ignore it\n";
        cout << "Choose: ";

        int c;
        cin >> c;

        if (c == 1)
        {
            cout << "\nYou engage the pirate attacker!\n";
            PirateFighter pirate;
            BattleWithEnemy(&pirate);

            if (!m_PlayerShip.IsDestroyed())
            {
                cout << "\nThe civilians thank you. Reward: +40 shield, +2 fuel.\n";
                m_PlayerShip.SetShields(m_PlayerShip.GetShields() + 40);
                m_PlayerShip.AddFuel(2);
            }
        }
        else
        {
            cout << "\nYou ignore the distress call.\n";
        }
    }
    else if (roll == 4)
    {
        // ⭐ Abandoned Outpost / Salvage Event ⭐
        cout << "\n[Random Event] You discover an abandoned outpost drifting in space.\n";
        cout << "1. Explore it (risk but high reward)\n";
        cout << "2. Salvage parts (+2 fuel)\n";
        cout << "3. Ignore it\n";
        cout << "Choose: ";

        int c;
        cin >> c;

        if (c == 1)
        {
            std::uniform_int_distribution<int> chance(0, 2);
            int r = chance(m_Rng);

            if (r == 0)
            {
                cout << "\nA hidden trap explodes! You take 10 damage.\n";
                m_PlayerShip.TakeDamage(10);
            }
            else
            {
                cout << "\nYou find valuable components! +25 hull, +1 fuel.\n";
                m_PlayerShip.Repair(25);
                m_PlayerShip.AddFuel(1);
            }
        }
        else if (c == 2)
        {
            cout << "\nYou salvage scrap metal. +2 fuel.\n";
            m_PlayerShip.AddFuel(2);
        }
        else
        {
            cout << "\nYou leave the outpost untouched.\n";
        }
    }
    else
    {
        cout << "\n[Random Event] Quiet arrival, nothing significant.\n";
    }

    // Step 4: Check story progression after events
    CheckStoryProgress();
}

void GameEngine::UseInventoryItem()
{
    cout << "\n=== Inventory ===\n";

    // List items with index numbers
    int index = 1;
    for (auto it = m_Inventory.begin(); it != m_Inventory.end(); ++it)
    {
        cout << index << ". " << it->GetName() << " (" << it->GetType() << ")\n";
        index++;
    }

    if (index == 1)
    {
        cout << "Your inventory is empty.\n";
        return;
    }

    cout << "Select item number to use (0 to cancel): ";
    int choice;
    cin >> choice;

    if (choice <= 0) return;

    // Find chosen item
    index = 1;
    for (auto it = m_Inventory.begin(); it != m_Inventory.end(); ++it)
    {
        if (index == choice)
        {
            string name = it->GetName();

            if (name == "Medkit")
            {
                cout << "\nYou use a Medkit. +30 hull.\n";
                m_PlayerShip.Repair(30);
            }
            else if (name == "Fuel Cell")
            {
                cout << "\nYou use a Fuel Cell. +5 fuel.\n";
                m_PlayerShip.AddFuel(3);
            }
            else if (name == "Titanium Plate")
            {
                cout << "\nTitanium Plate installed. +20 shields.\n";
                m_PlayerShip.SetShields(m_PlayerShip.GetShields() + 20);
            }
            else if (name == "Laser Module")
            {
                cout << "\nLaser Module integrated. Laser damage permanently increased.\n";
                m_PlayerShip.IncreaseDamage(5);  // You might need to add this setter
            }

            // Remove item after using
            m_Inventory.RemoveAt(choice - 1);

            return;
        }
        index++;
    }

    cout << "Invalid selection.\n";
}

void GameEngine::HandleScheduledEventString(const string& ev)
{
    if (ev.find("Pirate") != string::npos || ev.find("Ambush") != string::npos)
    {
        alarmSound.play();
        PirateFighter pirate;
        BattleWithEnemy(&pirate);
    }
    else if (ev.find("Merchant") != string::npos)
    {
        cout << "\nA Merchant vessel hails you.\n";
        cout << "\"Captain, you look damaged. Need supplies?\"\n\n";

        cout << "1. Buy repairs (+30 hull) [Costs 1 fuel]\n";
        cout << "2. Buy fuel (+3 fuel) [Costs 5 hull]\n";
        cout << "3. Request free assistance (small chance)\n";
        cout << "4. Decline\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            if (m_PlayerShip.GetFuel() > 0)
            {
                m_PlayerShip.ConsumeFuel(1);
                m_PlayerShip.Repair(30);
                cout << "\nMerchant repairs your hull.\n";
            }
            else cout << "\nNot enough fuel to pay!\n";
            break;

        case 2:
            m_PlayerShip.TakeDamage(5);
            m_PlayerShip.AddFuel(3);
            cout << "\nMerchant hands over fuel drums.\n";
            break;

        case 3:
        {
            std::uniform_int_distribution<int> dist(0, 1);
            if (dist(m_Rng) == 1)
            {
                cout << "\nMerchant: \"Alright, here you go... stay safe.\"\n";
                m_PlayerShip.Repair(50);
                m_PlayerShip.AddFuel(5);
            }
            else
            {
                cout << "\nMerchant: \"Sorry, can't help you for free.\"\n";
            }
            break;
        }

        default:
            cout << "\nYou decline the offer.\n";
            break;
        }
    }
    else if (ev.find("Fuel Cache") != string::npos)
    {
        cout << "You found a hidden fuel cache. Gained 3 fuel units.\n";
        // To modify fuel: add helper method or cheat by direct friend access - better to add a temporary method:
        // Implemented below: Ship::AddFuel(int)
        m_PlayerShip.ConsumeFuel(-3); // uses negative consume to add fuel (if implemented)
        cout << "Fuel is now: " << m_PlayerShip.GetFuel() << endl;
    }
    else if (ev.find("Dominion") != string::npos)
    {
        cout << "A Dominion patrol scans the area—hard fight incoming.\n";
        alarmSound.play();
        EnemyShip dominion("Dominion Frigate", 70, 12);
        BattleWithEnemy(&dominion);
    }
    else
    {
        cout << "Unhandled scheduled event: " << ev << endl;
    }
}

void GameEngine::BattleWithEnemy(EnemyShip* enemy)
{
    cout << "\n=== BATTLE: " << enemy->GetName() << " ===\n";
    // insert near start of BattleWithEnemy, after cout << "\n=== BATTLE: " << enemy->GetName() << " ===\n";
    {
        // enemy-specific intro lines
        std::string ename = enemy->GetName();
        std::vector<std::string> lines;

        if (ename.find("Pirate") != std::string::npos ||
            ename.find("pirate") != std::string::npos)
        {
            lines = {
                "\"We'll take everything that isn't bolted down!\"",
                "\"Screechers, prepare to board!\"",
                "\"No witnesses. No survivors.\""
            };
        }
        else if (ename.find("Dominion") != std::string::npos ||
            ename.find("Flagship") != std::string::npos)
        {
            lines = {
                "\"This is the Dominion Armada. Surrender or be annihilated.\"",
                "\"Republic scum, your resistance is futile.\"",
                "\"You will be catalogued as a rebel threat and purged.\""
            };
        }
        else
        {
            lines = {
                "\"Enemy vessel detected. Prepare for combat.\"",
                "\"Stand by weapons and brace for impact.\""
            };
        }

        // print one randomly
        std::uniform_int_distribution<int> td(0, (int)lines.size() - 1);
        cout << ename << ": " << lines[td(m_Rng)] << "\n";
    }
    Stack<string> localActionStack; // track actions this battle

    while (!enemy->IsDestroyed() && !m_PlayerShip.IsDestroyed())
    {
        cout << "\nEnemy Hull: " << enemy->GetHull()
            << " | Your Hull: " << m_PlayerShip.GetHull()
            << " | Shields: " << m_PlayerShip.GetShields() << "\n";

        cout << "Choose action: 1) Fire Laser (10 dmg)  2) Repair (10)  3) Flee\n";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            laserSound.play();
            cout << "You fire your lasers!\n";
            enemy->TakeDamage(m_PlayerShip.GetLaserDamage());
            localActionStack.Push("Fired Laser");
            // If user have the upgrade, permanently receieve generating shields
            if (m_PlayerShip.HasShieldRegen())
            {
                m_PlayerShip.SetShields(m_PlayerShip.GetShields() + 3);
                cout << "(Shield Regenerator restores +3 shields)\n";
            }
        }
        else if (choice == 2)
        {
            cout << "You attempt quick repairs!\n";
            m_PlayerShip.Repair(10);
            localActionStack.Push("Repaired 10");
            // If user have the upgrade, permanently receieve generating shields
            if (m_PlayerShip.HasShieldRegen())
            {
                m_PlayerShip.SetShields(m_PlayerShip.GetShields() + 3);
                cout << "(Shield Regenerator restores +3 shields)\n";
            }
        }
        else if (choice == 3)
        {
            cout << "Attempting to flee...\n";
            // Basic flee check
            std::uniform_int_distribution<int> fleeDist(0, 1);
            if (fleeDist(m_Rng) == 0)
            {
                cout << "Flee successful!\n";
                m_TravelHistory.Add(m_StarMap.GetCurrent());
                // move back if possible
                if (m_StarMap.MovePrev())
                    cout << "You escaped to: " << m_StarMap.GetCurrent().GetName() << endl;
                return;
            }
            else
            {
                cout << "Flee failed!\n";
                localActionStack.Push("Failed Flee");
            }
        }
        else
        {
            cout << "Invalid choice.\n";
            continue;
        }

        // Enemy acts if still alive
        if (!enemy->IsDestroyed())
        {
            cout << enemy->GetName() << " opens fire! (Damage: " << enemy->GetFirepower() << ")\n";
            m_PlayerShip.TakeDamage(enemy->GetFirepower());
        }
    }

    if (enemy->IsDestroyed())
    {
        explosionSound.play();
        cout << "\nYou destroyed the " << enemy->GetName() << "!\n";

        // enemy final line
        if (enemy->GetName().find("Pirate") != std::string::npos)
            cout << "Pirate: \"You'll pay for this!\"\n";
        else if (enemy->GetName().find("Dominion") != std::string::npos)
            cout << "Dominion: \"This engagement will be reported. Reinforcements en route.\" \n";

        // record actions ...
        string act;
        while (localActionStack.Pop(act))
            m_ActionHistory.Push(act);

        // reward: small hull repair and fuel
        m_PlayerShip.Repair(10);
        m_PlayerShip.ConsumeFuel(-1); // or AddFuel(1)
        cout << "Loot salvaged: +10 hull, +1 fuel\n";
    }
    else if (m_PlayerShip.IsDestroyed())
    {
        cout << "\nYou were destroyed in combat...\n";
        cout << "Final transmission: \"Tell them... we fought...\" \n";
    }
}

void GameEngine::CheckStoryProgress()
{
    string current = m_StarMap.GetCurrent().GetName();

    // --------------------------------------------------
    // CHAPTER 1 – Reach Sirius
    // --------------------------------------------------
    if (m_Progress.chapter == 1)
    {
        if (current == "Sirius")
        {
            cout << "\n=== STORY EVENT: Reaching the Edge ===\n";
            cout << "You escaped the inner systems! Now entering the Fringe Worlds.\n";
            cout << "Objective Updated: Find 3 Navigation Beacons.\n";

            cout << "\nTip: Enemies will drop the Navigation Beacons!\n";

            m_Progress.chapter = 2;
            OfferUpgrade(m_UpgradeTree.GetCurrent());
        }
        return;
    }

    // --------------------------------------------------
    // CHAPTER 2 – Collect 3 Beacons (GUARANTEED)
    // --------------------------------------------------
    if (m_Progress.chapter == 2)
    {
        // If the player moves to ANY of these systems, they always get a beacon.
        if (current == "Alpha Centauri" ||
            current == "Sirius" ||
            current == "Nebula X" ||
            current == "Outpost Zeta")
        {
            if (!m_Progress.visitedSystems.count(current))
            {
                m_Progress.visitedSystems.insert(current);
                m_Progress.beaconsFound++;

                cout << "\n=== STORY EVENT: Navigation Beacon Found! ===\n";
                cout << "Beacons Found: " << m_Progress.beaconsFound << " / 3\n";
            }
        }

        if (m_Progress.beaconsFound >= 3)
        {
            cout << "\n=== COORDINATES UNLOCKED ===\n";
            cout << "You now know how to traverse Nebula X.\n";
            m_Progress.chapter = 3;
            OfferUpgrade(m_UpgradeTree.GetCurrent());
        }

        return;
    }

    // --------------------------------------------------
    // CHAPTER 3 – Nebula Corridor
    // --------------------------------------------------
    if (m_Progress.chapter == 3)
    {
        if (!m_Progress.inNebulaCorridor && current == "Nebula X")
        {
            cout << "\n=== ENTERING NEBULA X ===\n";
            cout << "Ion storms intensify. Dominion scouts detected.\n";

            m_Progress.inNebulaCorridor = true;
            m_Progress.nebulaJumpsSurvived = 0;
        }

        if (m_Progress.inNebulaCorridor)
        {
            m_Progress.nebulaJumpsSurvived++;
            cout << "Nebula jumps survived: "
                << m_Progress.nebulaJumpsSurvived << " / 3\n";

            if (m_Progress.nebulaJumpsSurvived >= 3)
            {
                cout << "\n=== NEBULA PASSAGE CLEARED ===\n";
                cout << "Dominion Flagship detected approaching Outpost Zeta.\n";

                m_Progress.chapter = 4;
                OfferUpgrade(m_UpgradeTree.GetCurrent());
            }
        }

        return;
    }

    // --------------------------------------------------
    // CHAPTER 4 – Final Chase (GUARANTEED when at Outpost Zeta)
    // --------------------------------------------------
    if (m_Progress.chapter == 4 && !m_Progress.finalChaseStarted)
    {
        if (current == "Outpost Zeta")
        {
            m_Progress.finalChaseStarted = true;

            cout << "\n=== FINAL CHASE INITIATED ===\n";
            cout << "Dominion Flagship jumps into your sector!\n";

            EnemyShip flagship("Dominion Flagship", 120, 15);

            // Give player a small prep bonus
            cout << "Your crew performs emergency repairs and recharges shields before the flagship arrives.\n";
            m_PlayerShip.Repair(20);
            m_PlayerShip.SetShields(m_PlayerShip.GetShields() + 20);
            m_PlayerShip.AddFuel(2);
            BattleWithEnemy(&flagship);

            if (!m_PlayerShip.IsDestroyed())
            {
                cout << "\n=== YOU REACH THE FREE SYSTEMS COLLECTIVE ===\n";
                cout << "You escaped the Dominion. The galaxy is safe.\n";
                cout << "=== YOU WIN! ===\n";
                m_IsRunning = false;
            }
        }
    }
}


void GameEngine::OfferUpgrade(UpgradeNode* node)
{
    if (!node) return;

    cout << "\n=== UPGRADE AVAILABLE ===\n";
    cout << node->GetName() << "\n";
    cout << node->GetDescription() << "\n\n";

    // Check children
    UpgradeNode* left = node->left;
    UpgradeNode* right = node->right;

    if (!left && !right)
    {
        cout << "No further upgrades available.\n";
        return;
    }

    cout << "Choose your upgrade:\n";

    if (left)
        cout << "1. " << left->GetName() << "\n";
    if (right)
        cout << "2. " << right->GetName() << "\n";

    int choice;
    cin >> choice;

    UpgradeNode* selected = nullptr;

    if (choice == 1 && left)  selected = left;
    else if (choice == 2 && right) selected = right;
    else
    {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "\n=== Upgrade Acquired: " << selected->GetName() << " ===\n";

    // Apply effects to ship
    string name = selected->GetName();

    if (name == "Shield MK2")              m_PlayerShip.UnlockShieldMK2();
    if (name == "Shield Regenerator")      m_PlayerShip.UnlockShieldRegen();
    if (name == "Laser MK2")               m_PlayerShip.UnlockLaserMK2();
    if (name == "Laser Overcharge")        m_PlayerShip.UnlockLaserOvercharge();

    // Move progression deeper into the tree
    m_UpgradeTree.SetCurrent(selected); // we'll add this next
}

void GameEngine::SaveGame()
{
    std::ofstream out("save.txt");
    if (!out.is_open())
    {
        cout << "Failed to save game.\n";
        return;
    }

    SaveVisitor visitor(out);

    // Visit the Ship (calls VisitShip)
    m_PlayerShip.Accept(&visitor);

    // Visit the current system (calls VisitSystem)
    m_StarMap.GetCurrent().Accept(&visitor);

    // Visit GameProgress directly (does not have Accept)
    visitor.Visit(&m_Progress);

    cout << "\nGame saved successfully!\n";
}

void GameEngine::LoadGame()
{
    string systemName;

    if (!LoadSystem::Load("save.txt", m_PlayerShip, m_Progress, systemName))
    {
        cout << "No save file found or failed to load.\n";
        return;
    }

    // Move player to correct star system
    if (!m_StarMap.MoveTo(systemName))
    {
        cout << "Warning: Could not move to saved system. Using current location.\n";
    }

    cout << "\nGame loaded successfully!\n";
}

void GameEngine::ResetGameState()
{
    // Reset ship to default starting stats
    m_PlayerShip = Ship("Star Voyager", 100, 50, 10);

    // Reset story progress to defaults
    m_Progress = GameProgress();   

    // Clear travel history 
    m_TravelHistory.Clear();

    // Clear event queue + action history
    m_EventQueue.Clear();
    m_ActionHistory.Clear();

    // Reset star map to the first system (Earth)
    m_StarMap.MoveTo("Earth");
}

void GameEngine::Run()
{
    int choice = -1;

    do
    {
        ShowMainMenu();
        cin >> choice;

        switch (choice)
        {
        case 1: // Continue Game
        {
            mainMenuMusic.stop();
            std::ifstream test("save.txt");
            if (!test.is_open())
            {
                cout << "\nNo save file found. Please start a new game.\n";
                break;
            }

            cout << "\nLoading saved game...\n";
            string systemName;

            if (!LoadSystem::Load("save.txt", m_PlayerShip, m_Progress, systemName))
            {
                cout << "Failed to load save file.\n";
                break;
            }

            if (!m_StarMap.MoveTo(systemName))
            {
                cout << "Warning: System in save not found. Using default.\n";
            }

            cout << "Game loaded. Resuming...\n";
            StartGameLoop();
            break;
        }

        case 2: // New Game
            StartNewGame();
            break;

        case 3: // Save
            SaveGame();
            break;

        case 4: // Load
            LoadGame();
            break;

        case 0:
            cout << "Exiting game. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }

    } while (choice != 0);
}
