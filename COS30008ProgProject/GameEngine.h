#pragma once
#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include "Ship.h"
#include "Event.h"
#include "SinglyLinkedList.h"
#include "StarSystem.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "Weapon.h"
#include "UpgradeTree.h"
#include "Inventory.h"
#include "InventoryItem.h"
#include "DebugVisitor.h" 
#include "AIStoryteller.h"
#include "StorytellerVisitor.h"
#include <random>
#include "EnemyShip.h"
#include "PirateFighter.h"
#include <SFML/Audio.hpp>
#include "GameProgress.h"

class GameEngine
{
private:
    Ship m_PlayerShip;

    SinglyLinkedList<StarSystem> m_TravelHistory;
    DoublyLinkedList<StarSystem> m_StarMap;
    Queue<string> m_EventQueue;
    Stack<string> m_ActionHistory;
    HashTable<string, Weapon> m_WeaponDB;
    UpgradeTree m_UpgradeTree;
    Inventory<InventoryItem> m_Inventory;   
    AIStoryteller m_Storyteller;   // NEW
    StorytellerVisitor m_StoryVisitor; // NEW
    GameProgress m_Progress;

    // === AUDIO ===
    sf::Music mainMenuMusic;
    sf::Music introMusic;
    sf::SoundBuffer laserBuffer;
    sf::SoundBuffer explosionBuffer;
    sf::SoundBuffer alarmBuffer;
    sf::SoundBuffer warpBuffer;

    sf::Sound laserSound;
    sf::Sound explosionSound;
    sf::Sound alarmSound;
    sf::Sound warpSound;

    Event* m_Events[2];

    void ShowMainMenu();
    void StartNewGame();

    void StartGameLoop();                      // real gameplay loop
    void TravelForward();                      // jump forward
    void TravelBackward();                     // jump backward
    void ProcessArrivalEvents();               // called after arriving
    void HandleScheduledEventString(const string& ev);
    void BattleWithEnemy(EnemyShip* enemy);    // simple combat routine
    void ShowBackstory();
    void CheckStoryProgress();
    void UseInventoryItem();
    void OfferUpgrade(UpgradeNode* node);
    void ShowControls();
    void SaveGame();
    void LoadGame();
    void ResetGameState();

    // random engine
    std::mt19937 m_Rng;

public:
    GameEngine();
    ~GameEngine();

    bool m_IsRunning = false;

    void Run();
};

#endif

