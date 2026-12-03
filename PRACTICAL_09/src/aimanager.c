#include <stdlib.h>
#include <time.h>

#include "inputmanager.h"

void InitAIManager()
{
    // Initialize AI
}


Command PollAI()
{
    // Return a random command
    return (Command)(rand() % COMMAND_COUNT);
}

void ExitAIManager()
{
    // Cleanup resources if needed
}
