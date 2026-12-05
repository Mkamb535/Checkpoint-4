/*
 * File:        score.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the Score structure used to store the player's current score and its display
 *              position and dimensions.
 *              Declares functions for initializing the score, adding points, and formatting the
 *              score as text for display.
 */
#ifndef SCORE_H
#define SCORE_H

#include "types.h"

typedef struct {
    int x, y;           /* top-left pixel position of the text          */
    int width, height;  /* constant size of the text area in pixels     */
    UINT32 value;       /* current score                                */
} Score;

/* Sets the score to zero at its fixed screen position. */
void init_score(Score *score);

/* Adds points to the score. */
void add_points(Score *score, UINT16 points);

/* Writes "SCORE: <value>" into buffer as a C string.
   buffer must hold at least 18 characters. */
void format_score_text(const Score *score, char *buffer);

#endif
