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
 * Function: init_score
 * Purpose:  Initializes the score to zero and sets its fixed screen position and dimensions.
 * Details:  This function initializes the score structure, by assigning default values to
 *           the variables of the score structure. This is done using the "->" operator with
 *           the score structure pointer given through the function's parameters.
 * Input:    Score *score - pointer to the score structure
 * Output:   Void - Updates the score structure through the score structure pointer.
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
 * Function: add_points
 * Purpose:  Adds points to the current score.
 * Details:  The function accesses the value variable of the Score structure through
 *           the pointer, it then adds the points to the value variable, updating it 
 *           as the main goal.
 * Input:    Score *score - pointer to the score structure
 *           UINT16 points - Unsigned 16 bit integer which represents the points to add to
 *                           the score structure's value variable.
 * Output:   Void - Updates the score structure through the score structure pointer.
 */
void add_points(Score *score, UINT16 points)
{
    score->value += points;
}

/*
 * Function: format_score_text
 * Purpose:  Converts the numerical score into a string formatted as "SCORE: <value>".
 * Details:  The function first initializes a pointer to the label "SCORE: ", creates
 *           a temporary array which would hold the digits of the points that the 
 *           player has. Then the function extracts each digit of the points, and converts
 *           them into their ASCII value, after which they are stored into the array. The
 *           digits are initially stored in reverse order. First the function stores the 
 *           contents of the label pointer into the buffer pointer in a loop, and then 
 *           stores the digits in their right order, using a loop that loops from count
 *           to 0. After that the buffer pointer points to a complete string, which contains
 *           "SCORE: <value>".
 * Input:    const Score *score - pointer to the score structure, with const so 
 *                                nothing can be modified
 *           char *buffer - Pointer which holds the formatted score string
 * Output:   Void -  Writes a null-terminated string to buffer.
 * Notes:    Buffer must hold at least 18 characters.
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
