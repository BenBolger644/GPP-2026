#include "../include/player.h"

Player *InitPlayer(const char *name)
{
    Player *player = (Player *)malloc(sizeof(Player));
    if (!player)
    {
        fprintf(stderr, "Failed to allocate player\n");
        exit(1);
    }

    InitGameObject(&player->base, name);

    player->stamina = 100.0f;
    player->mana = 100.0f;

    InitPlayerFSM(&player->base);

    return player;
}

void InitPlayerFSM(GameObject *obj)
{
    obj->stateConfigs = (StateConfig *)malloc(sizeof(StateConfig) * STATE_COUNT);
    if (!obj->stateConfigs)
    {
        fprintf(stderr, "Failed to allocate state configs\n");
        exit(1);
    }

    // ---- STATE_IDLE state configuration ----
    // Define valid transitions from STATE_IDLE
    State idleValidTransitions[] = {STATE_WALKING, STATE_SHIELD, STATE_CROUCH, STATE_JUMP, STATE_RUN, STATE_DEAD};

    // Set up the state configuration for STATE_IDLE
    obj->stateConfigs[STATE_IDLE].name = "Player_Idle";
    obj->stateConfigs[STATE_IDLE].HandleEvent = PlayerIdleHandleEvent;
    obj->stateConfigs[STATE_IDLE].Entry = PlayerEnterIdle;
    obj->stateConfigs[STATE_IDLE].Update = PlayerUpdateIdle;
    obj->stateConfigs[STATE_IDLE].Exit = PlayerExitIdle;

    // Configure valid transitions for STATE_IDLE
    StateTransitions(&obj->stateConfigs[STATE_IDLE], idleValidTransitions, sizeof(idleValidTransitions) / sizeof(State));

    // ---- STATE_WALKING state configuration ----
    // Define valid transitions from STATE_WALKING
    State walkingValidTransitions[] = {STATE_IDLE, STATE_ATTACKING, STATE_DEAD};

    // Set up the state configuration for STATE_WALKING
    obj->stateConfigs[STATE_WALKING].name = "Player_Walking";
    obj->stateConfigs[STATE_WALKING].HandleEvent = PlayerWalkingHandleEvent;
    obj->stateConfigs[STATE_WALKING].Entry = PlayerEnterWalking;
    obj->stateConfigs[STATE_WALKING].Update = PlayerUpdateWalking;
    obj->stateConfigs[STATE_WALKING].Exit = PlayerExitWalking;

    // Configure valid transitions for STATE_WALKING
    StateTransitions(&obj->stateConfigs[STATE_WALKING], walkingValidTransitions, sizeof(walkingValidTransitions) / sizeof(State));

    // ---- STATE_ATTACKING state configuration ----
    // Define valid transitions from STATE_ATTACKING
    State attackValidTransitions[] = {STATE_IDLE, STATE_DEAD};

    // Set up the state configuration for STATE_ATTACKING
    obj->stateConfigs[STATE_ATTACKING].name = "Player_Attacking";
    obj->stateConfigs[STATE_ATTACKING].HandleEvent = PlayerAttackingHandleEvent;
    obj->stateConfigs[STATE_ATTACKING].Entry = PlayerEnterAttacking;
    obj->stateConfigs[STATE_ATTACKING].Update = PlayerUpdateAttacking;
    obj->stateConfigs[STATE_ATTACKING].Exit = PlayerExitAttacking;

    // Configure valid transitions for STATE_ATTACKING
    StateTransitions(&obj->stateConfigs[STATE_ATTACKING], attackValidTransitions, sizeof(attackValidTransitions) / sizeof(State));

    // ---- STATE_SHIELD state configuration ----
    // Define valid transitions from STATE_SHIELD
    State sheildingValidTransitions[] = {STATE_IDLE, STATE_DEAD};

    // Set up the state configuration for STATE_SHIELD
    obj->stateConfigs[STATE_SHIELD].name = "Player_Shielding";
    obj->stateConfigs[STATE_SHIELD].HandleEvent = PlayerShieldingHandleEvent;
    obj->stateConfigs[STATE_SHIELD].Entry = PlayerEnterShielding;
    obj->stateConfigs[STATE_SHIELD].Update = PlayerUpdateShielding;
    obj->stateConfigs[STATE_SHIELD].Exit = PlayerExitShielding;

    // Configure valid transitions for STATE_SHIELD
    StateTransitions(&obj->stateConfigs[STATE_SHIELD], sheildingValidTransitions, sizeof(sheildingValidTransitions) / sizeof(State));

    // ---- STATE_DEAD state configuration ----
    // Define valid transitions from STATE_DEAD
    State deadValidTransitions[] = {STATE_RESPAWN};

    // Set up the state configuration for STATE_DEAD
    obj->stateConfigs[STATE_DEAD].name = "Player_Dead";
    obj->stateConfigs[STATE_DEAD].HandleEvent = PlayerDieHandleEvent;
    obj->stateConfigs[STATE_DEAD].Entry = PlayerEnterDie;
    obj->stateConfigs[STATE_DEAD].Update = PlayerUpdateDie;
    obj->stateConfigs[STATE_DEAD].Exit = PlayerExitDie;

    // Configure valid transitions for STATE_DEAD
    StateTransitions(&obj->stateConfigs[STATE_DEAD], deadValidTransitions, sizeof(deadValidTransitions) / sizeof(State));

    // ---- STATE_RESPAWN state configuration ----
    // Define valid transitions from STATE_RESPAWN
    State respawnValidTransitions[] = {STATE_IDLE};

    // Set up the state configuration for STATE_RESPAWN
    obj->stateConfigs[STATE_RESPAWN].name = "Player_Respawn";
    obj->stateConfigs[STATE_RESPAWN].HandleEvent = PlayerRespawnHandleEvent;
    obj->stateConfigs[STATE_RESPAWN].Entry = PlayerEnterRespawn;
    obj->stateConfigs[STATE_RESPAWN].Update = PlayerUpdateRespawn;
    obj->stateConfigs[STATE_RESPAWN].Exit = PlayerExitRespawn;

    // Configure valid transitions for STATE_RESPAWN
    StateTransitions(&obj->stateConfigs[STATE_RESPAWN], respawnValidTransitions, sizeof(respawnValidTransitions) / sizeof(State));

    // ---- STATE_CROUCH state configuration ----
    // Define valid transitions from STATE_CROUCH
    State crouchValidTransitions[] = {STATE_IDLE, STATE_DEAD};

    // Set up the state configuration for STATE_CROUCH
    obj->stateConfigs[STATE_CROUCH].name = "Player_Crouch";
    obj->stateConfigs[STATE_CROUCH].HandleEvent = PlayerCrouchHandleEvent;
    obj->stateConfigs[STATE_CROUCH].Entry = PlayerEnterCrouch;
    obj->stateConfigs[STATE_CROUCH].Update = PlayerUpdateCrouch;
    obj->stateConfigs[STATE_CROUCH].Exit = PlayerExitCrouch;

    // Configure valid transitions for STATE_CROUCH
    StateTransitions(&obj->stateConfigs[STATE_CROUCH], crouchValidTransitions, sizeof(crouchValidTransitions) / sizeof(State));

    // ---- STATE_JUMP state configuration ----
    // Define valid transitions from STATE_JUMP
    State jumpValidTransitions[] = {STATE_IDLE, STATE_DEAD};

    // Set up the state configuration for STATE_JUMP
    obj->stateConfigs[STATE_JUMP].name = "Player_Jump";
    obj->stateConfigs[STATE_JUMP].HandleEvent = PlayerJumpHandleEvent;
    obj->stateConfigs[STATE_JUMP].Entry = PlayerEnterJump;
    obj->stateConfigs[STATE_JUMP].Update = PlayerUpdateJump;
    obj->stateConfigs[STATE_JUMP].Exit = PlayerExitJump;

    // Configure valid transitions for STATE_JUMP
    StateTransitions(&obj->stateConfigs[STATE_JUMP], jumpValidTransitions, sizeof(jumpValidTransitions) / sizeof(State));

    // ---- STATE_RUN state configuration ----
    // Define valid transitions from STATE_RUN
    State runValidTransitions[] = {STATE_IDLE, STATE_DEAD};

    // Set up the state configuration for STATE_RUN
    obj->stateConfigs[STATE_RUN].name = "Player_Run";
    obj->stateConfigs[STATE_RUN].HandleEvent = PlayerRunHandleEvent;
    obj->stateConfigs[STATE_RUN].Entry = PlayerEnterRun;
    obj->stateConfigs[STATE_RUN].Update = PlayerUpdateRun;
    obj->stateConfigs[STATE_RUN].Exit = PlayerExitRun;

    // Configure valid transitions for STATE_RUN
    StateTransitions(&obj->stateConfigs[STATE_RUN], runValidTransitions, sizeof(runValidTransitions) / sizeof(State));


}

