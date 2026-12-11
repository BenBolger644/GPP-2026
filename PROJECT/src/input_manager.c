#include <raylib.h>

#include "input_manager.h"
#include "game.h"

// Sample input initialization
void InitInputManager()
{
    // Initialize input sources (keyboard, controller, etc.)
}

// Sample input polling
Command PollInput()
{
    // Check keyboard input

    Command command = NONE;

    if (IsKeyDown(KEY_S))
        command |= SWORD;
    if (IsKeyDown(KEY_D))
        command |= SHIELD;
    if (IsKeyDown(KEY_M))
        command |= MAGIC;

    static Command previousCommand = NONE;
    if (command != previousCommand)
    {
        char bits[COUNT + 1];
        GetCommandBits(command, bits);
        TraceLog(LOG_INFO, "Command Bits: %s (%d)", bits, command);
        previousCommand = command;
    }

    return command;
}

bool IsRestartPressed()
{
    return IsKeyPressed(KEY_R);
}

void DeleteInputManager()
{
    // Cleanup resources if needed
}
