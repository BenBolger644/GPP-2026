#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define GRID_SIZE 10

// Define Position xy struct
typedef struct Position
{
  int x;
  int y;
} Coordinates;

// Define WarHead enum type
typedef enum
{
  EXPLOSIVE,
  NUCLEAR
} WarHead;

// Define Enemy struct type with Coordinates
typedef struct Enemy
{
  Coordinates coordinates;
} Target;

// Define Missile struct type with WarHead, Coordinates, Target, and armed status
typedef struct Missile
{
  WarHead payload;
  Coordinates coordinates;
  Target target;

  bool armed;

  // ADVANCED: Function pointers (direct function calls can be used instead)
  // Function pointer to update missile position

  void (*update)(struct Missile *missile);

  // Function pointer to arm or disarm missile
  void (*arm)(struct Missile *missile);

} Missile;

// Function to arm or disarm a missile
void armMissile(struct Missile *missile)
{
  if (missile->armed)
    missile->armed = false;
  else
    missile->armed = true;
}

// Function to update missile position
void updateMissile(struct Missile *missile)
{
  missile->coordinates.x += 1;
  missile->coordinates.y += 2;
}

// Function to print coordinates
void printCoordinates(Coordinates c)
{
  printf("X: %d, Y: %d\n", c.x, c.y);
}

bool checkHit(Target *target, Missile *missile)
{
  int dx = abs(missile->coordinates.x - target->coordinates.x);
  int dy = abs(missile->coordinates.y - target->coordinates.y);

  if (missile->payload == EXPLOSIVE)
  return dx == 0 && dy == 0;

  return dx <= 1 && dy <= 1;
}

bool isViable(Missile *missile)
{
  return missile->coordinates.x < GRID_SIZE &&
   missile->coordinates.y < GRID_SIZE;
}

WarHead selectWarhead()
{
  int choice = 0;

  while(choice != 1 && choice != 2)
  {
    printf("\n--- MISSILE DEFENCE ---\n");
    printf("1. Explosive Warhead (hits 1 square)\n");
    printf("2. Nnuclear waread (hits 3x3 area)\n");
    printf("Choose a warhead: ");

    if (scanf("%d", &choice) != 1)
    {
      while (getchar() != '\n')
      ;
      choice = 0;
    }
  }

  if (choice == 1)
    return EXPLOSIVE;

  return NUCLEAR;

}

// Throws away anything left in the input after the scanf such as the enter key
// The final "Press Enter" would be skipped without this
void clearInput()
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
  ;
}

// ask for the launch code. The player gets 3 attempts max
// returns true if they typed the right code, false if they ran out of attempts.
bool checkLaunchCode()
{
  char code[32];

  for (int attempt = 1; attempt <= 3; attempt++)
  {
    printf("Enter launch code %d of 3: ", attempt);

    scanf("%31s", code);
    clearInput();

    if (strcmp(code, "DEFCON1") == 0)
      return true;

    printf("Incorrect Code.\n");
  }

  return false;
}

void acquireTarget(Target *target)
{
  int x = -1;
  int y = -1;

  while (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE)
  {
    printf("\nEnter target coordinates (0 to %d)\n", GRID_SIZE - 1);
    printf("X Y: ");

    if (scanf("%d %d", &x, &y) != 2)
    {
      x = -1;
      y = -1;
    }

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE)
    {
      printf("Invalid position, try again.\n");
    }
  }

  target->coordinates.x = x;
  target->coordinates.y = y;

  printf("Target locked at ");
  printCoordinates(target->coordinates);
}

// Main entry point for the game
int main()
{
  // Create a new Target
  Target *target = (Target *)malloc(sizeof(Target));

  // Set Enemy Position / Target coordinates
  target->coordinates.x = 2;
  target->coordinates.y = 2;

  // Create a new Missile
  Missile *missile = (Missile *)malloc(sizeof(Missile));

  // Set Missile Payload
  missile->payload = selectWarhead();
  acquireTarget(target);
  missile->arm = armMissile;
  missile->update = updateMissile;

  // Set Missile Armed Status
  missile->arm(missile);

  // Print Missile Armed Status
if (checkLaunchCode())
{
  missile->arm(missile);
  printf("Missile is Armed\n");
}
else
{
  printf("Too many failed attempts. Launch aboreted.\n");
  free(target);
  free(missile);
  return 0;
}

  // Set Missile Target by dereferencing Target pointer
  missile->target = *target;

  // Set Initial Position
  missile->coordinates.x = 0;
  missile->coordinates.y = 0;

  // Print Position
  printf("Print Missile Position\n");
  printCoordinates(missile->coordinates);

  // Update Position
  while (true)
  {
    if (checkHit(&missile->target, missile))
    {
      printf("Target destroyed!\n");
      break;
    }

    if (!isViable(missile))
    {
      missile->arm(missile);
      printf("Missile left the grid and was deactivated. Target missed.\n");
      break;
    }

    missile->update(missile);
    printf("Missile moved to ");
    printCoordinates(missile->coordinates);
  }

  // Free Memory
  free(target);
  free(missile);

  // Pause
  printf("Press Enter to end game.\n");
  getchar();

  return 0;
}
