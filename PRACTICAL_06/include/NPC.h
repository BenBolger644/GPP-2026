#ifndef NPC_H
#define NPC_H

#include <./include/GameObject.h> // Include the GameObject header

// NPC is a GameObject
class NPC : public GameObject
{
public:
    // creates an NPC and passes the name and health to gameObjects constructor
    // health defaults to 100
    NPC(const std::string &objName, int startHealth = 100)
    : GameObject(objName, startHealth) {} // GameObject sets up the name and health

    void taunt();                             // Method for NPC to taunt the player, player doesnt have this
    void walk() override;                     // Specific implementation of walk()
    void attack(GameObject *target) override; // Implementation of pure virtual attack method
    void defend() override;                   // Optionally override defend method
    void takeTurn(GameObject *target) override; // NPC's turn, it picks a random ready item
};

#endif // NPC_H
