#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "../include/events.h"
#include "../include/fsm.h"
#include "../include/gameobject.h"
#include "../include/player.h"
#include "../include/npc.h"
#include "../include/mediator.h"
#include "../include/inputmanager.h"
#include "../include/aimanager.h"

int main()
{
    // Seed the random number generator once at the start of the program
    srand(time(NULL));

    // Initialize a player object with the name "Player Hero"
    Player *player = InitPlayer("Player Hero");

    printf("\n#######################################\n");
    printf("\t%s Handle Events", player->base.name);
    printf("\n#######################################\n");

    // Print the configuration for each state of the player
    PrintStateConfigs(player->base.stateConfigs, STATE_COUNT);

    Command command;
    Mediator *mediator = CreateMediator(&player->base);

    // Poll input and Execute command
    // Example of handling a sequence of events and state updates for the player
    // Will PollInput 20 times

    // Counter
    int counter_player_actions = 0;

    while (counter_player_actions < 27) // Changed to 27 so it matches the length of the test script
    {
        command = PollInput();
        ExecuteCommand(command, mediator); // Command interacts with FSM via Mediator
        UpdateState(&player->base);        // Update to apply the state's behavior
        usleep(100000);                    // Sleep for 100 ms
        counter_player_actions++;
    }

    // Initialize an NPC object with the name "NPC Guard"
    NPC *enemy = InitNPC("NPC Guard");

    printf("\n#######################################\n");
    printf("\t%s Handle Events", enemy->base.name);
    printf("\n#######################################\n");

    // Print the configuration for each state of the NPC
    PrintStateConfigs(enemy->base.stateConfigs, STATE_COUNT);

    // Sequence of events for the NPC (enemy) and associated state updates
    HandleEvent(&enemy->base, EVENT_ATTACK); // NPC handles an attack event
    UpdateState(&enemy->base);               // Update state

    HandleEvent(&enemy->base, EVENT_DEFEND); // NPC handles a defend event
    UpdateState(&enemy->base);               // Update state

    HandleEvent(&enemy->base, EVENT_DIE); // NPC handles a "die" event
    UpdateState(&enemy->base);            // Update state

    // Poll AI and Execute command
    // Example of handling a sequence of events and state updates for the NPC
    // Will PollAI 20 times
    // Counter

    printf("\n#######################################\n");
    printf("\t%s Handle AI Events", enemy->base.name);
    printf("\n#######################################\n");

    HandleEvent(&enemy->base, EVENT_NONE); // NPC handles NONE event
                                           // Set to IDLE
    UpdateState(&enemy->base);             // Update state

    // Mediate for the enemy NPC
    mediator = CreateMediator(&enemy->base);

    int counter_npc_ai_actions = 0;

    while (counter_npc_ai_actions < 10)
    {
        command = PollAI();                // Gets a Random Command from AI Manager
        ExecuteCommand(command, mediator); // Command interacts with FSM via Mediator
        UpdateState(&enemy->base);         // Update to apply the state's behavior
        usleep(100000);                    // Sleep for 100 ms
        counter_npc_ai_actions++;
    }

    // Cleanup - delete the player and NPC objects
    DeleteGameObject(&player->base);
    DeleteGameObject(&enemy->base);

    return 0;
}
