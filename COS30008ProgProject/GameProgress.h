#pragma once
#ifndef GAME_PROGRESS_H
#define GAME_PROGRESS_H

#include <set>
#include <string>

struct GameProgress
{
    int chapter = 1;                 // Current chapter (1–4)
    int beaconsFound = 0;            // For Chapter 2
    bool inNebulaCorridor = false;   // For Chapter 3
    int nebulaJumpsSurvived = 0;     // For Chapter 3
    bool finalChaseStarted = false;  // For Chapter 4

    // NEW – track visited systems once for guaranteed beacon progress
    std::set<std::string> visitedSystems;
};

#endif
