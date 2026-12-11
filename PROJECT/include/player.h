#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include "constants.h"

#include "fsm.h"

// Player Structure Data
typedef struct Player
{
    float x; // X screen position
    float y; // Y screen position
    int r; // draw radius (this does change slightly every frame from the breathing effect)
    int health; // the current health of the character, this affects the health bar the most and determines if the player is dead
    int maxHealth; // the health when at full, this calculates the healthbars fill on start
    float breathTimer; // gives the pulsing affect
    Color healthBarColor; // the fill colour for the characters health bar (Green for player and Red for alien)
    Color color; // The circle colour, this will be replaced by the player sprite

    Texture2D texture; // The characters texture
    bool flipX; // Used to flip the sprites around so they face eachother

    State state; // Which state the character is currently in
    State previousState; // the state the character was in before the last changeState
    float stateTimer; // seconds that have been spent in the current state
    StateConfig *stateConfigs; // The array of STATE_COUNT stateConfigs

    float attackX; // attack hitbox x
    float attackY; // attack hitbox y
    bool attackHasHit; // true when the swing has done its damage
    bool hasShield; // does the character have shield for the next attack
} Player;

// Player Behaviours

// the breathing idle animation.
void Idle(Player *player, float deltaTime);

// fills in player->stateConfigs foe every state and sets up each states nextStates.
// Called once per character
void InitPlayerFSM(Player *player);

// Frees up everything InitPlayerFSM allocated
// called on shutsdown
void DeletePlayerFSM(Player *player);

void PlayerIdleHandleEvent(Player *player, Event event);
void PlayerEnterIdle(Player *player, float deltaTime);
void PlayerUpdateIdle(Player *player, float deltaTime);
void PlayerExitIdle(Player *player, float deltaTime);

void PlayerAttackingHandleEvent(Player *player, Event event);
void PlayerEnterAttacking(Player *player, float deltaTime);
void PlayerUpdateAttacking(Player *player, float deltaTime);
void PlayerExitAttacking(Player *player, float deltaTime);

void PlayerShieldingHandleEvent(Player *player, Event event);
void PlayerEnterShielding(Player *player, float deltaTime);
void PlayerUpdateShielding(Player *player, float deltaTime);
void PlayerExitShielding(Player *player, float deltaTime);

void PlayerMagicHandleEvent(Player *player, Event event);
void PlayerEnterMagic(Player *player, float deltaTime);
void PlayerUpdateMagic(Player *player, float deltaTime);
void PlayerExitMagic(Player *player, float deltaTime);

void PlayerDeadHandleEvent(Player *player, Event event);
void PlayerEnterDead(Player *player, float deltaTime);
void PlayerUpdateDead(Player *player, float deltaTime);
void PlayerExitDead(Player *player, float deltaTime);

void ResolveAttack(Player *attacker, Player *target, int damage);

// picks the action the alien uses each turn
void AlienTakeTurn(Player *player);

#endif
