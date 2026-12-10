#ifndef FSM_H
#define FSM_H

#include <stdbool.h>

#include "events.h"

// Forward declaration tells the compiler that struct called Player exists
// fsm.h deals with pointers to Player so it doesnt need to know whats in inside
// this means fsm.h and player.h don't have to #include eachother
typedef struct Player Player;

// function pointer type that is for anything that handles an event
// Every state has a handle event like PlayerAttackingHandleEvent that points to a function like this
typedef void (*EventFunction)(Player *, Event);

// A function pointer type for anything that runs as part of a state like Entry and Update
// Everyone of them has deltaTime so they can all be called the same way. Exit and Entry don't need it as they are instant
typedef void (*StateFunction)(Player *, float deltaTime);

// Every state that a player or Alien can be in
typedef enum
{
    STATE_IDLE, // waiting state or breathing
    STATE_ATTACKING, // attacking state
    STATE_SHIELDING, // shielding state
    STATE_MAGIC, // magic state
    STATE_DEAD, // the character is dead
    STATE_COUNT // Total number of states (Same as I did in EVENT_COUNT)
} State;

// Everything for "What it means to be in this state"
// Theres one of these per state and its stoted in the players StateConfigs Array
typedef struct StateConfig
{
    const char *name; // used for debugging and warning message
    EventFunction HandleEvent; // What to do when an event comes while in this state
    StateFunction Entry; // Runs once when the state is entered
    StateFunction Update; // Runs every frame while in the state
    StateFunction Exit;  // Runs once when the state is left
    State *nextStates; // which states can be transitioned to from the current state the character is in
    int nextStatesCount; // how many nextStates there are
} StateConfig;

// Finds the current states HandleEvent function and calls it
void HandleEvent(Player *player, Event event);

// Checks the newState with the the states that can be transitioned to
// returns true of the state is allowed
bool CanEnterState(Player *player, State newState);

// Moves the player into a new state, this will fail if CanEnterState returns false
// if it can, this calls the current state exit, updates player state, resets the state timer and then calls the new states entry
bool ChangeState(Player *player, State newState);

// Called every frame and updates the stateTimer, and calls the update for the current state
void UpdateState(Player *player, float deltaTime);

// This is a helper that is used once per state during the setup in InitPlayerFSM
// It fill in that states nextStates array and count
void StateTransitions(StateConfig *stateConfig, State *transitions, int count);

#endif // FSM_H