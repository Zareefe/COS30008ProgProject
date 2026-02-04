#ifndef EVENT_H
#define EVENT_H

#include <string>
class Ship; // forward declaration

// Abstract base class for all events.
// This is where polymorphism starts.
class Event
{
public:
    virtual ~Event() {}

    // Every event must implement this.
    virtual void Trigger(Ship& playerShip) = 0;

    // Optional: name for debugging/printing.
    virtual std::string GetName() const = 0;
};

#endif
