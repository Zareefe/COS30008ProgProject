#pragma once
#ifndef ENEMY_SHIP_H
#define ENEMY_SHIP_H

#include <string>
using namespace std;

/**
 * Base class representing an enemy ship with basic combat attributes.
 * Designed to be inherited by specific enemy ship types.
 * All methods are virtual to allow polymorphic behavior in derived classes.
 */
class EnemyShip
{
protected:
    string m_Name;       // Name or type of the enemy ship
    int m_Hull;          // Current hull/health points
    int m_Firepower;     // Damage dealt per attack

public:
    /**
     * Constructor to create an enemy ship with specified attributes.
     *
     * @param name The name of the enemy ship (default: "Enemy")
     * @param hull The hull strength/health points (default: 50)
     * @param firepower The attack damage (default: 5)
     */
    EnemyShip(const string& name = "Enemy", int hull = 50, int firepower = 5)
        : m_Name(name), m_Hull(hull), m_Firepower(firepower) {
    }

    /**
     * Virtual destructor to ensure proper cleanup of derived classes.
     */
    virtual ~EnemyShip() {}

    /**
     * Gets the name of the enemy ship.
     *
     * @return The ship's name
     */
    virtual string GetName() const { return m_Name; }

    /**
     * Gets the current hull strength.
     *
     * @return Current hull points
     */
    virtual int GetHull() const { return m_Hull; }

    /**
     * Gets the firepower/attack damage of the ship.
     *
     * @return Firepower value
     */
    virtual int GetFirepower() const { return m_Firepower; }

    /**
     * Applies damage to the ship's hull.
     * Hull cannot go below zero.
     *
     * @param amount The amount of damage to apply
     */
    virtual void TakeDamage(int amount)
    {
        m_Hull -= amount;
        if (m_Hull < 0) m_Hull = 0;
    }

    /**
     * Checks if the ship has been destroyed.
     *
     * @return true if hull is 0 or less, false otherwise
     */
    virtual bool IsDestroyed() const { return m_Hull <= 0; }
};

#endif