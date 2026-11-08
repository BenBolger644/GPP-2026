#ifndef PLAYER_H
#define PLAYER_H

#include <./include/GameObject.h> // Include the GameObject header

// Player is a GameObject
class Player : public GameObject // Player is a gameObject so it get everything gameObject has, public means main.cpp can treat the player as a gameObject
{
public:
    // creates a player, passes the name and health to gameObjects constructor
    Player(const std::string &objname, int startHealth = 100)
    : GameObject(objname, startHealth) {} // GameObject sets up the name and health

    void charge();                            // Method for Player to charge at an enemy
    void walk() override;                     // Specific implementation of walk()
    void attack(GameObject *target) override; // Implementation of pure virtual attack method
    void defend() override;                   // Optionally override defend method
    void takeTurn(GameObject *target) override; // Players turn, done through the menu
};

#endif // PLAYER_H
