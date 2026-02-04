#pragma once
#ifndef INVENTORY_ITERATOR_H
#define INVENTORY_ITERATOR_H

template <typename T>
class InventoryIterator
{
private:
    T* m_Ptr;

public:
    InventoryIterator(T* ptr) : m_Ptr(ptr) {}

    T& operator*() const { return *m_Ptr; }
    T* operator->() const { return m_Ptr; }

    // Move to next item
    InventoryIterator& operator++()
    {
        m_Ptr++;
        return *this;
    }

    bool operator!=(const InventoryIterator& other) const
    {
        return m_Ptr != other.m_Ptr;
    }
};

#endif
