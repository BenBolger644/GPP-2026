#ifndef NPC_H
#define NPC_H

#include <./include/GameObject.h> // Include the GameObject header

// NPC is a GameObject
class NPC : public GameObject
{
public:
    NPC(const std::string &objName, int startHealth = 100)
    : GameObject(objName, startHealth) {}

    void taunt();                             // Method for NPC to taunt the player
    void walk() override;                     // Specific implementation of walk()
    void attack(GameObject *target) override; // Implementation of pure virtual attack method
    void defend() override;                   // Optionally override defend method
    void takeTurn(GameObject *target) override;
};

#endif // NPC_H
