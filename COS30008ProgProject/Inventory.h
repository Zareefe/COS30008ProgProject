#pragma once
#ifndef INVENTORY_H
#define INVENTORY_H

#include "InventoryIterator.h"

template <typename T>
class Inventory
{
private:
    T* m_Items;
    int m_Size;
    int m_Capacity;

public:
    Inventory(int capacity = 10)
        : m_Size(0), m_Capacity(capacity)
    {
        m_Items = new T[m_Capacity];
    }

    ~Inventory()
    {
        delete[] m_Items;
    }

    bool AddItem(const T& item)
    {
        if (m_Size >= m_Capacity)
            return false;

        m_Items[m_Size++] = item;
        return true;
    }

    bool RemoveAt(int index)
    {
        if (index < 0 || index >= m_Size)
            return false;

        for (int i = index; i < m_Size - 1; ++i)
            m_Items[i] = m_Items[i + 1];

        m_Size--;
        return true;
    }

    InventoryIterator<T> begin()
    {
        return InventoryIterator<T>(&m_Items[0]);
    }

    InventoryIterator<T> end()
    {
        return InventoryIterator<T>(&m_Items[m_Size]);
    }
};

#endif
