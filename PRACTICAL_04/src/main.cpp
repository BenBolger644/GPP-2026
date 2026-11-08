#include <iostream>
#include <string>
#include <ctime> // for time
#include <cstdlib> // for random generation

#include <./include/Player.h>
#include <./include/NPC.h>
#include <./include/Equipment.h>

using namespace std;

string chooseRace()
{
    string choice; // holds what the user types

    while (true)
    {
        // menu text
        std::cout << "Choose the race you would like to play as:" << std::endl;
        std::cout << "1. Orc" << std::endl;
        std::cout << "2. Troll" << std::endl;

        if (!getline(cin, choice)) // read a whole line as text
        {
            return "Orc";
        }

        if (choice == "1") return "Orc"; // If choice 1
        if (choice == "2") return "Troll"; // if choice 2

        std::cout << "Invalid Choice, Try Again.\n" << std::endl; // Anything else that isnt 1 or 2 fails and the loop restarts
    }
}

bool askPlayAgain()
{
    string answer; // holds what the user types

    while (true)
    {
        std::cout << "\nPlay again (y/n): ";

        if (!getline(cin, answer)) // if input closed, stop playing rather than looping forever
        {
            return false;
        }


        // accepts uppercase and lowercase
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;

        std::cout << "Please type Y/y or N/n" << std::endl;
    }
}

void equipFighter(GameObject &fighter, const string &race)
{
    if (race == "Troll")
    {
        fighter.equip(Equipment("Ground Stomp Shockwave", 10, 2), Equipment("Scales", 5, 1));
    }
    else
    {
        fighter.equip(Equipment("Sword Slash", 8, 1), Equipment("Shield", 6, 1));
    }
}

class Game
{
private:
    Player player;
    NPC npc;

    GameObject *winner = nullptr;

public:
    //Constructor
    // Recieveds the race names so they dont have to be hardcoded
    // const string& passing by reference
    // Member initilizer after the semi colon passes a name to the player and npc constructors before the constructor body runs
    Game(const string &playerRace, const string &npcRace)
    : player(playerRace + " (Player)"), npc(npcRace + " (Boss)") 
    {
        equipFighter(player, playerRace);
        equipFighter(npc, npcRace);
    }

    void gameLoop()
    {
        std::cout << "This is a virtual Turn Based Console Game" << std::endl;
        std::cout << player.getName() << " vs " << npc.getName() << std::endl;

        GameObject *fighters[2] = {&player, &npc};
        int round = 1;

        while (!winner)
        {
            std::cout << "--- Round " << round++ << " ---" << std::endl;

            for (int i = 0; i < 2 && !winner; ++i)
            {
                GameObject *actor = fighters[i];
                GameObject *target = fighters[1 - i];

                actor->takeTurn(target);

                if (!target->isAlive())
                {
                    winner = actor;
                }

            }
        }

        std::cout << "\n" << winner->getName() << " has won the game" << std::endl;
    }
};

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    bool playAgain = true; // Keeps the loop running if the player wants to play again

    while (playAgain)
    {
        // asks the user which race they want to play
        string playerRace = chooseRace();

        // Gives the npc whichever race the user didnt choose
        string npcRace = (playerRace == "Orc") ? "Troll" : "Orc";

        // build the game with both races, then start it
        Game game(playerRace, npcRace);
        game.gameLoop();

        playAgain = askPlayAgain(); // Ask at the end of the round, whether the user wants to play another
    }

    cout << "Thank you for playing my game!" << endl;
    cin.get();
}
