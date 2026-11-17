#include <./include/GameObject.h>
#include <cstdlib>

const int MISS_CHANCE = 15; // percent chance the attack will miss
const int CRIT_CHANCE = 20; // percent chance the attack will crit (crit means double damage)

int GameObject::getHealth() const //getter for health
{
    return health;
}


std::string GameObject::getName() const //getter for name
{ 
    return name; 
}


bool GameObject::isAlive() const //getter for if alive
{ 
    return health > 0; 
}

// gives the fighter its weapon and shield by copying them into the fighters members
void GameObject::equip(const Equipment &newWeapon, const Equipment &newShield)
{
    weapon = newWeapon;
    shield = newShield;
}

// handles player and enemy attacking. This allows both parties to have chances at misses and crits
void GameObject::useWeapon(GameObject *target)
{
    std::cout << name << " uses " << weapon.getName() << std::endl; // announce the attack

    weapon.startCooldown(); // start the cooldown on the attack

    int roll = std::rand() % 100; // random number from 0 - 99. Decides if it misses or crits later

    if (roll < MISS_CHANCE) // rolls 0-14 are a miss
    {
        std::cout << name << "'s attack misses!" << std::endl; // announce miss
        return;
    }

    int damage = weapon.getPower(); // damage is the weapons power

    if (roll >= 100 - CRIT_CHANCE) // rolls 80 - 99 are a crit hit
    {
        damage *= 2; // damage is doubled
        std::cout << "Critical Hit!" << std::endl; // critical hit announced
    }

    target->takeDamage(damage); // hurt the target with the final damage (shield can still absorb some)
}

void GameObject::useShield()
{
    std::cout << name << " raises " << shield.getName() << " (blocks up to " << shield.getPower() << " damage)" << std::endl;
    block = shield.getPower(); // How much the next hit will be reduced by
    shield.startCooldown(); // start the cooldown of shield
}

// Default defend implementation, Player and NPC replace it with their own
void GameObject::defend()
{
    std::cout << name << " GameObject : Defending..." << std::endl;
}

// Default walk implementation, replaced again with player or NPCS own, but this remains the same for mine 
void GameObject::walk()
{
    std::cout << name << " GameObject : Walking..." << std::endl;
}

// lowers health when the fighter is hit, after the shield has absorbed what it can
void GameObject::takeDamage(int damage)
{
    if (block > 0) // if there is currently shield
    {
        int absorbed = (block < damage) ? block : damage;
        damage -= absorbed; // leftover damage the shield could not block is taken
        block = 0; // block is reset to 0 as the shield was broken
        std::cout << name << "'s shield absorbs " << absorbed << " damage" << std::endl; // announced the damage dealt
    }

    health -= damage; // apply the damage
    if (health < 0)
    {
        health = 0; // to avoid showing negative health
    }
    std::cout << name << " takes " << damage << " damage. Health: " << health << std::endl; // announces damage taken and the players current health
}

void GameObject::setPosition(float x, float y) // moves the fighter
{
    collider.setPosition(x, y); // the fighets in its colliders centre
}

float GameObject::getX() const { return collider.getX(); } // x position coming from the collider
float GameObject::getY() const { return collider.getY(); } // y position coming from the collider

bool GameObject::isTouching(GameObject *other) // checks whether two fighters are overlapping
{
    return collider.circle_to_circle(&collider, &other->collider);
    // run the circle test on this fighters collider and the others's
}