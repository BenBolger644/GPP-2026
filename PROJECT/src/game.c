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
		GREEN,				   // Color
	};

	// Set player
	data->player = player;

	Player alien = {
		SCREEN_WIDTH - 150,
		SCREEN_HEIGHT / 2,
		DEFAULT_PLAYER_RADIUS,
		100,
		100,
		0.0f,
		MAROON
	};

	// Set Alien
	data->alien = alien;

	// Initialise HUD
	InitHud(&data->hud);
	InitScore(&data->score);

	// Create Mediator: it connects the player and the HUD
	data->mediator = CreateMediator(&data->player, &data->hud, &data->score);
	data->activeCommand = NONE;

	// Initialise Input Manage
	InitInputManager();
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
	// Drawing Player and Position Data
	Vector2 position = {data->player.x, data->player.y};
	DrawCircleV(position, data->player.r, data->player.color);

	Vector2 alienPosition = {data->alien.x, data->alien.y};
	DrawCircleV(alienPosition, data->alien.r, data->alien.color);

	// Drawing HUD
	DrawHud(&data->hud);

	DrawScore(&data->score);
}

// Close Game and free resources
void CloseGame(GameData *data)
{
	TraceLog(LOG_INFO, "Game Closed!");

	// Free Mediator
	if (data->mediator)
	{
		free(data->mediator);
		data->mediator = NULL;
	}

	free(data); // Free game data memory
}