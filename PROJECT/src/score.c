#include "score.h"
#include "constants.h"

// Set score in its starting state
void InitScore(Score *score)
{
    score->points = 0;
}

void UpdateScore(Score *score, Command command)
{
    if (IsCommandActive(command, FIRE))
    {
        score->points += 1;
    }
}

// Draw the score on screen
void DrawScore(const Score *score)
{
    DrawText(TextFormat("Score: %d", score->points), 10, 130, DEFAULT_FONT_SIZE, DARKGRAY);
}