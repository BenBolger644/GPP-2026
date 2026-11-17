#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <iostream>
#include <string>

#include "include/Equipment.h"
#include "include/Collision.h"

// Abstract GameObject Class
class GameObject
{
protected:
    std::string name; // The fighters name
    int health;       // the fighters health, 0 means dead
    int block; // damage the next hit will absorb using the shield

    Equipment weapon; // this fighters weapon
    Equipment shield; // this fighters shield

    Circle collider; // the collision shape, its centre is the fighers position
 
    void useWeapon(GameObject *target); // deals the weapons power and then starts the cooldown
    void useShield(); // raise block and start the cooldown

public:
    // Constructor sets the starting values (default is 100 health and "playerUnknown")
    GameObject(const std::string &objName = "PlayerUnknown", int startHealth = 100)
    : name(objName), health(startHealth), block(0), // sets its members before the body runs (name, health, block)
    weapon("Fists", 5, 1), shield("Bare Hands", 1, 1),
    collider(0, 0, 5) {} // These are placeholder items are replaced by Equip()
    //palce holder circle at 0, 0 with a radius of 5.

    virtual ~GameObject() = default; // makes cleans up correctly when deleted through a GameObject*
    int getHealth() const; // getter for health, const so nothing changes
    std::string getName() const; // getter for name

    bool isAlive() const; // getter for isAlive, true when above 0

    void equip(const Equipment &newWeapon, const Equipment &newShield); // give the correct weapon and shield
    void takeDamage(int damage); // actual health lost, even after shield blocked some

    virtual void attack(GameObject *target) = 0; // each fighter decides how it attacks (= 0) makes the class abstract
    virtual void defend(); // default defend which fighters can replace
    virtual void walk(); // default walk which fighters can replace but dont in my game
    virtual void takeTurn(GameObject *target) = 0; // each fighter decides ts own turn, player from the menu and NPC's is random

    void setPosition(float x, float y); // moves the fighter by moving its collider
    float getX() const; // getter for the x position
    float getY() const; // getter for the y position
    bool isTouching(GameObject *other); // true if the fighters collider overlaps with the enemies
};

#endif // GAME_OBJECT_H
