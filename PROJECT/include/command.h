#ifndef COMMAND_H
#define COMMAND_H

#include <stdbool.h>

#include "player.h"

// Define the Command enum combining different commands into bit flags
// Movement could be defined as just MOVE with direction (for simplicity, each direction is separate)

typedef enum
{
	NONE    	= 0,
	SWORD		= 1 << 0,	// Binary:000001
	SHIELD 		= 1 << 1,	// Binary: 000010
	MAGIC 		= 1 << 2,	// Binary: 000100
	COUNT			= 3 // Total number of commands
} Command;

// Function to execute a command
void ExecuteCommand(Command command, Player *player, float deltaTime);

// Function to show active command bits (for debugging)
void GetCommandBits(Command cmd, char *buffer);

// Check if a specific command is active
bool IsCommandActive(Command command, Command filter);

#endif // COMMAND_H
