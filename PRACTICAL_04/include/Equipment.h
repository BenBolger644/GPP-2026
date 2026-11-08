#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <string>

class Equipment
{
private:
    std::string name;
    int power; // damage for weapons. damage blocked for shields
    int cooldown; // turns to wait after use
    int turnsRemaining; // turns remaining before can be used again

public:
    Equipment(const std::string &itemName, int itemPower, int itemcooldown);

    // virtual destructor so derived items are cleaned up correctly.
    virtual ~Equipment() = default;

    std::string getName() const;
    int getPower() const;
    int getCooldown() const;
    int getTurnsRemaining() const;

    bool isReady() const;
    void startCooldown();
    void tick();
};

#endif