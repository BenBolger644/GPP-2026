#include <./include/Player.h>        // Include the Player header
#include <iostream>       // For std::cout
#include <string>         // For std::string

// Method for Player to charge at an enemy, doesnt do anything mechanically and is simply a flavour message
void Player::charge() {
    std::cout << name << " charges at the enemy!" << std::endl;
}

// Specific implementation of walk()
void Player::walk() {
    std::cout << name << " walks forward." << std::endl;
}

// Implementation of pure virtual attack method
void Player::attack(GameObject *target)
{
    useWeapon(target); // uses shared attack code in GameObject.cpp
}

// Optionally override defend method
void Player::defend()
{
    useShield(); // uses shared defend code in GameObject.cpp
}

void Player::takeTurn(GameObject *target)
{
    block = 0; // resets block to 0 after your new turn starts
    weapon.tick(); // tick both cooldowns down by 1
    shield.tick();

    std::cout << "\n" << name << " - Health: " << health << std::endl; // shows the turn and the health

    // shows the weapon name, its power and if it can be used or not, if not it will show the cooldown remaining
    std::cout << "1. Attack: " << weapon.getName() << "(Power " << weapon.getPower() << ") - ";
    if (weapon.isReady())
    {
        std::cout << "ready";
    }
    else
    {
        std::cout << "cooldown " << weapon.getTurnsRemaining();
    }
    std::cout << std::endl;

    // shows the shield name, its power and if it cna be used or not, if not it will show the cooldown remaining
    std::cout << "2. Defend: " << shield.getName() << " (Power " << shield.getPower() << ") - ";
    if (shield.isReady())
    {
        std::cout << "ready";
    }
    else
    {
        std::cout << "cooldown " << shield.getTurnsRemaining();
    }
    std::cout << std::endl;

    // Keeps asking the player what to do until it gets a valid answer either 1 or 2
    while(true)
    {
        std::string line;
        std::cout << "> ";
        if (!std::getline(std::cin, line)) // getline reads a whole line of text and will return false if the input is closed
        {
            return;
        }

        if (line == "1" && weapon.isReady()) // if 1, attack the target
        {
            attack(target);
            return;
        }
        if (line == "2" && shield.isReady()) // if 2, defend against the target
        {
            defend();
            return;
        }

        std::cout << "Pick 1 or 2 (the item must be ready)" << std::endl; // message if the player fails to enter a valid input
    }
}
