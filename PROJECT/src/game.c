#include <math.h>

#include "game.h"

// Initialise Game Data
void InitGame(GameData *data)
{
	// Initialise Player
	Player player = {
		SCREEN_WIDTH -650,	   // Center X
		SCREEN_HEIGHT / 2,	   // Center Y
		DEFAULT_PLAYER_RADIUS, // Radius
		100,				   // Health
		100,                   // Max Health
		0.0f,				   // Breath timer accumulator
		GREEN,                 // Health Bar Colour
		GREEN,				   // Color
	};

	// Set player
	data->player = player;
	data->player.texture = LoadTexture(MECH_SPRITE_PATH);
	data->player.flipX = false;

	Player alien = {
		SCREEN_WIDTH - 150,
		SCREEN_HEIGHT / 2,
		DEFAULT_PLAYER_RADIUS,
		100,
		100,
		0.0f,
		RED,
		MAROON
	};

	// Set Alien
	data->alien = alien;
	data->alien.texture = LoadTexture(ALIEN_SPRITE_PATH);
	data->alien.flipX = true;

	// Initialise HUD
	InitHud(&data->hud);
	InitScore(&data->score);

	// Create Mediator: it connects the player and the HUD
	data->mediator = CreateMediator(&data->player, &data->hud, &data->score);
	data->activeCommand = NONE;

	// Initialise Input Manage
	InitInputManager();

	InitPlayerFSM(&data->player);
	InitPlayerFSM(&data->alien);

	data->activeCommand = NONE;
	data->turn = TURN_PLAYER;
	data->turnTimer = 0.0f;

	data->player.hasShield = false; // set the shield to false on start for both player and alien
	data->alien.hasShield = false;

}

// Moved drawing the character from DrawGame to its own function as now there is an alien too
// Draw a character as a circle with the health bar under it
static void DrawCharacter(const Player *character)
{

	float scale = (character->r * 2 * SPRITE_SCALE) / character->texture.height;

	float drawWidth = character->texture.width * scale;
	float drawHeight = character->texture.height * scale;
	Vector2 position = { character->x - drawWidth / 2, character->y - (drawHeight / 2) + 50};

	DrawTextureEx(character->texture, position, 0.0f, scale, WHITE);
	// Store the characters x and y in a vector2

	// calculate bars X position with the characters x - half the screen width
	int barX = (int)(character->x - HEALTH_BAR_WIDTH / 2);

	// calculate bars Y position with the characters y position + radius + half the offset in constants
	int barY = (int)(character->y + character->r + HEALTH_BAR_Y_OFFSET / 2);

	// Draw the bar with x, y, bar width constant, bar height constant with the colour of darkgray
	DrawRectangle(barX, barY, HEALTH_BAR_WIDTH, HEALTH_BAR_HEIGHT, DARKGRAY);

	// converts health to a float and divided by the maxHealth as a float
	float healthRatio = (float)character->health / (float)character->maxHealth;
	
	// the fill of the bar is the health bar width times the healthRatio (eg. Health is 0.2 so the fill bar is 2/10 of its full size)
	int fillWidth = (int)(HEALTH_BAR_WIDTH * healthRatio);
	
	// Draw the bars fill with the same bar x, y, then the fill width calcualted above, the health bar height, and characters health bar color
	DrawRectangle(barX, barY, fillWidth, HEALTH_BAR_HEIGHT, character->healthBarColor);
}

// Moves one characters hitbox towards the other and checks for a hit every frame
static void UpdateAttack(Player *attacker, Player *target, float deltaTime)
{
	// if the character isn't mid attacking or magic so exit
	if (attacker->state != STATE_ATTACKING && attacker->state != STATE_MAGIC)
		return;

	float speed = 800.0f; // How fast the hitbox travels
	float dx = target->x -attacker->attackX; // DirectionX from the hitbox position to the target
	float dy = target->y - attacker->attackY; // DirectionY from the hitbox position to the target
	float distance = sqrt(dx * dx + dy * dy); // Get the square root of dx*dx and dy*dy

	// Keep moving if the distance is greater than 1.0f
	if (distance > 1.0f)
	{
		attacker->attackX += (dx / distance) * speed * deltaTime; // increase attackX by dx divided by distance times speed and times deltaTime
		attacker->attackY += (dy / distance) * speed * deltaTime; // increase attackY by dy divided by distance times speed and times deltaTime
	}

	// if attacker is in magic State then damage is equal to magic damage else its equal to sword damage
	int damage = (attacker->state == STATE_MAGIC) ? MAGIC_DAMAGE : SWORD_DAMAGE;
	// check if the hitbox is touching the target and apply damage if it is
	ResolveAttack(attacker, target, damage);
}

