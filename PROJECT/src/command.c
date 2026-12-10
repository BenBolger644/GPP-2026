#include "command.h"
#include "mediator.h"

// Function to execute a command
void ExecuteCommand(Command command, Player *player, float deltaTime)
{
    UpdateState(player, deltaTime); // This keeps the current state running and the timer working

    // Handle idle (input NONE)
    if (command == NONE)
    {
        Idle(player, deltaTime);
        return; // Nothing to process
    }

    if (IsCommandActive(command, SWORD))
        HandleEvent(player, EVENT_ATTACK);

    if (IsCommandActive(command, SHIELD))
        HandleEvent(player, EVENT_DEFEND);

    if (IsCommandActive(command, MAGIC))
        HandleEvent(player, EVENT_MAGIC);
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