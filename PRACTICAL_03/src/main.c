// Missile Defense: Console-based missile targeting game started by Starter Kit and finished by Benjamin Bolger

#include <stdio.h> // for printf, scanf, getchar and fgets for input and output
#include <stdlib.h> // for malloc, free (for memory) and abs (absolute values)
#include <stdbool.h> // gives the bool type with true or false
#include <string.h> // strcmp (compares two strings together)

// the grid is GRID_SIZE x GRID_SIZE, so valid positions are anywhere from 0 to GRID_SIZE -1
#define GRID_SIZE 10 // valid positions are 0 to 9

// Define Position xy struct
typedef struct Position
{
  int x;  // the horizontal position
  int y; // the vertical position
} Coordinates; // coordinates is the nickname for the struct

// Define WarHead enum type
typedef enum
{
  EXPLOSIVE, // selected as 1 in the menu, hits a target dead on
  NUCLEAR // selected as 2 in the menu, hits a 3x3 area
} WarHead; // Warhead is the nickname for this enum

// Define Enemy struct type with Coordinates
typedef struct Enemy
{
  Coordinates coordinates; // Enemies coordinates
} Target; // The name given to enemy Target

// Define Missile struct type with WarHead, Coordinates, Target, and armed status
typedef struct Missile
{
  WarHead payload; // The selected missile
  Coordinates coordinates; // The coordinates chosen
  Target target; // the target chosen

  bool armed; // is the missile armed or not

  // ADVANCED: Function pointers (direct function calls can be used instead)
  // Function pointer to update missile position

  void (*update)(struct Missile *missile); // stores which function moves the missile

  // Function pointer to arm or disarm missile
  void (*arm)(struct Missile *missile); // stores which function arms the missile

} Missile; // The nickname for this struct

// Function to arm or disarm a missile (toggles the armed status)
void armMissile(struct Missile *missile) // takes a pointer to the missile to change
{
  if (missile->armed) // checks if the missile is currently armed
    missile->armed = false; // Disarms the missile
  else
    missile->armed = true; // arms the missile
}

// Function to update missile position by doing one step across and two steps up
void updateMissile(struct Missile *missile) // takes a pointer to the missile to move
{
  missile->coordinates.x += 1; // moves 1 square across
  missile->coordinates.y += 2; // moves 2 squares up
}

// Function to print coordinates
void printCoordinates(Coordinates c) // takes a copy of a position to print
{
  printf("X: %d, Y: %d\n", c.x, c.y); // shows the value of x and y, then starts a new line
}

// Throws away anything leftin the input after scanf such as the enter key.
// Without this, leftover characters would be read by the next input, I recieved a constant loop of asking for input without this function.
void clearInput(void)  // void means that this function takes no arguements
{
  int c; // holds one of the characters
  while ((c = getchar()) != '\n' && c != EOF) // read characters until enter or end of input
  ; // empty body as we only want to discard the characters
}

// Checks whether the missiles current position hits the target.
bool checkHit(Target *target, Missile *missile) // returns true for a hit and false for a miss
{
  int dx = abs(missile->coordinates.x - target->coordinates.x); // how far apart they are across the way
  int dy = abs(missile->coordinates.y - target->coordinates.y); // how far apart they are up or down

  // explosive warhead: only hit if it hits the exact square
  if (missile->payload == EXPLOSIVE)
  return dx == 0 && dy == 0;

  return dx <= 1 && dy <= 1; // hit if both distances are 1 or less, meaning it either was a direct hit or within a 3x3 area.
}

// Checks whether the missile is still inside the grid
bool isViable(Missile *missile)
{
  return missile->coordinates.x < GRID_SIZE && // x is still inside the grid or y is still inside the grid.
   missile->coordinates.y < GRID_SIZE;
}

// Shows the warhead menu and returns the players selected option
// this will loop until the player enters either 1 or 2.
WarHead selectWarhead()
{
  int choice = 0; // the number the player types, either one or two.

  while(choice != 1 && choice != 2)
  {
    printf("\n--- MISSILE DEFENCE ---\n");
    printf("1. Explosive Warhead (hits 1 square)\n");
    printf("2. Nuclear warhead (hits 3x3 area)\n");
    printf("Choose a warhead: ");

    // scanf only returns 1 if it read a number successfully
    if (scanf("%d", &choice) != 1) // reads a whole number and shoots it into choice.
      choice = 0;

    clearInput();
  }

  if (choice == 1) // the player chose option 1 else it must be option 2.
    return EXPLOSIVE;

  return NUCLEAR;

}

