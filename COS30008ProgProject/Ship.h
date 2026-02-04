#pragma once
#ifndef SHIP_H
#define SHIP_H

#include <string>
#include "Visitable.h"
using namespace std;

// Ship class represents the player's ship.
// Later we will add Visitor, upgrades, etc.
class Ship : public Visitable
{
private:
    string m_Name;
    int m_Hull;     // Ship health
    int m_Shields;  // Shield strength
    int m_Fuel;     // Fuel units
    int m_LaserDamage = 10;

public:
    Ship();
    Ship(const string& name, int hull, int shields, int fuel);

    // Basic getters
    string GetName() const;
    int GetHull() const;
    int GetShields() const;
    int GetFuel() const;
    int GetLaserDamage() const { return m_LaserDamage; };
    bool m_HasShieldMK2 = false;
    bool m_HasShieldRegen = false;
    bool m_HasLaserMK2 = false;
    bool m_HasLaserOvercharge = false;

    bool HasShieldRegen() const { return m_HasShieldRegen; }
    bool HasShieldMK2() const { return m_HasShieldMK2; }
    bool HasLaserMK2() const { return m_HasLaserMK2; }
    bool HasLaserOvercharge() const { return m_HasLaserOvercharge; }

    void SetHull(int h) { m_Hull = h; }
    void SetShields(int s) { m_Shields = s; }
    void SetFuel(int f) { m_Fuel = f; }
    void SetLaserDamage(int dmg) { m_LaserDamage = dmg; }

    // Basic operations
    void TakeDamage(int amount);
    void Repair(int amount);
    void ConsumeFuel(int amount);
    void AddFuel(int amount) { m_Fuel += amount; if (m_Fuel < 0) m_Fuel = 0; };
    void IncreaseDamage(int amount) { m_LaserDamage += amount; }

    bool IsDestroyed() const;

    // Methods
    void UnlockShieldMK2() { m_HasShieldMK2 = true; m_Shields += 20; }
    void UnlockShieldRegen() { m_HasShieldRegen = true; }
    void UnlockLaserMK2() { m_HasLaserMK2 = true; m_LaserDamage += 5; }
    void UnlockLaserOvercharge() { m_HasLaserOvercharge = true; m_LaserDamage += 10; }

    void Accept(Visitor* v) override
    {
        v->VisitShip(this);
    }
};

#endif
