#pragma once
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

/**
 * A template class implementing a queue (FIFO - First In First Out) data structure.
 * Uses a singly linked list internally for dynamic sizing.
 * Elements are added at the rear and removed from the front.
 *
 * @tparam T The type of data stored in the queue
 */
template <typename T>
class Queue
{
private:
    /**
     * Node structure representing each element in the queue.
     * Contains data and a pointer to the next node.
     */
    struct Node
    {
        T data;       // The data stored in this node
        Node* next;   // Pointer to the next node in the queue

        /**
         * Constructor to create a new node with given value.
         *
         * @param val The data to store in the node
         */
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* front;  // Pointer to the first element (where dequeue happens)
    Node* rear;   // Pointer to the last element (where enqueue happens)

public:
    /**
     * Default constructor - initializes an empty queue.
     */
    Queue() : front(nullptr), rear(nullptr) {}

    /**
     * Destructor - frees all dynamically allocated nodes to prevent memory leaks.
     * Removes all elements from the queue starting from the front.
     */
    ~Queue()
    {
        while (front != nullptr)
        {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }

    /**
     * Checks if the queue is empty.
     *
     * @return true if the queue has no elements, false otherwise
     */
    bool IsEmpty() const { return front == nullptr; }

    /**
     * Adds a new element to the rear (back) of the queue.
     * This is an O(1) operation due to the rear pointer.
     *
     * @param value The value to add to the queue
     */
    void Enqueue(const T& value)
    {
        Node* newNode = new Node(value);

        // If queue is empty, both front and rear point to the new node
        if (IsEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            // Add new node at the rear and update rear pointer
            rear->next = newNode;
            rear = newNode;
        }
    }

    /**
     * Removes and retrieves the element from the front of the queue.
     * This is an O(1) operation.
     *
     * @param value Reference to store the dequeued value
     * @return true if an element was successfully dequeued, false if queue was empty
     */
    bool Dequeue(T& value)
    {
        if (IsEmpty())
            return false;

        // Store the front node and its data
        Node* temp = front;
        value = temp->data;

        // Move front pointer to the next element
        front = front->next;

        // If queue becomes empty, update rear pointer as well
        if (front == nullptr)
            rear = nullptr;

        delete temp;
        return true;
    }

    /**
     * Returns a reference to the front element without removing it.
     * WARNING: Does not check if queue is empty - calling on empty queue is undefined behavior.
     * Caller should check IsEmpty() before calling this method.
     *
     * @return Reference to the data at the front of the queue
     */
    T& Peek()
    {
        return front->data;
    }

    /**
     * Prints all elements in the queue from front to rear.
     * Does not modify the queue - elements remain in place.
     * Uses operator<< to print each element, so type T must support this operator.
     */
    void Print() const
    {
        cout << "\nQueue Contents:\n";
        Node* ptr = front;

        // Traverse from front to rear and print each element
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
            Dequeue(temp);
        }
    }
};

#endif