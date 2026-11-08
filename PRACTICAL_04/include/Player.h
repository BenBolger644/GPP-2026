#ifndef PLAYER_H
#define PLAYER_H

#include <./include/GameObject.h> // Include the GameObject header

// Player is a GameObject
class Player : public GameObject
{
public:
    Player(const std::string &objname, int startHealth = 100)
    : GameObject(objname, startHealth) {}

    void charge();                            // Method for Player to charge at an enemy
    void walk() override;                     // Specific implementation of walk()
    void attack(GameObject *target) override; // Implementation of pure virtual attack method
    void defend() override;                   // Optionally override defend method
    void takeTurn(GameObject *target) override;
};

#endif // PLAYER_H
