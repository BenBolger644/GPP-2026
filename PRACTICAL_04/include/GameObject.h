#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <iostream>
#include <string>

#include "include/Equipment.h"

// Abstract GameObject Class
class GameObject
{
protected:
    std::string name; // Protected so derived classes can access it
    int health;       // Protected so derived classes can access it
    int block;

    Equipment weapon;
    Equipment shield;
 
    void useWeapon(GameObject *target); // deals the weapons power and then starts the cooldown
    void useShield(); // raise block and start the cooldown

public:
    // Constructor to initialize health (default is set to 100)
    GameObject(const std::string &objName = "PlayerUnknown", int startHealth = 100)
    : name(objName), health(startHealth), block(0),
    weapon("Fists", 5, 1), shield("Bare Hands", 1, 1) {}

    virtual ~GameObject() = default;
    int getHealth() const;
    std::string getName() const;

    bool isAlive() const;

    void equip(const Equipment &newWeapon, const Equipment &newShield);
    void takeDamage(int damage);

    virtual void attack(GameObject *target) = 0;
    virtual void defend();
    virtual void walk();
    virtual void takeTurn(GameObject *target) = 0;

};

#endif // GAME_OBJECT_H
