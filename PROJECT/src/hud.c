#include "hud.h"
#include "constants.h"

// Set the HUD to its starting state
void InitHud(Hud *hud)
{
    hud->lastCommand = NONE;
}

// React to this frame's command
void UpdateHud(Hud *hud, Command command)
{
    hud->lastCommand = command;
}

// Draw the HUD on screen
void DrawHud(const Hud *hud)
{
    // Starting position on screen y axis
    int y = DEFAULT_TEXT_Y_AXIS;

    // Command as bits, e.g. MOVE_LEFT | JUMP -> 010100
    char bits[COUNT + 1];
    GetCommandBits(hud->lastCommand, bits);
    DrawText(TextFormat("Command: %s", bits), 10, y, DEFAULT_FONT_SIZE, DARKGRAY);
    y += DEFAULT_TEXT_Y_OFFSET;
}
