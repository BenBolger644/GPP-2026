#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <stdlib.h>
#include <string.h>

#include "events.h"
#include "fsm.h"

// Base structure for a game object
typedef struct GameObject
{
    const char *name;    // The name of the game object (e.g., "Player", "Enemy")
    State previousState; // The state the game object was previously in
    State currentState;  // The current state of the game object

    StateConfig *stateConfigs; // Pointer to the array of state configurations for this game object

    int health; // The health of the game object
} GameObject;

// Initialize a new game object with the given name and default values
void InitGameObject(GameObject *obj, const char *name);

// Delete a game object and free associated memory/resources
void DeleteGameObject(GameObject *obj);

#endif