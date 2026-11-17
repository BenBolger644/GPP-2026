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
    setPosition(getX() - 5, getY()); // move 5 units left, keeping the same Y
    std::cout << name << " walks forward. Position: " << getX() << std::endl;
    // announces the move and shows the updated location
}

// Implementation of pure virtual attack method
void NPC::attack(GameObject *target)
{
    useWeapon(target); // calls the attack code in GameObject.cpp 
}

// Optionally override defend method
void NPC::defend()
{
    useShield(); // the shared defend code in GameObject.cpp
}

void NPC::takeTurn(GameObject *target)
{
    block = 0; // last rounds shield set to 0 when the NPCs turn starts
    weapon.tick(); // cooldowns both reduced by 1
    shield.tick();

    if (std::rand() % 4 == 0)
    {
        taunt(); // Sometimes the npc taunts before attacking
    }

    if (!isTouching(target)) // if the fighters are too far away to attack
    {
        walk(); // move closer
        return; // end turn
    }

    // if weapon is ready and shield is not ready then do a coinflip, if both are ready it flips a coin to attack
    // if neither item is ready, the enemy waits.
    if (weapon.isReady() && (!shield.isReady() || std::rand() % 2 == 0))
    {
        attack(target);
    }
    else if (shield.isReady()) // weapon wasnt chosen so the shield is tried 
    {
        defend();
    }
    else // neither item is ready
    {
        std::cout << name << " waits." << std::endl;
    }
}
