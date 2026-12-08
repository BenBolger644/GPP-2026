#ifndef COMMAND_H
#define COMMAND_H

#include <stdbool.h>

#include "player.h"

// Define the Command enum combining different commands into bit flags
// Movement could be defined as just MOVE with direction (for simplicity, each direction is separate)

typedef enum
{
	SWORD		 	= 0,		// No command
	SHIELD 		= 1 << 0,	// Binary: 000001
	MAGIC 		= 1 << 1,	// Binary: 000010
	COUNT			= 3 // Total number of commands
} Command;

// Function to execute a command
void ExecuteCommand(Command command, Player *player, float deltaTime);

// Function to show active command bits (for debugging)
void GetCommandBits(Command cmd, char *buffer);

// Check if a specific command is active
bool IsCommandActive(Command command, Command filter);

#endif // COMMAND_H
