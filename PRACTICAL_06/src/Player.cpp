#include <./include/Player.h>        // Include the Player header
#include <iostream>       // For std::cout
#include <string>         // For std::string

// Method for Player to charge at an enemy, doesnt do anything mechanically and is simply a flavour message
void Player::charge() {
    std::cout << name << " charges at the enemy!" << std::endl;
}

// Specific implementation of walk()
void Player::walk()
{
    setPosition(getX() + 6, getY()); // move 6 units to the right, keeping the same y
    std::cout << " Walks Forward. Position: " << getX() << std::endl;
    // anounce the players move and shows the updated X position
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

    std::cout << "3. Walk Forward" << std::endl; // shows another menu line for walking
    if (!isTouching(target)) // if the enemy and player are too far away to attack
    {
        std::cout << "(Out of Range: Attacking needs the fighters to be touching)" << std::endl;
        // announce that the enemy is out of range of attacking
    }

    // Keeps asking the player what to do until it gets a valid answer either 1 or 2
    while(true)
    {
        std::string line;
        std::cout << "> ";
        if (!std::getline(std::cin, line)) // getline reads a whole line of text and will return false if the input is closed
        {
            return;
        }

        if (line == "1" && weapon.isReady() && isTouching(target)) // if 1, attack the target if they are within touching the enemy
        {
            attack(target);
            return;
        }
        if (line == "2" && shield.isReady()) // if 2, defend against the target
        {
            defend();
            return;
        }
        if (line == "3" && !isTouching(target)) // While apart so you cant walk through the boss
        {
            walk(); // walk forward
            return;
        }

        std::cout << "Pick 1, 2 or 3(items must be ready and cannot walk while in range)" << std::endl; // message if the player fails to enter a valid input
    }
}
