#include <./include/Player.h>        // Include the Player header
#include <iostream>       // For std::cout
#include <string>         // For std::string

// Method for Player to charge at an enemy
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
    useWeapon(target);
}

// Optionally override defend method
void Player::defend()
{
    useShield();
}

void Player::takeTurn(GameObject *target)
{
    block = 0;
    weapon.tick();
    shield.tick();

    std::cout << "\n" << name << " - Health: " << health << std::endl;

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

    while(true)
    {
        std::string line;
        std::cout << "> ";
        if (!std::getline(std::cin, line))
        {
            return;
        }

        if (line == "1" && weapon.isReady())
        {
            attack(target);
            return;
        }
        if (line == "2" && shield.isReady())
        {
            defend();
            return;
        }

        std::cout << "Pick 1 or 2 (the item must be ready)" << std::endl;
    }
}
