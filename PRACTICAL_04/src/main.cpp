#include <iostream>
#include <string>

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
        cout << "Choose the race you would like to play as:" << endl;
        cout << "1. Orc" << endl;
        cout << "2. Troll" << endl;

        if (!getline(cin, choice)) // read a whole line as text
        {
            return "Orc";
        }

        if (choice == "1") return "Orc"; // If choice 1
        if (choice == "2") return "Troll"; // if choice 2

        cout << "Invalid Choice, Try Again.\n" << endl; // Anything else that isnt 1 or 2 fails and the loop restarts
    }
}

bool askPlayAgain()
{
    string answer; // holds what the user types

    while (true)
    {
        cout << "\nPlay again (y/n): ";

        if (!getline(cin, answer)) // if input closed, stop playing rather than looping forever
        {
            return false;
        }


        // accepts uppercase and lowercase
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;

        cout << "Please type Y/y or N/n" << endl;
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
    : player(playerRace + " (Player)"), npc(npcRace + " (Boss)") {}

    void gameloop()
    {
        cout << "Welcome to a turn based Dungeon Crawler!" << endl;

        // Uncomment and try to compile. Why are errors produced?
        // GameObject go; // Error: Cannot instantiate an abstract class (GameObject has pure virtual methods)
        // go.attack(); // Error: attack is a pure virtual method

        // Uncomment and try to compile. What happens when we try to access a pure virtual method directly?
        // NPC npc;
        // npc.attack(nullptr); // Error: attack is a pure virtual method - Cannot call this directly from the base class

        // Uncomment and try to compile. What happens if we try to access a non-virtual method?
        // NPC npc;
        // npc.getHealth(); // This is fine, but if getHealth() is not overridden, it uses the base class method

        cout << "Let go create a Player" << endl;
        player.walk(); // Method call walk() - Bound at compile time to Player's walk()

        cout << "Let go create an NPC" << endl;
        npc.walk(); // Method call walk() - Bound at compile time to NPC's walk()

        // Uncomment to see the issue with calling the pure virtual method
        // player.attack(nullptr); // Error: Cannot call attack on Player; it must be implemented

        // Main GameLoop
        while (player.getHealth() > 0 && npc.getHealth() > 0)
        {
            // Player attacks NPC
            player.attack(npc); // Player attacks NPC - Bound at runtime to Player's attack()
            player.defend();    // Player defends - Bound at compile time to Player's defend()

            // NPC attacks Player
            npc.attack(player); // NPC attacks Player - Bound at runtime to NPC's attack()
            npc.defend();       // NPC defends - Bound at compile time to NPC's defend()

            // Assign NPC memory address to GameObject pointer
            GameObject *ptr_go = &npc;
            ptr_go->walk();         // Bound at runtime -> action based on pointer (NPC's walk())
            ptr_go->attack(player); // NPC attacks Player through GameObject pointer - Bound at runtime to NPC's attack()
            ptr_go->defend();       // NPC defends through GameObject pointer - Bound at runtime to NPC's defend()

            // Assign Player memory address to GameObject pointer
            ptr_go = &player;
            ptr_go->walk();      // Bound at runtime -> action based on pointer (Player's walk())
            ptr_go->attack(npc); // Player attacks NPC through GameObject pointer - Bound at runtime to Player's attack()
            ptr_go->defend();    // Player defends through GameObject pointer - Bound at runtime to Player's defend()

            // Check for winner
            if (player.getHealth() <= 0)
            {
                winner = &npc;
                break; // End loop if winner is determined
            }
            else if (npc.getHealth() <= 0)
            {
                winner = &player;
                break; // End loop if winner is determined
            }
        }

        // Output the winner
        if (winner)
        {
            std::cout << winner->getName() << " has won the battle!" << std::endl;
        }
    }
};

int main()
{
    Equipment stomp("Ground Stomp Shockwave", 10, 2);
    cout << stomp.isReady() << endl;
    stomp.startCooldown();
    cout << stomp.isReady() << endl;
    stomp.tick();
    cout << stomp.isReady() << endl;
    stomp.tick();
    cout << stomp.isReady() << endl;

    bool playAgain = true; // Keeps the loop running if the player wants to play again

    while (playAgain)
    {
        // asks the user which race they want to play
        string playerRace = chooseRace();

        // Gives the npc whichever race the user didnt choose
        string npcRace = (playerRace == "Orc") ? "Troll" : "Orc";

        // build the game with both races, then start it
        Game game(playerRace, npcRace);
        game.gameloop();

        playAgain = askPlayAgain(); // Ask at the end of the round, whether the user wants to play another
    }

    cout << "Thank you for playing my game!" << endl;
    cin.get();
}
