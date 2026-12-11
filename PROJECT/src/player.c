#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "player.h"
#include "circle.h"
#include "constants.h"
#include "score.h"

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

// Runs when the player enters attacking
void PlayerEnterAttacking(Player *player, float deltaTime) 
{
	(void)deltaTime; // Entry only runs once so I voided deltaTime as it returned compiler errors without
	player->attackHasHit = false;  // set attackHasHit to false
	player->attackX = player->x; // set the attackX to playerX
	player->attackY = player->y; // set the attackY to playerY
}

// This runs every single frame when player is in AttackingState
void PlayerUpdateAttacking(Player *player, float deltaTime)
{
	(void)deltaTime; // Player attacking does not use deltaTime either so it is voided
	if (player->stateTimer >= ACTION_DURATION) // If players stateTimer is over the ACTION_DURATION
		HandleEvent(player, EVENT_ANIMATION_DONE);	// Then call EVENT_ANIMATION_DONE
}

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

void PlayerEnterShielding(Player *player, float deltaTime)
{
	(void)deltaTime;
	player->hasShield = true;
}
// Update Shielding doesnt actually do anything other checking if the stateTimer has passed ActionDuration
// The functionality of Shielding is in Enter Shielding where it sets a bool to tell the game that the player will have shield for the next turn
void PlayerUpdateShielding(Player *player, float deltaTime)
{
	(void)deltaTime;
	if (player->stateTimer >= ACTION_DURATION)
		HandleEvent(player, EVENT_ANIMATION_DONE);
}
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

// Same as Enter Attacking
void PlayerEnterMagic(Player *player, float deltaTime)
{
	(void)deltaTime;
	player->attackHasHit = false;
	player->attackX = player->x;
	player->attackY = player->y;
}

// Same as update Attacking
void PlayerUpdateMagic(Player *player, float deltaTime)
{
	(void)deltaTime;
	if (player->stateTimer >= ACTION_DURATION)
		HandleEvent(player, EVENT_ANIMATION_DONE);
}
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

void ResolveAttack(Player *attacker, Player *target, int damage)
{
	// If this attack has already hit then dont check or deal damage again
	if (attacker->attackHasHit)
		return;
	
	// Build the circles for hitbox and targets body with x, y and radius
	Circle attackCircle = { attacker->attackX, attacker->attackY, ATTACK_RADIUS}; 
	Circle targetCircle = { target->x, target->y, target->r };

	// If these two circles are colliding
	if (collision(attackCircle, targetCircle))
	{
		int finalDamage = damage;
		if (target->hasShield)
			finalDamage = (int)(damage * SHIELD_BLOCK_RATIO); // half the damage if the target is shielding
			target->hasShield = false;

		target->health -= finalDamage; // minus the damage from the health
		if (target->health < 0) // if the health is less than 0 after damage taken then set it back to 0
			target->health = 0;

		attacker->attackHasHit = true; // set attackHasHit to true

		if (target->health == 0)
			HandleEvent(target, EVENT_DIE); // Call Event Die on the target if the health is 0
	}
}

// rolls a number between 0-99 and picks an action based on the health.
// I wanted to give the alien some variety so this was the best way I could come up with
// When the alien is low health, it shields more, when the alien is high health then it tends to attack more
void AlienTakeTurn(Player *alien)
{
	int healthPercent = (alien->health * 100) / alien->maxHealth; // gets the health percent by multiplying health by 100 and dividing by maxhealth
	int roll= rand() % 100; // rolls a number between 0 and 99

	// If the alien is low health
	if (healthPercent < 30)
	{
		if (roll < 50)
			HandleEvent(alien, EVENT_DEFEND);
		else if (roll < 80)
			HandleEvent(alien, EVENT_ATTACK);
		else
			HandleEvent(alien, EVENT_MAGIC);
	}
	else
	{
		// if the alien is high health
		if (roll < 20)
			HandleEvent(alien, EVENT_DEFEND);
		else if (roll < 70)
			HandleEvent(alien, EVENT_ATTACK);
		else
			HandleEvent(alien, EVENT_ATTACK);
	}
}
