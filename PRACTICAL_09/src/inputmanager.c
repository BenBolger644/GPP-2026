#include <stdlib.h>
#include <time.h>

#include "inputmanager.h"

void InitInputManager()
{
    // Initialize input sources (keyboard, controller, etc.)
}

// Changed so the next command is from a fixed text rather than random
// This means every output is identical and easier to test the new states added
Command PollInput()
{
    static const Command script[] = {
        COMMAND_CROUCH, COMMAND_NONE,
        COMMAND_JUMP, COMMAND_NONE,
        COMMAND_RUN, COMMAND_NONE,
        COMMAND_CROUCH, COMMAND_COLLISION_START, COMMAND_NONE,
        COMMAND_JUMP, COMMAND_COLLISION_START, COMMAND_NONE,
        COMMAND_RUN, COMMAND_COLLISION_START, COMMAND_NONE,
        COMMAND_CROUCH, COMMAND_CROUCH, COMMAND_RUN, COMMAND_NONE,
        COMMAND_JUMP, COMMAND_FIRE, COMMAND_NONE,
        COMMAND_FIRE, COMMAND_COLLISION_END,
        COMMAND_MOVE_UP, COMMAND_FIRE, COMMAND_NONE
    };

    // index of the next command to return. Static so it keeps its value between different calls instead of resetting to 0 each time
    static int next = 0; // remember which command comes next
    int count = sizeof(script) / sizeof(script[0]);

    // Once the script is finished keep returning COMMAND_NONE
    if (next >= count)
        return COMMAND_NONE; // list has finished

    return script[next++];
}

void ExitInputManager()
{
    // Cleanup resources if needed
}
