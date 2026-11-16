#include "include/Equipment.h"

// builds an equipment item "Equipment::" means this function belongs to the Equipment class
Equipment::Equipment(const std::string &itemName, int itemPower, int itemCooldown)
    : name(itemName), // Store the name
    power(itemPower < 1 ? 1 : itemPower), // if power is below 1 use 1, otherwise use the given power (safety)
    cooldown(itemCooldown < 1 ? 1 : itemCooldown), // if cooldown is below 1 use 1 (safety again)
    turnsRemaining(0) // new items start as ready to use
{

}

// Purpose of these getters is allowing other code to read a value without being able to change it
std::string Equipment::getName() const // Getter for name
{ 
    return name;
}

int Equipment::getPower() const //getter for power
{ 
    return power;
}

int Equipment::getCooldown() const //getter for total cooldown
{ 
    return cooldown;
}

int Equipment::getTurnsRemaining() const //getter for the turnsRemaining on an item
{ 
    return turnsRemaining;
}

bool Equipment::isReady() const //getter for if the item is ready to be used
{
    return turnsRemaining == 0;
}

void Equipment::startCooldown() // Starts the cooldown of the item at the cooldown max
{
    turnsRemaining = cooldown;
}

void Equipment::tick() // ticks the cooldown down 1 each turn taken by either player or enemy
{
    if (turnsRemaining > 0)
    {
        --turnsRemaining;
    }
}