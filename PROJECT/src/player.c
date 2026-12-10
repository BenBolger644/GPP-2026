#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "player.h"

// Player Idle Behaviour
void Idle(Player *player, float deltaTime)
{
	// Simple breathing effect by changing radius over time
	// Idle animation
	player->breathTimer += deltaTime;
	player->color = GREEN; // Change color to indicate idle or default color
	float wave = sinf(player->breathTimer * 3.0f);
	float scale = 1.0f + (wave * 0.05f);

	player->r = (int)(DEFAULT_PLAYER_RADIUS * scale);
}

// What happens to an idle character when an event comes in
void PlayerIdleHandleEvent(Player *player, Event event)
{
	switch(event)
	{
		case EVENT_ATTACK:
			ChangeState(player, STATE_ATTACKING);
			break;
		case EVENT_DEFEND:
			ChangeState(player, STATE_SHIELDING);
			break;
		case EVENT_MAGIC:
			ChangeState(player, STATE_MAGIC);
			break;
		case EVENT_DIE:
			ChangeState(player, STATE_DEAD);
			break;
		case EVENT_NONE:
		case EVENT_ANIMATION_DONE:
		case EVENT_COUNT:
			break;
	}
}


// Note: Used Void to stop the compiler giving errors.
// This is not permanent and will be fixed when the actual actions are done

// exit and Entry are empty as idle has no setup or takedown
void PlayerEnterIdle(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerUpdateIdle(Player *player, float deltaTime) { Idle(player, deltaTime); }
void PlayerExitIdle(Player *player, float deltaTime) { (void)player; (void)deltaTime; }

// what happens when the player is attacking and an event comes in
void PlayerAttackingHandleEvent(Player *player, Event event)
{
	switch (event)
	{
		case EVENT_ANIMATION_DONE:
			ChangeState(player, STATE_IDLE);
			break;
		case EVENT_DIE:
			ChangeState(player, STATE_DEAD);
			break;
		default:
			break;
	}
}

void PlayerEnterAttacking(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerUpdateAttacking(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerExitAttacking(Player *player, float deltaTime) { (void)player; (void)deltaTime; }

// What happens when an event comes in and the player is in shielding state
void PlayerShieldingHandleEvent(Player *player, Event event)
{
	switch (event)
	{
		case EVENT_ANIMATION_DONE:
			ChangeState(player, STATE_IDLE);
			break;
		case EVENT_DIE:
			ChangeState(player, STATE_DEAD);
			break;
		default:
			break;
	}
}

void PlayerEnterShielding(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerUpdateShielding(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerExitShielding(Player *player, float deltaTime) { (void)player; (void)deltaTime; }

// what happens when an event comes in and the player is using magic
void PlayerMagicHandleEvent(Player *player, Event event)
{
	switch (event)
	{
		case EVENT_ANIMATION_DONE:
			ChangeState(player, STATE_IDLE);
			break;
		case EVENT_DIE:
			ChangeState(player, STATE_DEAD);
			break;
		default:
			break;
	}
}

void PlayerEnterMagic(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerUpdateMagic(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerExitMagic(Player *player, float deltaTime) { (void)player; (void)deltaTime; }

// there is no next states for dead
void PlayerDeadHandleEvent(Player *player, Event event) { (void)player; (void)event; }
void PlayerEnterDead(Player *player, float deltaTime) { (void)player; player->color = GRAY; }
void PlayerUpdateDead(Player *player, float deltaTime) { (void)player; (void)deltaTime; }
void PlayerExitDead(Player *player, float deltaTime) { (void)player; (void)deltaTime; }

// builds the stateConfigs for one character
void InitPlayerFSM(Player *player)
{
	// One stateConfig for each state
	player->stateConfigs = (StateConfig *)malloc(sizeof(StateConfig) * STATE_COUNT);
	if (!player->stateConfigs)
	{
		TraceLog(LOG_ERROR, "Failed to allocated state configs");
		exit(1); // if this table fails the game exits as nothing can happen without it
	}

	// Idle can go to every action
	State idleTransitions[] = { STATE_ATTACKING, STATE_SHIELDING, STATE_MAGIC, STATE_DEAD};
	
	
	player->stateConfigs[STATE_IDLE] = (StateConfig){ "Idle", PlayerIdleHandleEvent, PlayerEnterIdle, PlayerUpdateIdle, PlayerExitIdle};
	
	// stateTransitions allocates nextStates and then copies idleTransitions into it
	StateTransitions(&player->stateConfigs[STATE_IDLE], idleTransitions, sizeof(idleTransitions) / sizeof(State));

	State attackingTransitions[] = { STATE_IDLE, STATE_DEAD};
	player->stateConfigs[STATE_ATTACKING] = (StateConfig){ "Attacking", PlayerAttackingHandleEvent, PlayerEnterAttacking, PlayerUpdateAttacking, PlayerExitAttacking};
	StateTransitions(&player->stateConfigs[STATE_ATTACKING], attackingTransitions, sizeof(attackingTransitions) / sizeof(State));

	State shieldingTransitions[] = { STATE_IDLE, STATE_DEAD};
	player->stateConfigs[STATE_SHIELDING] = (StateConfig){ "Shielding", PlayerShieldingHandleEvent, PlayerEnterShielding, PlayerUpdateShielding, PlayerExitShielding};
	StateTransitions(&player->stateConfigs[STATE_SHIELDING], shieldingTransitions, sizeof(shieldingTransitions) / sizeof(State));

	State magicTransitions[] = { STATE_IDLE, STATE_DEAD};
	player->stateConfigs[STATE_MAGIC] = (StateConfig){ "Magic", PlayerMagicHandleEvent, PlayerEnterMagic, PlayerUpdateMagic, PlayerExitMagic};
	StateTransitions(&player->stateConfigs[STATE_MAGIC], magicTransitions, sizeof(magicTransitions) / sizeof(State));

	// Dead has no next states
	player->stateConfigs[STATE_DEAD] = (StateConfig){ "Dead", PlayerDeadHandleEvent, PlayerEnterDead, PlayerUpdateDead, PlayerExitDead};

	// Every character starts idle with a stateTimer of 0
	player->state = STATE_IDLE;
	player->previousState = STATE_IDLE;
	player->stateTimer = 0.0f;
}

// frees up everything that InitPlayerFSM allocated. Called on shutdown for each character
void DeletePlayerFSM(Player *player)
{
	if (player->stateConfigs)
	{
		for (int i = 0; i < STATE_COUNT; i++)
			free(player->stateConfigs[i].nextStates); // freeseverything in the table
		free(player->stateConfigs); // Frees the table
		player->stateConfigs = NULL; // sets it to null so a second call doesnt affect anything
	}
}
