#pragma once
#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <iostream>
using namespace std;

/**
 * A template class implementing a singly linked list data structure.
 * Each node contains data of type T and a pointer to the next node.
 *
 * @tparam T The type of data stored in each node
 */
template <typename T>
class SinglyLinkedList {
private:
    /**
     * Node structure representing each element in the linked list.
     * Contains the data and a pointer to the next node.
     */
    struct Node {
        T data;           // The data stored in this node
        Node* next;       // Pointer to the next node in the list

        /**
         * Constructor to create a new node with given value.
         *
         * @param value The data to store in the node
         */
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;  // Pointer to the first node in the list

public:
    /**
     * Default constructor - initializes an empty linked list.
     */
    SinglyLinkedList() : head(nullptr) {}

    /**
     * Destructor - frees all dynamically allocated nodes to prevent memory leaks.
     * Traverses the entire list and deletes each node.
     */
    ~SinglyLinkedList() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;  // Save the next pointer before deleting
            delete curr;               // Free the current node
            curr = next;               // Move to the next node
        }
    }

    /**
     * Adds a new element to the end of the linked list.
     *
     * @param value The value to add to the list
     */
    void Add(const T& value) {
        Node* newNode = new Node(value);  // Create a new node

        // If list is empty, make the new node the head
        if (head == nullptr) {
            head = newNode;
            return;
        }

        // Otherwise, traverse to the end of the list
        Node* curr = head;
        while (curr->next != nullptr)
            curr = curr->next;

        // Add the new node at the end
        curr->next = newNode;
    }

    /**
     * Prints all elements in the linked list.
     * Assumes that type T has a GetName() method that returns a printable value.
     * Displays the list in a "Travel History" format.
     */
    void Print() const {
        Node* curr = head;
        cout << "\nTravel History:\n";

        // Traverse the list and print each element
        while (curr != nullptr) {
            cout << " -> " << curr->data.GetName();
            curr = curr->next;
        }
        cout << endl;
    }

    void Clear()
    {
        Node* current = head;
        while (current)
        {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
    }
};

#endif