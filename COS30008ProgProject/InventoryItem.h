#pragma once
#ifndef INVENTORY_ITEM_H
#define INVENTORY_ITEM_H

#include <string>
using namespace std;

class InventoryItem
{
private:
    string m_Name;
    string m_Type;  // Weapon, Material, Fuel, etc.

public:
    InventoryItem(const string& name = "Unknown", const string& type = "Misc")
        : m_Name(name), m_Type(type) {
    }

    string GetName() const { return m_Name; }
    string GetType() const { return m_Type; }
};

#endif
