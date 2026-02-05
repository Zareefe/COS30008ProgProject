#pragma once
#ifndef STACK_H
#define STACK_H

#include <iostream>
using namespace std;

/**
 * A template class implementing a stack (LIFO - Last In First Out) data structure.
 * Uses a singly linked list internally for dynamic sizing.
 * Elements are added and removed from the top only.
 *
 * @tparam T The type of data stored in the stack
 */
template <typename T>
class Stack
{
private:
    /**
     * Node structure representing each element in the stack.
     * Contains data and a pointer to the next node below it.
     */
    struct Node
    {
        T data;       // The data stored in this node
        Node* next;   // Pointer to the next node (the one below this in the stack)

        /**
         * Constructor to create a new node with given value.
         *
         * @param val The data to store in the node
         */
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* topNode;  // Pointer to the top element of the stack

public:
    /**
     * Default constructor - initializes an empty stack.
     */
    Stack() : topNode(nullptr) {}

    /**
     * Destructor - frees all dynamically allocated nodes to prevent memory leaks.
     * Pops all elements from the stack starting from the top.
     */
    ~Stack()
    {
        while (topNode != nullptr)
        {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    /**
     * Checks if the stack is empty.
     *
     * @return true if the stack has no elements, false otherwise
     */
    bool IsEmpty() const { return topNode == nullptr; }

    /**
     * Adds a new element to the top of the stack.
     * This is an O(1) operation.
     *
     * @param value The value to push onto the stack
     */
    void Push(const T& value)
    {
        Node* newNode = new Node(value);
        // Link the new node to the current top and make it the new top
        newNode->next = topNode;
        topNode = newNode;
    }

    /**
     * Removes and retrieves the element from the top of the stack.
     * This is an O(1) operation.
     *
     * @param out Reference to store the popped value
     * @return true if an element was successfully popped, false if stack was empty
     */
    bool Pop(T& out)
    {
        if (IsEmpty())
            return false;

        // Store the top node and its data
        Node* temp = topNode;
        out = temp->data;

        // Move top pointer to the next element (one level down)
        topNode = topNode->next;

        delete temp;
        return true;
    }

    /**
     * Returns a reference to the top element without removing it.
     * WARNING: Does not check if stack is empty - calling on empty stack is undefined behavior.
     * Caller should check IsEmpty() before calling this method.
     *
     * @return Reference to the data at the top of the stack
     */
    T& Top()
    {
        return topNode->data;
    }

    /**
     * Prints all elements in the stack from top to bottom.
     * Does not modify the stack - elements remain in place.
     * Uses operator<< to print each element, so type T must support this operator.
     */
    void Print() const
    {
        cout << "\nStack (top to bottom):\n";
        Node* ptr = topNode;

        // Traverse from top to bottom and print each element
        while (ptr != nullptr)
        {
            cout << " -> " << ptr->data;
            ptr = ptr->next;
        }
        cout << endl;
    }

    void Clear()
    {
        while (!IsEmpty())
        {
            T temp;
            Pop(temp);
        }
    }
};

#endif