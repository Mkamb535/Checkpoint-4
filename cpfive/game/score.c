/*
 * File:        score.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements the scoring functions for the shooter game. Initializes the score, adds points 
 *              earned during gameplay, and converts the numerical score into text for display on the screen.
 *
 *              The score is stored as an unsigned 32-bit integer. The text formatting
 *              function produces a null-terminated C string.
 */
#include "score.h"
#include "consts.h"

/*
 * Purpose: Initializes the score to zero and sets its fixed screen position and dimensions.
 * Input: score - pointer to the score structure.
 * Output: Updates the score structure.
 */
void init_score(Score *score)
{
    score->x      = SCORE_X;
    score->y      = SCORE_Y;
    score->width  = SCORE_WIDTH;
    score->height = SCORE_HEIGHT;
    score->value  = 0;
}

/*
 * Purpose: Adds points to the current score.
 * Input: score - pointer to the score structure; points - number of points to add.
 * Output: Updates the score value.
 */
void add_points(Score *score, UINT16 points)
{
    score->value += points;
}

/*
 * Purpose: Converts the numerical score into a string formatted as "SCORE: <value>".
 * Input: score - pointer to the score structure; buffer - destination character array.
 * Output: Writes a null-terminated string to buffer.
 * Notes: Buffer must hold at least 18 characters.
 */
void format_score_text(const Score *score, char *buffer)
{
    const char *label = "SCORE: ";
    char digits[11];
    int count = 0;
    UINT32 value = score->value;

    do {
        digits[count++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value > 0);

    while (*label != '\0') {
        *buffer++ = *label++;
    }
    while (count > 0) {
        *buffer++ = digits[--count];
    }
    *buffer = '\0';
}