// ask for the launch code. The player gets 3 attempts max
// returns true if they typed the right code, false if they ran out of attempts.
bool checkLaunchCode()
{
  char code[32]; //  creates room for 31 characters plus the end of string marker.

  for (int attempt = 1; attempt <= 3; attempt++) // tries 3 times if player enters an incorrect launch code.
  {
    printf("Enter launch code %d of 3: ", attempt);

    scanf("%31s", code); // Read a string of 31 characters
    clearInput();

    if (strcmp(code, "DEFCON1") == 0) // compare what was typed with the correct code
      return true;

    printf("Incorrect Code.\n");
  }

  return false;
}

// asks the player for the enemy position and stores it in the target
// This will keep looping and asking until both numbers entered are inside the grid
void acquireTarget(Target *target) // takes a pointer so we can fill in the target
{
  int x = -1; // initialize the int but give it an invalid variable so the loop runs
  int y = -1;

  while (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) // loop while x and y are off the grid
  {
    printf("\nEnter target coordinates (0 to %d)\n", GRID_SIZE - 1); // Prints message and shows the allowed range
    printf("X Y: ");

    // scanf returns 2 only if it read two numbers successfully.
    if (scanf("%d %d", &x, &y) != 2) // Tries to read two whole numbers
    {
      x = -1; // reset x to invalid
      y = -1; // reset y to invalid
    }

    clearInput();

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) // is the position off the grid?
    {
      printf("Invalid position, try again.\n"); // tell the player the position is invalid and loop
    }
  }

  target->coordinates.x = x; // store the valid x in the target
  target->coordinates.y = y; // store the valud y in the target

  printf("Target locked at ");
  printCoordinates(target->coordinates); // prints the chosen coordinates after the message above
}

// plays one full round
void playRound(void)
{
  Target *target = (Target *)malloc(sizeof(Target)); // asks the computer for memory for the target
  Missile *missile = (Missile *)malloc(sizeof(Missile)); // asks the computer for memory of the missile

  missile->arm = armMissile; // points "arm" at the armMissile function
  missile->update = updateMissile; // points "update" at the updateMissile function
  missile->armed = false; // malloc tends to leave junk in the memory, so start it disarmed.

  missile->payload = selectWarhead(); // run the function that lets the player choose the warhead

  acquireTarget(target); // runs the function that letsd the player enter the target position.

  if (!checkLaunchCode()) // aborts the round if the player fails the launch code 3 times.
  {
    printf("Too many failed attempts: Launch aborted.\n");
    free(target); // frees the memory for target
    free(missile); // frees the memory for the missile
    return; // ends the round early
  }

  missile->arm(missile); // call the function through the pointer
  printf("Missile is Armed\n"); 

  missile->target = *target; // copies the targets data into the missile
  missile->coordinates.x = 0; // start a x = 0
  missile->coordinates.y = 0; // start at y = 0

  printf("Missile launched from ");
  printCoordinates(missile->coordinates); /// print the starting position

  // the in flight loop
  while(true)
  {
    if (checkHit(&missile->target, missile)) // has the missile hit the target?
    {
      printf("Target destroyed!\n");
      break; // leave the loop
    }

    if (!isViable(missile)) // has the missile left the grid
    {
      missile->arm(missile); // disarm it
      printf("Missile left the grid and was deactivated. Target missed.\n");
      break; // leave the loop
    }

    missile->update(missile); // move the missile one step towards in its fixed path
    printf("Missile moved to "); // announce the new position of the missile
    printCoordinates(missile->coordinates);
  }

  free(target); // frees the targets memory
  free(missile); // frees the missiles memory
}

// main body of the game, mainly allows the players to keep playing until they select nos
int main()
{
  char answer[8]; // holds the players y/n reply

  do // this always runs atleast once, which is what we need here as if the game was launched, it needs to run atleast once.
  {
    playRound(); // executes all code inside the playRound function

    printf("\nPlay again? (y/n)");

    // (answer) A character array buffer where the string is stored (Sizeof) is the size of the buffer in bytes and makessyre fgets doesnt read more than the buffer contains
    // (stdin) is the standard input stream (keyboard)
    if (fgets(answer, sizeof(answer), stdin) == NULL) // read the players reply as a line of text
    {
      break; // no input so leave the loop
    }
  } while (answer[0] == 'y' || answer[0] == 'Y'); // repeat again if the player answered y or Y

  printf("Game over.\n");  
  return 0;
}