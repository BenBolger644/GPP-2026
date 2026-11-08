#include <./include/GameObject.h>

int GameObject::getHealth() const {return health;}

std::string GameObject::getName() const { return name; }

bool GameObject::isAlive() const { return health > 0; }

void GameObject::equip(const Equipment &newWeapon, const Equipment &newShield)
{
    weapon = newWeapon;
    shield = newShield;
}

void GameObject::useWeapon(GameObject * target)
{
    std::cout << name << " uses " << weapon.getName() << std::endl;
    target->takeDamage(weapon.getPower());
    weapon.startCooldown();
}

void GameObject::useShield()
{
    std::cout << name << " raises " << shield.getName() << " (blocks up to " << shield.getPower() << " damage)" << std::endl;
    block = shield.getPower();
    shield.startCooldown();
}

// Default defend implementation
void GameObject::defend()
{
    std::cout << name << " GameObject : Defending..." << std::endl;
}

// Default walk implementation
void GameObject::walk()
{
    std::cout << name << " GameObject : Walking..." << std::endl;
}

// Default takeDamage implementation
void GameObject::takeDamage(int damage)
{
    if (block > 0)
    {
        int absorbed = (block < damage) ? block : damage;
        damage -= absorbed;
        block = 0;
        std::cout << name << "'s shield absorbs " << absorbed << " damage" << std::endl;
    }

    health -= damage;
    if (health < 0)
    {
        health = 0;
    }
    std::cout << name << " takes " << damage << " damage. Health: " << health << std::endl;
}