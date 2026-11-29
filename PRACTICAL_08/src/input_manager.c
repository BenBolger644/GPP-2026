#include <raylib.h>

#include "input_manager.h"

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

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        command |= MOVE_UP;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        command |= MOVE_DOWN;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        command |= MOVE_LEFT;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        command |= MOVE_RIGHT;
    if (IsKeyPressed(KEY_SPACE))
        command |= JUMP;
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        command |= FIRE;
    if (IsKeyPressed(KEY_LEFT_SHIFT))
        command |= DODGE;
    if (IsKeyPressed(KEY_LEFT_CONTROL))
        command |= DASH;

    #define DOUBLE_TAP_WINDOW 0.3 // Two taps count as a double tap if within 0.3 seconds of eachother

    static double lastDPressTime = -1.0; // Starting value used only for when it first runs
    // makes it impossible for the first D press to acciddntly start as a double
    if (IsKeyPressed(KEY_D)) // OnKeyPressed so that it only triggers once per press
    {
        double now = GetTime(); // Raylib function returning seconds elapsed since the game started
        if (now - lastDPressTime <= DOUBLE_TAP_WINDOW) // How many seconds have passed since the previous D press
        {
            command |= DODGE; // shorthand for command = command | DODGE
            lastDPressTime = -1.0f; // Reset back to the impossible starting value
        }
        else
        {
            lastDPressTime = now;
        }
    }

    // Controller Input
    if (IsGamepadAvailable(0))
    {
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP))
            command |= MOVE_UP;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN))
            command |= MOVE_DOWN;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT))
            command |= MOVE_LEFT;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT))
            command |= MOVE_RIGHT;

        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))
            command |= JUMP;
        if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER) > 0.5f)
            command |= FIRE;
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT))
            command |= DASH;

    }

    // Log the command only when it changes (a key or button pressed or released),
    // not every frame, so the console stays readable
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

void DeleteInputManager()
{
    // Cleanup resources if needed
}