// Update Game Data
void UpdateGame(GameData *data, float deltaTime)
{
	switch (data->turn)
	{
		case TURN_PLAYER:
		{
			data->activeCommand = PollInput();
			MediatorNotifyAll(data->mediator, data->activeCommand, deltaTime);

			if (data->player.state != STATE_IDLE)
				data->turn = TURN_PLAYER_ACT;
			break;
		}

		case TURN_PLAYER_ACT:
		{
			UpdateState(&data->player, deltaTime);
			UpdateAttack(&data->player, &data->alien, deltaTime);

			if (data->player.state == STATE_IDLE)
			{
				data->turn = TURN_ALIEN;
				data->turnTimer = 0.0f;
			}
			break;
		}

		case TURN_ALIEN:
		{
			UpdateState(&data->alien, deltaTime);
			data->turnTimer += deltaTime;

			if (data->turnTimer >= ALIEN_THINK_TIME)
			{
				AlienTakeTurn(&data->alien);
				data->turn = TURN_ALIEN_ACT;
			}
			break;
		}

		case TURN_ALIEN_ACT:
		{
			UpdateState(&data->alien, deltaTime);
			UpdateAttack(&data->alien, &data->player, deltaTime);

			if (data->alien.state == STATE_IDLE)
				data->turn = TURN_PLAYER;
			break;
		}

		case TURN_GAME_OVER:
		{
			if (IsRestartPressed())
			{
				DeletePlayerFSM(&data->player);
				DeletePlayerFSM(&data->alien);
				if (data->mediator)
				{
					free(data->mediator);
					data->mediator = NULL;
				}
				InitGame(data);

			}
		}
		break;
	}

	if (data->player.state == STATE_DEAD || data->alien.state == STATE_DEAD)
		data->turn = TURN_GAME_OVER;
}

// Draw Game Data
void DrawGame(const GameData *data)
{
	DrawRectangle(0, 0, SCREEN_WIDTH, GROUND_Y, SKY_COLOR);
	DrawRectangle(0, GROUND_Y, SCREEN_WIDTH, SCREEN_HEIGHT - GROUND_Y, GROUND_COLOR);

	DrawCharacter(&data->player); 
	DrawCharacter(&data->alien);

	// if player is in attacking state or magic state, draw a circle with attack X, attack Y, ATTACK_RADIUS and the color yellow if attack, else purple
	if (data->player.state == STATE_ATTACKING || data->player.state == STATE_MAGIC)
		DrawCircleV((Vector2){data->player.attackX, data->player.attackY}, ATTACK_RADIUS, data->player.state == STATE_ATTACKING ? YELLOW : PURPLE);

	// do the same for alien
	if (data->alien.state == STATE_ATTACKING ||data->alien.state == STATE_MAGIC)
		DrawCircleV((Vector2){data->alien.attackX, data->alien.attackY}, ATTACK_RADIUS, data->alien.state == STATE_ATTACKING ? YELLOW : PURPLE);


	if (data->player.hasShield)
		DrawCircleV((Vector2){data->player.x, data->player.y + BUBBLE_Y_OFFSET}, SHIELD_BUBBLE_RADIUS, Fade(MAGENTA, 0.3f));
	if (data->alien.hasShield)
		DrawCircleV((Vector2){data->alien.x, data->alien.y + BUBBLE_Y_OFFSET}, SHIELD_BUBBLE_RADIUS, Fade(MAGENTA, 0.3f));

	// pointer to a string
	// depending on whos turn it is in TurnState, the text is changed as well
	const char *turnText = "Your Turn";
	switch (data->turn)
	{
		case TURN_PLAYER:
			turnText = "Your Turn";
			break;
		case TURN_PLAYER_ACT:
			turnText = "Mech acting";
			break;
		case TURN_ALIEN:
			turnText = "Alien Turn";
			break;
		case TURN_ALIEN_ACT:
			turnText = "Alien acting";
			break;
		case TURN_GAME_OVER:
			turnText = "Game Over: PRESS R TO RESTART";
			break;
	}
	DrawText(turnText, SCREEN_WIDTH / 2 - 50, 20, DEFAULT_FONT_SIZE, DARKGRAY);

	// Drawing HUD
	DrawHud(&data->hud);
	// DrawScore(&data->score); // Do not want score in my turn based. I commented it out rather than removing as time was short
}

// Close Game and free resources
void CloseGame(GameData *data)
{
	TraceLog(LOG_INFO, "Game Closed!");

	UnloadTexture(data->player.texture);
	UnloadTexture(data->alien.texture);

	DeletePlayerFSM(&data->player);
	DeletePlayerFSM(&data->alien);

	// Free Mediator
	if (data->mediator)
	{
		free(data->mediator);
		data->mediator = NULL;
	}

	free(data); // Free game data memory
}