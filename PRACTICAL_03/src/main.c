#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

// Main entry point for the game
int main()
{
  // Create a new Target
  Target *target = (Target *)malloc(sizeof(Target));

  // Set Enemy Position / Target coordinates
  target->coordinates.x = 2;
  target->coordinates.y = 2;

  // Print Target Coordinates
  printf("Print Target Coordinates\n");
  printCoordinates(target->coordinates);

  // Create a new Missile
  Missile *missile = (Missile *)malloc(sizeof(Missile));

  // Set Missile Payload
  missile->payload = NUCLEAR;
  missile->arm = armMissile;
  missile->update = updateMissile;

  // Set Missile Armed Status
  missile->arm(missile);

  // Print Missile Armed Status
  if (missile->armed)
    printf("Missile is Armed\n");
  else
    printf("Missile is NOT Armed\n");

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
