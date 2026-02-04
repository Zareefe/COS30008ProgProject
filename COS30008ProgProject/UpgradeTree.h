#pragma once
#ifndef UPGRADE_TREE_H
#define UPGRADE_TREE_H

#include "UpgradeNode.h"
#include <iostream>

/**
 * A binary tree class for managing ship upgrades.
 * Represents a hierarchical upgrade system where each upgrade can lead to two different paths.
 * Maintains both a root pointer and a current pointer for navigation.
 */
class UpgradeTree
{
private:
    UpgradeNode* root;      // Pointer to the root upgrade (top of the tree)
    UpgradeNode* current;   // Pointer to track current position in the tree

public:
    /**
     * Default constructor - initializes an empty upgrade tree.
     */
    UpgradeTree() : root(nullptr), current(nullptr) {}

    /**
     * Manually constructs a predefined upgrade tree with ship enhancements.
     * Creates a tree with shields on the left branch and lasers on the right branch.
     * Each branch has two sub-upgrades for further specialization.
     */
    void BuildBasicTree()
    {
        current = root;

        // Root upgrade
        root = new UpgradeNode("Basic Shields", "Increase shield capacity.");

        // Left branch - Shield upgrades
        root->left = new UpgradeNode("Reinforced Shields", "Stronger shields.");
        root->left->left = new UpgradeNode("Shield MK2", "Even stronger shields.");
        root->left->right = new UpgradeNode("Shield Regenerator", "Auto-repair shields.");

        // Right branch - Laser upgrades
        root->right = new UpgradeNode("Laser Upgrade 1", "Increase laser damage.");
        root->right->left = new UpgradeNode("Laser MK2", "Stronger laser beams.");
        root->right->right = new UpgradeNode("Laser Overcharge", "High damage burst.");
    }

    /**
     * Gets the root node of the upgrade tree.
     *
     * @return Pointer to the root upgrade node
     */
    UpgradeNode* GetRoot() const { return root; }

    /**
     * Gets the current node being tracked in the tree.
     *
     * @return Pointer to the current upgrade node
     */
    UpgradeNode* GetCurrent() { return current; }

    /**
     * Recursively prints the upgrade tree in pre-order traversal.
     * Pre-order visits: current node, left subtree, right subtree.
     *
     * @param node The starting node for traversal (typically the root)
     */
    void PrintTreePreOrder(UpgradeNode* node) const
    {
        if (!node)
            return;

        // Print current node
        cout << "- " << node->GetName() << ": " << node->GetDescription() << endl;

        // Recursively print left and right subtrees
        PrintTreePreOrder(node->left);
        PrintTreePreOrder(node->right);
    }

    /**
     * Prints the entire upgrade tree starting from the root.
     * Uses pre-order traversal to display all upgrades hierarchically.
     */
    void PrintFullTree() const
    {
        cout << "\n=== Ship Upgrade Tree (Pre-Order Traversal) ===\n";
        PrintTreePreOrder(root);
    }

    /**
     * Sets the current pointer to a specific node in the tree.
     * Useful for tracking which upgrade the player is viewing or selecting.
     *
     * @param node The node to set as current
     */
    void SetCurrent(UpgradeNode* node) { current = node; }
};

#endif