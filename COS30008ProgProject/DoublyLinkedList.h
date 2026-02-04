#pragma once
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <string>
#include <cassert>
using namespace std;

/**
 * A template class implementing a doubly linked list data structure with navigation capabilities.
 * Each node contains data of type T and pointers to both the next and previous nodes.
 * Includes a current pointer for traversing the list bidirectionally.
 *
 * @tparam T The type of data stored in each node (must have GetName() method for some operations)
 */
template <typename T>
class DoublyLinkedList
{
private:
    /**
     * Node structure representing each element in the doubly linked list.
     * Contains data and pointers to both the next and previous nodes.
     */
    struct Node
    {
        T data;           // The data stored in this node
        Node* next;       // Pointer to the next node in the list
        Node* prev;       // Pointer to the previous node in the list

        /**
         * Constructor to create a new node with given value.
         *
         * @param val The data to store in the node
         */
        Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
    };

    Node* head;     // Pointer to the first node in the list
    Node* tail;     // Pointer to the last node in the list
    Node* current;  // Pointer for navigation - tracks the current position in the list

public:
    /**
     * Default constructor - initializes an empty doubly linked list.
     */
    DoublyLinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}

    /**
     * Destructor - frees all dynamically allocated nodes to prevent memory leaks.
     * Traverses the entire list and deletes each node.
     */
    ~DoublyLinkedList()
    {
        Node* ptr = head;
        while (ptr != nullptr)
        {
            Node* temp = ptr;
            ptr = ptr->next;
            delete temp;
        }
        head = tail = current = nullptr;
    }

    /**
     * Checks if the list is empty.
     *
     * @return true if the list has no elements, false otherwise
     */
    bool IsEmpty() const { return head == nullptr; }

    /**
     * Resets the current pointer to the beginning of the list.
     * Used to restart navigation from the head.
     */
    void Reset() { current = head; }

    /**
     * Adds a new element to the end of the doubly linked list.
     * Updates both next and prev pointers to maintain bidirectional links.
     *
     * @param value The value to add to the list
     */
    void Add(const T& value)
    {
        Node* newNode = new Node(value);

        // If list is empty, initialize all pointers to the new node
        if (!head)
        {
            head = tail = current = newNode;
            return;
        }

        // Link the new node at the end
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    /**
     * Moves the current pointer forward to the next node.
     *
     * @return true if successfully moved to next node, false if already at end or list is empty
     */
    bool MoveNext()
    {
        if (current && current->next)
        {
            current = current->next;
            return true;
        }
        return false;
    }

    /**
     * Moves the current pointer backward to the previous node.
     *
     * @return true if successfully moved to previous node, false if already at start or list is empty
     */
    bool MovePrev()
    {
        if (current && current->prev)
        {
            current = current->prev;
            return true;
        }
        return false;
    }

    /**
     * Gets a reference to the data at the current position.
     * Uses assertion to check that current is not nullptr (debug builds only).
     *
     * @return Reference to the data at the current node
     * @throws Assertion failure if current is nullptr
     */
    T& GetCurrent()
    {
        assert(current != nullptr && "GetCurrent() called but current == nullptr");
        return current->data;
    }

    /**
     * Gets a const reference to the data at the current position.
     * Const version for use with const DoublyLinkedList objects.
     *
     * @return Const reference to the data at the current node
     * @throws Assertion failure if current is nullptr
     */
    const T& GetCurrent() const
    {
        assert(current != nullptr && "GetCurrent() called but current == nullptr");
        return current->data;
    }

    /**
     * Safe accessor that returns a pointer to the current data.
     * Safer alternative to GetCurrent() as it returns nullptr instead of asserting.
     *
     * @return Pointer to the current data, or nullptr if current is invalid
     */
    T* GetCurrentPtr()
    {
        return current ? &current->data : nullptr;
    }

    /**
     * Moves the current pointer to the node with the specified name.
     * Searches through the list for a matching name and updates current if found.
     * Requires type T to have a GetName() method that returns a string.
     *
     * @param name The name to search for
     * @return true if a matching node was found and current was updated, false otherwise
     */
    bool MoveTo(const std::string& name)
    {
        Node* temp = head;
        while (temp != nullptr)
        {
            // Assuming T has GetName() that returns std::string or convertible type
            if (temp->data.GetName() == name)
            {
                current = temp;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    /**
     * Prints all elements in the doubly linked list.
     * Displays the list in a "Star Map" format with bidirectional arrows.
     * Requires type T to have a GetName() method that returns a printable value.
     */
    void PrintMap() const
    {
        cout << "\nStar Map (Doubly Linked List):\n";
        Node* ptr = head;

        // Traverse the list and print each element with bidirectional arrows
        while (ptr != nullptr)
        {
            cout << "[" << ptr->data.GetName() << "]";
            if (ptr->next) cout << " <-> ";
            ptr = ptr->next;
        }
        cout << endl;
    }
};

#endif