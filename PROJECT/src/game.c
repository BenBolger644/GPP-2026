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

// Update Game Data
void UpdateGame(GameData *data, float deltaTime)
{
	// Poll input and Handle Command
	data->activeCommand = PollInput();
	MediatorNotifyAll(data->mediator, data->activeCommand, deltaTime);
}

// Draw Game Data
void DrawGame(const GameData *data)
{
	DrawRectangle(0, 0, SCREEN_WIDTH, GROUND_Y, SKY_COLOR);
	DrawRectangle(0, GROUND_Y, SCREEN_WIDTH, SCREEN_HEIGHT - GROUND_Y, GROUND_COLOR);

	DrawCharacter(&data->player); 
	DrawCharacter(&data->alien);

	DrawText("Your turn", SCREEN_WIDTH / 2 - 50, 20, DEFAULT_FONT_SIZE, DARKGRAY);

	// Drawing HUD
	DrawHud(&data->hud);
	DrawScore(&data->score);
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