// Handles events for the Player when in the Idle state
void PlayerIdleHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("\n%s Idle HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);

    switch (event)
    {
    case EVENT_MOVE:
        // Transition back to Idle if no specific event is triggered
        ChangeState(obj, STATE_WALKING);
        break;
    case EVENT_DEFEND:
        // Transition to Shielding state if a defend event is received
        ChangeState(obj, STATE_SHIELD);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
        // Transition to Crouch state if a crouch event is recieved
    case EVENT_CROUCH:
        ChangeState(obj, STATE_CROUCH);
        break;
        // Transition to Jump state if a jump event is recieved
    case EVENT_JUMP:
        ChangeState(obj, STATE_JUMP);
        break;
        // Transition to Run state if a jump event is recieved
    case EVENT_RUN:
        ChangeState(obj, STATE_RUN);
        break;
        // Transition to idle state if the state hasn't changed
    case EVENT_NONE:
        obj->previousState = obj->currentState;
        break;
    // Ignore Events for other cases
    case EVENT_ATTACK:
    case EVENT_RESPAWN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the Player when in the Walking state
void PlayerWalkingHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("%s Walking HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);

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
    case EVENT_MOVE:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the Player when in the Attacking state
void PlayerAttackingHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("\n%s Attacking HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);

    switch (event)
    {
    case EVENT_NONE:
        // Transition back to Idle if no specific event is triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
    // Ignore Events for other cases
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the Player when in the Shielding state
void PlayerShieldingHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("\n%s Sheilding HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);

    switch (event)
    {
    case EVENT_NONE:
        // Transition back to Idle if no specific event is triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DIE:
        // Transition to Dead state if a die event is received
        ChangeState(obj, STATE_DEAD);
        break;
    // Ignore Events for other cases
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the player when in the Crouch state
void PlayerCrouchHandleEvent(GameObject *obj, Event event)
{
    switch (event)
    {
    case EVENT_NONE:
        // Transition back to idle if no event has been triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DIE:
        // Transition to dead state if a die event is recieved
        ChangeState(obj, STATE_DEAD);
        break;
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the player when in the Jump state
void PlayerJumpHandleEvent(GameObject *obj, Event event)
{
    switch (event)
    {
    case EVENT_NONE:
        // Transition back to idle if no event has been triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DIE:
        // Transition to dead state if a die event is recieved
        ChangeState(obj, STATE_DEAD);
        break;
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the player when in the run state
void PlayerRunHandleEvent(GameObject *obj, Event event)
{
    switch (event)
    {
    case EVENT_NONE:
        // Transition back to idle if no event has been triggered
        ChangeState(obj, STATE_IDLE);
        break;
    case EVENT_DIE:
        // Transition to dead state if a die event is recieved
        ChangeState(obj, STATE_DEAD);
        break;
    case EVENT_MOVE:
    case EVENT_ATTACK:
    case EVENT_DEFEND:
    case EVENT_RESPAWN:
    case EVENT_CROUCH:
    case EVENT_JUMP:
    case EVENT_RUN:
    case EVENT_COUNT:
        break;
    }
}

// Handles events for the Player when in the Die state
void PlayerDieHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("\n%s Die HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    (void)event; // ignoring event
}

// Handles events for the Player when in the Respawn state
void PlayerRespawnHandleEvent(GameObject *obj, Event event)
{
    Player *player = (Player *)obj;
    printf("\n%s Die HandleEvent\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    (void)event; // ignoring event
}

void PlayerEnterIdle(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> ENTER -> Idle\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerUpdateIdle(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> UPDATE -> Idle\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerExitIdle(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s <- EXIT <- Idle\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerEnterWalking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> ENTER -> Walking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerUpdateWalking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> UPDATE -> Walking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerExitWalking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s <- EXIT <- Walking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
}

void PlayerEnterAttacking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> ENTER -> Attacking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Example: Deduct some stamina when attacking
}

void PlayerUpdateAttacking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> UPDATE -> Attacking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Check if the attack should end or be interrupted (e.g., stamina depletion)
}

void PlayerExitAttacking(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s <- EXIT <- Attacking\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Reset or adjust any temporary changes during attack, if needed
}

void PlayerEnterShielding(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> ENTER -> Sheilding\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Example: Deduct some stamina for shielding
}
void PlayerUpdateShielding(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s -> UPDATE -> Sheilding\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Example: Check if the shielding duration is over or if stamina is depleted
}

void PlayerExitShielding(GameObject *obj)
{
    Player *player = (Player *)obj;
    printf("\n%s <- EXIT <- Sheilding\n", obj->name);
    printf("Stamina: %.1f, Mana: %.1f\n\n", player->stamina, player->mana);
    // Complete the remainder of the method
    // Reset any temporary shielding effects if necessary
}

void PlayerEnterDie(GameObject *obj)
{
    printf("\n%s -> ENTER -> Die\n", obj->name);
    // Complete the remainder of the method
}

void PlayerUpdateDie(GameObject *obj)
{
    printf("\n%s -> UPDATE -> Die\n", obj->name);
    ChangeState(obj, STATE_RESPAWN);
    // Complete the remainder of the method
}

void PlayerExitDie(GameObject *obj)
{
    printf("\n%s <- EXIT <- Die\n", obj->name);
    // Complete the remainder of the method
}

void PlayerEnterRespawn(GameObject *obj)
{
    printf("\n%s -> ENTER -> Respawn\n", obj->name);
    // Complete the remainder of the method
}

void PlayerUpdateRespawn(GameObject *obj)
{
    printf("\n%s -> UPDATE -> Respawn\n", obj->name);
    ChangeState(obj, STATE_IDLE);
    // Complete the remainder of the method
}

void PlayerExitRespawn(GameObject *obj)
{
    printf("\n%s <- EXIT <- Respawn\n", obj->name);
    // Complete the remainder of the method
}

void PlayerEnterCrouch(GameObject *obj)
{
    printf("\n%s -> ENTER -> Crouch (lowers player to the ground)\n", obj->name);
}

void PlayerUpdateCrouch(GameObject *obj)
{
    printf("%s -> UPDATE -> Crouch (Staying low to ground)\n", obj->name);
}

void PlayerExitCrouch(GameObject *obj)
{
    printf("%s <- EXIT <- Crouch (player stands up)\n", obj->name);
}

void PlayerEnterJump(GameObject *obj)
{
    printf("\n%s -> ENTER -> Jump (player lifts off the ground)\n", obj->name);
}

void PlayerUpdateJump(GameObject *obj)
{
    printf("%s -> UPDATE -> Jump (player rising or falling)\n", obj->name);
}

void PlayerExitJump(GameObject *obj)
{
    printf("%s <- EXIT <- Jump (player back on the ground)\n", obj->name);
}

void PlayerEnterRun(GameObject *obj)
{
    printf("\n%s -> ENTER -> Run (player starts sprinting)\n", obj->name);
}

void PlayerUpdateRun(GameObject *obj)
{
    printf("%s -> UPDATE -> Run (player is sprinting)\n", obj->name);
}

void PlayerExitRun(GameObject *obj)
{
    printf("%s <- EXIT <- Run (player stops sprinting)\n", obj->name);
}