#pragma once
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <string>
using namespace std;

/**
 * Hash table implementation using separate chaining for collision resolution.
 * Maps keys of type K to values of type V.
 */
template <typename K, typename V>
class HashTable
{
private:
    // Node for chaining - each bucket is a linked list
    struct Node
    {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    static const int TABLE_SIZE = 10;  // Size of the hash table array
    Node* table[TABLE_SIZE];           // Array of bucket heads

    /**
     * Simple hash function - sums ASCII values of characters in the key.
     * Works with string-like keys that can be iterated as chars.
     */
    int HashFunction(const K& key) const
    {
        int hash = 0;
        for (char c : key)
            hash += c;
        return hash % TABLE_SIZE;
    }

public:
    // Initialize all buckets to nullptr
    HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = nullptr;
    }

    // Free all nodes in all buckets
    ~HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; ++i)
        {
            Node* current = table[i];
            while (current)
            {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    /**
     * Inserts a key-value pair. Adds to front of bucket (O(1)).
     * Does not check for duplicates - allows multiple entries with same key.
     */
    void Insert(const K& key, const V& value)
    {
        int index = HashFunction(key);
        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    /**
     * Searches for a key and returns its value.
     * Returns true if found, false otherwise.
     */
    bool Find(const K& key, V& outValue) const
    {
        int index = HashFunction(key);
        Node* current = table[index];
        while (current)
        {
            if (current->key == key)
            {
                outValue = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    /**
     * Removes the first occurrence of a key from the table.
     * Returns true if removed, false if not found.
     */
    bool Remove(const K& key)
    {
        int index = HashFunction(key);
        Node* current = table[index];
        Node* prev = nullptr;

        while (current)
        {
            if (current->key == key)
            {
                // Remove from head of bucket
                if (prev == nullptr)
                    table[index] = current->next;
                else
                    prev->next = current->next;
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    // Prints all buckets and their contents
    void Print() const
    {
        cout << "\n=== Weapon Hash Table ===\n";
        for (int i = 0; i < TABLE_SIZE; ++i)
        {
            cout << "Bucket " << i << ": ";
            Node* current = table[i];
            if (!current)
            {
                cout << "EMPTY\n";
                continue;
            }
            while (current)
            {
                cout << "[" << current->key << "] ";
                current = current->next;
            }
            cout << endl;
        }
    }
};

#endif