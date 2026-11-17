#include <iostream>
#include <string>
#include <ctime> // for time
#include <cstdlib> // for random generation

#include <./include/Player.h> // player class
#include <./include/NPC.h> // NPC class
#include <./include/Equipment.h> // the equipment class

using namespace std;

// asks the user to pick a race, keeps asking until the answer is valid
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

// asks the user if they wish to play another game and will ask until valid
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

// gives a fighter the weapon and shield for its race
// GameObject& means the real fighter and not a copy so the changes do stick
void equipFighter(GameObject &fighter, const string &race)
{
    if (race == "Troll") // troll items
    {
        fighter.equip(Equipment("Ground Stomp Shockwave", 10, 2), Equipment("Scales", 5, 1));
    }
    else // orc items
    {
        fighter.equip(Equipment("Sword Slash", 8, 1), Equipment("Shield", 6, 1));
    }
}

class Game
{
private:
    Player player;
    NPC npc;

    GameObject *winner = nullptr; // nullptr means no winner yet, winner is decided at the end of the game

public:
    //Constructor
    // Recieveds the race names so they dont have to be hardcoded
    // const string& passing by reference
    // Member initilizer after the semi colon passes a name to the player and npc constructors before the constructor body runs
    Game(const string &playerRace, const string &npcRace)
    : player(playerRace + " (Player)"), npc(npcRace + " (Boss)") // build both fighters with their names
    {
        equipFighter(player, playerRace); // Gives the player and enemy their race items
        equipFighter(npc, npcRace); 
        player.setPosition(0, 0); // set the collider position to 0, 0 as default for player
        npc.setPosition(30, 0); // set the collider position to 0, 0 as default for npc
    }

    void gameLoop() // continously runs until one fighter is dead
    {
        std::cout << "This is a virtual Turn Based Console Game" << std::endl;
        std::cout << player.getName() << " vs " << npc.getName() << std::endl;

        GameObject *fighters[2] = {&player, &npc}; // adds both fighters to an array so loop treats them the same way
        int round = 1; // the current round number

        while (!winner) // while there is no winner
        {
            std::cout << "--- Round " << round++ << " ---" << std::endl;

            std::cout << "Distance Apart: " << npc.getX() - player.getX() << " | Touching: " << (player.isTouching(&npc) ? "yes" : "no") << std::endl; 
            // Display Distance apart and isTouching to the player each round

            for (int i = 0; i < 2 && !winner; ++i) // each fighter takes one turn and if there is a winner, the for is called off early
            {
                GameObject *actor = fighters[i]; // whose turn it is 
                GameObject *target = fighters[1 - i]; // the other fighter

                actor->takeTurn(target); // Runs players or NPCs version

                if (!target->isAlive()) // is the target alive after the turn
                {
                    winner = actor; // if not, the current turn user is the winner
                }

            }
        }

        std::cout << "\n" << winner->getName() << " has won the game" << std::endl; // Winner announcement
    }
};

int main()
{
    srand(static_cast<unsigned>(time(nullptr))); // seed random numbers with the clock, so each run differs  from the last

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
