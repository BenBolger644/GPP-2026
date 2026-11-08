#include <./include/NPC.h> // Include the NPC header
#include <iostream>        // For std::cout
#include <string>          // For std::string
#include <cstdlib> // allows for use of rand

// Method for NPC to taunt the player
void NPC::taunt()
{
    std::cout << name << " taunts you: 'Is that all you've got?'" << std::endl;
}

// Specific implementation of walk()
void NPC::walk()
{
    std::cout << name << " walks forward." << std::endl;
}

// Implementation of pure virtual attack method
void NPC::attack(GameObject *target)
{
    useWeapon(target);
}

// Optionally override defend method
void NPC::defend()
{
    useShield();
}

void NPC::takeTurn(GameObject *target)
{
    block = 0;
    weapon.tick();
    shield.tick();

    if (std::rand() % 4 == 0)
    {
        taunt();
    }

    if (weapon.isReady() && (!shield.isReady() || std::rand() % 2 == 0))
    {
        attack(target);
    }
    else if (shield.isReady())
    {
        defend();
    }
    else
    {
        std::cout << name << " waits." << std::endl;
    }
}
