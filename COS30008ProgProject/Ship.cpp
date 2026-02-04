#include "Ship.h"
#include <iostream>

Ship::Ship()
    : m_Name("Unnamed Ship"), m_Hull(100), m_Shields(50), m_Fuel(10)
{
}

Ship::Ship(const string& name, int hull, int shields, int fuel)
    : m_Name(name), m_Hull(hull), m_Shields(shields), m_Fuel(fuel)
{
}

string Ship::GetName() const
{
    return m_Name;
}

int Ship::GetHull() const
{
    return m_Hull;
}

int Ship::GetShields() const
{
    return m_Shields;
}

int Ship::GetFuel() const
{
    return m_Fuel;
}

void Ship::TakeDamage(int amount)
{
    // Very simple damage model for now
    int remaining = amount;

    if (m_Shields > 0)
    {
        int absorbed = (remaining <= m_Shields) ? remaining : m_Shields;
        m_Shields -= absorbed;
        remaining -= absorbed;
    }

    if (remaining > 0)
    {
        m_Hull -= remaining;
        if (m_Hull < 0) m_Hull = 0;
    }
}

void Ship::Repair(int amount)
{
    m_Hull += amount;
    if (m_Hull > 100) m_Hull = 100; // temporary max hull
}

void Ship::ConsumeFuel(int amount)
{
    m_Fuel -= amount;
    if (m_Fuel < 0) m_Fuel = 0;
}

bool Ship::IsDestroyed() const
{
    return m_Hull <= 0;
}
