#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <string>

class Equipment
{
private:
    std::string name; // the items display name such as "Ground Stomp Shockwave"
    int power; // damage for weapons. damage blocked for shields
    int cooldown; // turns to wait after use
    int turnsRemaining; // turns remaining before can be used again

public:
    // The constructor that builds an equipment object. The body is written in Equipment.cpp
    // const std::string takes the item name by reference and const so it wont change. itemPower and itemcooldown are coped in
    Equipment(const std::string &itemName, int itemPower, int itemcooldown);

    // virtual destructor so derived items are cleaned up correctly.
    // if an equipment is ever deleted through a base class pointer, the derived class's destructor still runs so nothing is left uncleaned
    // = default tells the compiler to weite the normal destructor for us
    virtual ~Equipment() = default;

    std::string getName() const; // Getter for name, const so the name is never changed
    int getPower() const; // getter for power
    int getCooldown() const; // getter for the total cooldown time
    int getTurnsRemaining() const; // getter for cooldown time remaining

    bool isReady() const; // returns true when turnsRemaining = 0, allowing the item to be used
    void startCooldown(); // Calls right after an item is used. It starts the cooldown
    void tick(); // ticks down turnsRemaining by 1 after each turn
};

#endif