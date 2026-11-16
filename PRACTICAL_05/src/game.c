#include "stdio.h"

#include "raylib.h"

#include "../include/game.h"

Texture2D game_pad; // Declare the gamepad texture globally

Texture2D fred; // Freds Sprite
Vector2 fredPos = {300, 600}; // Freds position on screen
float fredSpeed = 200.0f; // freds speed in pixels per second

bool circleIsRed = true; // tracks if the circle is red or not

#define MAX_DOTS 100 // The most circles the player can place
Vector2 dots[MAX_DOTS]; // used for storing the position of every circle clicked
int dotCount = 0; // how many dots are currently on screen

void InitGame()
{
	printf("Game Initialized!\n");
	game_pad = LoadTexture("resources/R36SControls480.png"); // Load the gamepad texture
	fred = LoadTexture("resources/player.png");
}

void UpdateGame()
{
	// movement for fred

	// time in seconds since the last frame. Multiplying speed by dt (deltatime) for short keeps movement speed smooth across different frame rates
	float dt = GetFrameTime();

	if (IsKeyDown(KEY_RIGHT)) fredPos.x += fredSpeed * dt; // Right
	if (IsKeyDown(KEY_LEFT)) fredPos.x -= fredSpeed * dt; // Left
	if (IsKeyDown(KEY_DOWN)) fredPos.y += fredSpeed * dt; // Down
	if (IsKeyDown(KEY_UP)) fredPos.y -= fredSpeed * dt; // Up

	if (IsKeyPressed(KEY_SPACE)) circleIsRed = !circleIsRed;

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && dotCount < MAX_DOTS)
	{
		dots[dotCount] = GetMousePosition(); // Save where the click happened
		dotCount++; // adds 1 to the dot count
	}

}	

void DrawGame()
{
	DrawText("Raylib Starter Kit!", 50, 50, 20, DARKBLUE);
	DrawText("Game Updating...", 50, 170, 20, DARKBLUE);

	// The custom RGBA colour (Green)
	Color myCustomColor = (Color){150, 200, 100, 255};

	// Circle using centre x, centre y, radius and the color
	DrawCircle(300, 100, 30, circleIsRed ? RED : GOLD);

	// Rectangle with x, y, width, height and colour
	DrawRectangle(60, 200, 80, 40, BLUE);

	// Line with a start x, start y, end x, end y and colour
	DrawLine(160, 200, 300, 240, DARKGREEN);

	// Triangle with the three corner points, and then the colour
	DrawTriangle((Vector2){220, 130}, (Vector2){190, 180}, (Vector2){250, 180}, PURPLE);

	//Rectangle using my custom colour
	DrawRectangle(60, 250, 80, 20, myCustomColor);


	// Freds Scene
	DrawRectangle(0, 700, 900, 50, DARKGREEN);

	// used transparency here so other circles can be seen over eachother.
	// if this was non transparent, there could be 50 dots in one spot and the player would think its just 1
	Color dotColor = (Color){ 255, 140, 0, 160};

	for (int i = 0; i < dotCount; i++)
	{
		DrawCircleV(dots[i], 10, dotColor); // circle at the saved positions with a radius of 10 and colour white
	}

	// Drawing fred
	DrawTexture(fred, fredPos.x, fredPos.y, WHITE);

	DrawTexture(game_pad, 0, 0, WHITE); // Draw the gamepad texture
}

void CloseGame()
{
	printf("Game Closed!\n");
	UnloadTexture(game_pad);
	UnloadTexture(fred);
}
