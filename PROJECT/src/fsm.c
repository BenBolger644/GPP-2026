#include <stdlib.h>
#include <string.h>
#include <raylib.h>

#include "fsm.h"
#include "player.h"

// tells the character what happened and asks the the current state what it should do about the event
void HandleEvent(Player *player, Event event)
{
    // player->stateConfigs is an array with one StateConfig entry per state
    // this gets the index of the players current states
    StateConfig *config = &player->stateConfigs[player->state];

    if (config->HandleEvent)
    {
        config->HandleEvent(player, event);
    }

}

// Called every frame and updates teh stateTimer and then runs whichever action for this state
// like the breathing or movement.
void UpdateState(Player *player, float deltaTime)
{
    player->stateTimer += deltaTime;

    StateConfig *config = &player->stateConfigs[player->state];

    if (config->Update)
    {
        config->Update(player, deltaTime);
    }
}

// Checks if the new state is an allowed state to transition to by searching through the list
bool CanEnterState(Player *player, State newState)
{
    StateConfig *currentConfig = &player->stateConfigs[player->state];

    for (int i = 0; i < currentConfig->nextStatesCount; i++)
    {
        if (currentConfig->nextStates[i] == newState)
            return true; // new state can be advanced to
    }
    return false; // new state cannot be advanced to
}

// attempts state changes 
bool ChangeState(Player *player, State newState)
{
    if (!CanEnterState(player, newState))
    {
        // returns an error message if an invalid transition was tried to execute
        TraceLog(LOG_WARNING, "Invalid state transition from %s to %s",
                player->stateConfigs[player->state].name,
                player->stateConfigs[newState].name);
        return false;
    }

    StateConfig *currentConfig = &player->stateConfigs[player->state];
    StateConfig *newConfig = &player->stateConfigs[newState];

    // runs the states cleanup if its exiting
    if (currentConfig->Exit)
        currentConfig->Exit(player, 0.0f);

    player->previousState = player->state; // sets the players previous state before changing
    player->state = newState; // changes the players state to the new state
    player->stateTimer = 0.0f; // resets the state timer

    // runs its setup if its entering a new state
    if (newConfig->Entry)
        newConfig->Entry(player, 0.0f);

    return true;
}

// Called for every state during InitPlayerFSM and fills in the list of possible nextStates.
void StateTransitions(StateConfig *stateConfig, State *transitions, int count)
{
    stateConfig->nextStates = (State *)malloc(sizeof(State) * count);
    if (!stateConfig->nextStates)
    {
        // exits because if this fails, then nothing can really happen in the game as no states will function correctly
        TraceLog(LOG_ERROR, "Failed to allocated state transitions");
        exit(1);
    }

    memcpy(stateConfig->nextStates, transitions, sizeof(State) * count);
    stateConfig->nextStatesCount = count;

}