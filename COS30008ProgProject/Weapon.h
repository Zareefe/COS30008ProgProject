#pragma once
#ifndef WEAPON_H
#define WEAPON_H

#include <string>
using namespace std;

class Weapon
{
private:
    string m_Name;
    int m_Damage;
    int m_Cooldown;

public:
    Weapon(const string& name = "Unknown", int dmg = 0, int cd = 0)
        : m_Name(name), m_Damage(dmg), m_Cooldown(cd) {
    }

    string GetName() const { return m_Name; }
    int GetDamage() const { return m_Damage; }
    int GetCooldown() const { return m_Cooldown; }
};

#endif
