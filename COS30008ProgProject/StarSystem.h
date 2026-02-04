#ifndef STAR_SYSTEM_H
#define STAR_SYSTEM_H

#include <string>
#include "Visitable.h"
using namespace std;

class StarSystem : public Visitable
{
private:
    string m_Name;
    int m_DangerLevel;

public:
    StarSystem(const string& name = "Unknown System", int danger = 1)
        : m_Name(name), m_DangerLevel(danger) {
    }

    string GetName() const { return m_Name; }
    int GetDanger() const { return m_DangerLevel; }

    void Accept(Visitor* v) override { v->VisitSystem(this); }
};

#endif
