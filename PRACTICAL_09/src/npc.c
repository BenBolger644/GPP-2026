#include "../include/npc.h"

// Initialize a new NPC object with a given name
NPC *InitNPC(const char *name)
{
    // Allocate memory for the NPC structure
    NPC *npc = (NPC *)malloc(sizeof(NPC));

    // Check if memory allocation failed
    if (!npc)
    {
        // Print an error message to stderr and terminate the program if allocation fails
        fprintf(stderr, "Failed to allocate NPC\n");
        exit(1);
    }

    // Initialize the base GameObject structure within the NPC with the provided name
    InitGameObject(&npc->base, name);

    // Set the default aggression level for the NPC
    npc->aggression = 50;

    // Initialize the NPC's finite state machine (FSM) with state configurations
    InitNPCFSM(&npc->base);

    // Return a pointer to the initialized NPC object
    return npc;
}

// Initialize the Finite State Machine (FSM) for the NPC GameObject
void InitNPCFSM(GameObject *obj)
{
    // Allocate memory for the state configurations array with a size for all possible states
    obj->stateConfigs = (StateConfig *)malloc(sizeof(StateConfig) * STATE_COUNT);

    // Check if memory allocation for state configurations failed
    if (!obj->stateConfigs)
    {
        // Print an error message and exit if allocation fails
        fprintf(stderr, "Failed to allocate state configs\n");
        exit(1);
    }

    // ---- STATE_IDLE state configuration ----
    // Define valid transitions from STATE_IDLE
    State idleValidTransitions[] = {STATE_ATTACKING, STATE_SHIELD, STATE_DEAD};

    // Set up the state configuration for STATE_IDLE
    obj->stateConfigs[STATE_IDLE].name = "NPC_Idle";
    obj->stateConfigs[STATE_IDLE].HandleEvent = NPCIdleHandleEvent;
    obj->stateConfigs[STATE_IDLE].Entry = NPCEnterIdle;
    obj->stateConfigs[STATE_IDLE].Update = NPCUpdateIdle;
    obj->stateConfigs[STATE_IDLE].Exit = NPCExitIdle;

    // Configure valid transitions for STATE_IDLE
    StateTransitions(&obj->stateConfigs[STATE_IDLE], idleValidTransitions, sizeof(idleValidTransitions) / sizeof(State));

    // ---- STATE_ATTACKING state configuration ----
    // Define valid transitions from STATE_ATTACKING
    State attackValidTransitions[] = {STATE_IDLE, STATE_SHIELD, STATE_DEAD};

    // Set up the state configuration for STATE_ATTACKING
    obj->stateConfigs[STATE_ATTACKING].name = "NPC_Attacking";
    obj->stateConfigs[STATE_ATTACKING].HandleEvent = NPCAttackingHandleEvent;
    obj->stateConfigs[STATE_ATTACKING].Entry = NPCEnterAttacking;
    obj->stateConfigs[STATE_ATTACKING].Update = NPCUpdateAttacking;
    obj->stateConfigs[STATE_ATTACKING].Exit = NPCExitAttacking;

    // Configure valid transitions for STATE_ATTACKING
    StateTransitions(&obj->stateConfigs[STATE_ATTACKING], attackValidTransitions, sizeof(attackValidTransitions) / sizeof(State));

    // ---- STATE_SHIELD state configuration ----
    // Define valid transitions from STATE_SHIELD
    State sheildingValidTransitions[] = {STATE_IDLE, STATE_ATTACKING, STATE_DEAD};

    // Set up the state configuration for STATE_SHIELD
    obj->stateConfigs[STATE_SHIELD].name = "NPC_Shielding";
    obj->stateConfigs[STATE_SHIELD].HandleEvent = NPCShieldingHandleEvent;
    obj->stateConfigs[STATE_SHIELD].Entry = NPCEnterShielding;
    obj->stateConfigs[STATE_SHIELD].Update = NPCUpdateShielding;
    obj->stateConfigs[STATE_SHIELD].Exit = NPCExitShielding;

    // Configure valid transitions for STATE_SHIELD
    StateTransitions(&obj->stateConfigs[STATE_SHIELD], sheildingValidTransitions, sizeof(sheildingValidTransitions) / sizeof(State));

    // ---- STATE_DEAD state configuration ----
    // Define valid transitions from STATE_DEAD
    State deadValidTransitions[] = {STATE_IDLE}; // Should go to STATE_RESPAWN to keep kit small goes to IDLE

    // Set up the state configuration for STATE_DEAD
    obj->stateConfigs[STATE_DEAD].name = "NPC_Dead";
    obj->stateConfigs[STATE_DEAD].HandleEvent = NPCDeadHandleEvent;
    obj->stateConfigs[STATE_DEAD].Entry = NPCEnterDead;
    obj->stateConfigs[STATE_DEAD].Update = NPCUpdateDead;
    obj->stateConfigs[STATE_DEAD].Exit = NPCExitDead;

    // Configure valid transitions for STATE_DEAD
    StateTransitions(&obj->stateConfigs[STATE_DEAD], deadValidTransitions, sizeof(deadValidTransitions) / sizeof(State));

    // For unimplemented states, set them to empty defaults
#define EMPTY_STATE_CONFIG \
    (StateConfig){NULL, NULL, NULL, NULL, NULL, NULL, 0}
    obj->stateConfigs[STATE_WALKING] = EMPTY_STATE_CONFIG;
    obj->stateConfigs[STATE_RESPAWN] = EMPTY_STATE_CONFIG;
    obj->stateConfigs[STATE_CROUCH] = EMPTY_STATE_CONFIG;
    obj->stateConfigs[STATE_JUMP] = EMPTY_STATE_CONFIG;
    obj->stateConfigs[STATE_RUN] = EMPTY_STATE_CONFIG;

}

