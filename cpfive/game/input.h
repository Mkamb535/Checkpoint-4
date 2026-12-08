
/*
 * File:        input.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Declares the keyboard input functions used to detect and read user input.
 *              Provides a reusable interface between application code and operating-system eyboard input routines.
 *
 * Notes:       This module is game-independent. Operating-system calls are handled in input.c, not in the game module.
 */

#ifndef INPUT_H
#define INPUT_H

/* Returns 1 if keyboard input is available, 0 otherwise. */
int has_input(void);

/* Reads and returns the next keyboard character. */
char get_input(void);

#endif
