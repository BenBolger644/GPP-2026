#ifndef SCORE_H
#define SCORE_H

#include <raylib.h>
#include "command.h"

// Score
typedef struct
{
    int points;
} Score;

// set score to its starting state
void InitScore(Score *score);

// React to this frames command
void UpdateScore(Score *score, Command command);

// Draw the score on screen
void DrawScore(const Score *score);

#endif // SCORE_H