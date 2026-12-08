#include "command.h"
#include "mediator.h"

// Function to execute a command
void ExecuteCommand(Command command, Player *player, float deltaTime)
{
    // Handle idle (input NONE)
    if (command == NONE)
    {
        Idle(player, deltaTime);
        return; // Nothing to process
    }

    // Handle basic movement
    // MOVE DOWN, LEFT, RIGHT are single commands (no combos)
    // Handle them directly
    if (IsCommandActive(command, MOVE_DOWN))
        MoveDown(player, deltaTime);

    if (IsCommandActive(command, MOVE_LEFT))
        MoveLeft(player, deltaTime);

    if (IsCommandActive(command, MOVE_RIGHT))
        MoveRight(player, deltaTime);

    if (IsCommandActive(command, DODGE))
        Dodge(player, deltaTime);
            
    if (IsCommandActive(command, DASH))
        Dash(player, deltaTime);

    // Handle combined commands (combos)
    // Combined MOVE UP AND FIRE
    if (IsCommandActive(command, MOVE_UP) && IsCommandActive(command, FIRE))
    {
        MoveUpFire(player, deltaTime);
    }
    // Combined JUMP AND FIRE (if not MOVE_UP & FIRE)
    else if (IsCommandActive(command, JUMP) && IsCommandActive(command, FIRE))
    {
        JumpFire(player, deltaTime);
    }
    else if (IsCommandActive(command, DASH) && IsCommandActive(command, FIRE))
    {
        DashFire(player, deltaTime);
    }
    
    // Handle individual commands such as MOVE UP, JUMP, FIRE after combos
    else
    {
        if (IsCommandActive(command, MOVE_UP))
        {
            MoveUp(player, deltaTime);
        }
        if (IsCommandActive(command, JUMP))
        {
            Jump(player, deltaTime);
        }
        if (IsCommandActive(command, FIRE))
        {
            Fire(player, deltaTime);
        }

    }
}

// Check if a specific command is active
bool IsCommandActive(Command command, Command filter)
{
    return (command & filter) != 0;
}

// Get the binary representation of the command as a string
// The buffer should be at least COUNT + 1 in size to hold the "string" null terminator
// Example: For command = MOVE_UP | FIRE, the output will be "100001"
// Bits are printed from the highest (COUNT - 1) down to bit 0
void GetCommandBits(Command command, char *buffer)
{
    for (int i = COUNT - 1; i >= 0; i--)
    {
        buffer[COUNT - 1 - i] = (command & (1 << i)) ? '1' : '0';
    }
    buffer[COUNT] = '\0'; // null terminator
}