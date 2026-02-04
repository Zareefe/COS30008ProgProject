#pragma once
#ifndef VISITABLE_H
#define VISITABLE_H

#include "Visitor.h"

class Visitable
{
public:
    virtual ~Visitable() {}
    virtual void Accept(Visitor* v) = 0;
};

#endif
