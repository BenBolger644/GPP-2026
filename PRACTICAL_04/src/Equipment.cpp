#include "include/Equipment.h"

Equipment::Equipment(const std::string &itemName, int itemPower, int itemCooldown)
    : name(itemName),
    power(itemPower < 1 ? 1 : itemPower),
    cooldown(itemCooldown < 1 ? 1 : itemCooldown),
    turnsRemaining(0)
{

}

std::string Equipment::getName() const { return name;}
int Equipment::getPower() const { return power;}
int Equipment::getCooldown() const { return cooldown;}
int Equipment::getTurnsRemaining() const { return turnsRemaining;}

bool Equipment::isReady() const
{
    return turnsRemaining == 0;
}

void Equipment::startCooldown()
{
    turnsRemaining = cooldown;
}

void Equipment::tick()
{
    if (turnsRemaining > 0)
    {
        --turnsRemaining;
    }
}