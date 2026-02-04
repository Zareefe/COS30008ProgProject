#pragma once
#ifndef UPGRADE_NODE_H
#define UPGRADE_NODE_H

#include <string>
using namespace std;

/**
 * A node class representing an upgrade in a binary tree structure.
 * Each node contains upgrade information and pointers to left and right child nodes.
 * Designed for use in skill trees, tech trees, or upgrade path systems.
 */
class UpgradeNode
{
private:
    string m_UpgradeName;   // Name of the upgrade
    string m_Description;   // Description of what the upgrade does

public:
    UpgradeNode* left;      // Pointer to left child upgrade
    UpgradeNode* right;     // Pointer to right child upgrade

    /**
     * Constructor to create an upgrade node.
     *
     * @param name The name of the upgrade (default: "None")
     * @param desc The description of the upgrade (default: "No description")
     */
    UpgradeNode(const string& name = "None",
        const string& desc = "No description")
        : m_UpgradeName(name), m_Description(desc),
        left(nullptr), right(nullptr) {
    }

    /**
     * Gets the name of the upgrade.
     *
     * @return The upgrade name as a string
     */
    string GetName() const { return m_UpgradeName; }

    /**
     * Gets the description of the upgrade.
     *
     * @return The upgrade description as a string
     */
    string GetDescription() const { return m_Description; }
};

#endif