#pragma once
#ifndef LOAD_SYSTEM_H
#define LOAD_SYSTEM_H

#include <string>
#include "Ship.h"
#include "GameProgress.h"

class LoadSystem
{
public:
    // Returns true if load successful
    static bool Load(const std::string& filename,
        Ship& ship,
        GameProgress& prog,
        std::string& outSystemName);
};

#endif