// Handles events for the NPC when in the Idle state
void NPCIdleHandleEvent(GameObject *obj, Event event)
{
    NPC *npc = (NPC *)obj;
    printf("\n%s Idle HandleEvent\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);

    switch (event)
    {
    case EVENT_ATTACK:
        // Transition to Attacking state if an attack event is received
        ChangeState(obj, STATE_ATTACKING);
        break;
    case EVENT_DEFEND:
        // Transition to Shielding state if a defend event is received
        ChangeState(obj, STATE_SHIELD);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
    // Ignore Events for other cases
    case EVENT_NONE:
    case EVENT_MOVE:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the NPC when in the Attacking state
void NPCAttackingHandleEvent(GameObject *obj, Event event)
{
    NPC *npc = (NPC *)obj;
    printf("\n%s Attacking HandleEvent\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);

    switch (event)
    {
    case EVENT_NONE:
        // Transition back to Idle if no specific event is triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DEFEND:
        // Transition to Shielding state if a defend event is received
        ChangeState(obj, STATE_SHIELD);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
    // Ignore Events for other cases
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the NPC when in the Shielding state
void NPCShieldingHandleEvent(GameObject *obj, Event event)
{
    NPC *npc = (NPC *)obj;
    printf("\n%s Shield HandleEvent\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);

    switch (event)
    {
    case EVENT_NONE:
        // Transition back to Idle if no specific event is triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_ATTACK:
        // Transition to Attacking state if an attack event is received
        ChangeState(obj, STATE_ATTACKING);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
    // Ignore Events for other cases
    case EVENT_RESPAWN:
    case EVENT_MOVE:
    case EVENT_DEFEND:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the NPC when in the Dead state
void NPCDeadHandleEvent(GameObject *obj, Event event)
{
    NPC *npc = (NPC *)obj;
    printf("\n%s Dead HandleEvent\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);

    switch (event)
    {
    case EVENT_NONE:
        // Transition back to Idle if no specific event is triggered (e.g., after dying, NPC should stay dead until respawned)
        // You may want to handle respawning logic in the future here.
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_RESPAWN:
        // Transition to Idle or another state (e.g., Spawn) upon respawn event
        ChangeState(obj, STATE_IDLE); // or STATE_SPAWNING if you have that state
        break;
    // Ignore Events for other cases (e.g., move, defend) as dead NPCs cannot perform these actions.
    case EVENT_DIE:
    case EVENT_ATTACK:
    case EVENT_MOVE:
    case EVENT_DEFEND:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Enter function for Idle state, executed once upon entering Idle
void NPCEnterIdle(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> ENTER -> Idle\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Initialization code for entering Idle state, such as resetting timers or animation.
}

// Update function for Idle state, called repeatedly during game ticks while in Idle
void NPCUpdateIdle(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> UPDATE -> Idle\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // During game loop and game ticks, execute Idle state behavior here, such as patrolling or observing.
}

// Exit function for Idle state, executed once upon leaving Idle
void NPCExitIdle(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s <- EXIT <- Idle\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Cleanup code for leaving Idle state, if any.
}

// Enter function for Attacking state, executed once upon entering Attacking
void NPCEnterAttacking(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> ENTER -> Attacking\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Initialization code for entering Attacking state, such as setting up attack animations.
}

// Update function for Attacking state, called repeatedly during game ticks while in Attacking
void NPCUpdateAttacking(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> UPDATE -> Attacking\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // During game loop and game ticks, execute Attacking state behavior here, such as dealing damage.
}

// Exit function for Attacking state, executed once upon leaving Attacking
void NPCExitAttacking(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s <- EXIT <- Attacking\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Cleanup code for leaving Attacking state, such as resetting attack cooldown.
}

// Enter function for Shielding state, executed once upon entering Shielding
void NPCEnterShielding(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> ENTER -> Shielding\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Initialization code for entering Shielding state, such as enabling shield effects.
}

// Update function for Shielding state, called repeatedly during game ticks while in Shielding
void NPCUpdateShielding(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> UPDATE -> Shielding\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // During game loop and game ticks, execute Shielding state behavior here, such as reducing incoming damage.
}

// Exit function for Shielding state, executed once upon leaving Shielding
void NPCExitShielding(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> EXIT -> Shielding\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Cleanup code for leaving Shielding state, if any.
}

// Enter function for Dead state, executed once upon entering Dead
void NPCEnterDead(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> ENTER -> Dead\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Initialization code for entering Dead state, such as playing death animation or disabling further actions.
}

// Update function for Dead state, called repeatedly during game ticks while in Dead
void NPCUpdateDead(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> UPDATE -> Dead\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // During game loop and game ticks, execute Dead state behavior here, such as preventing any actions.
    // This could be a place to check if the NPC should be removed or respawned.
}

// Exit function for Dead state, executed once upon leaving Dead
void NPCExitDead(GameObject *obj)
{
    NPC *npc = (NPC *)obj;
    printf("%s -> EXIT -> Dead\n", obj->name);
    printf("Aggression: %d\n\n", npc->aggression);
    // Cleanup code for leaving Dead state, such as removing NPC from the active world, playing respawn animations, etc.
}
