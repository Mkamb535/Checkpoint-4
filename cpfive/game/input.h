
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

/*
 * File:        input.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Provides a game-independent interface
 *              for keyboard and mouse input.
 */

#ifndef INPUT_H
#define INPUT_H

#include "ikbd.h"

/* Checks whether keyboard input is available. */
int has_input(void);

/* Returns the next keyboard character. */
char get_input(void);

/* Checks whether a specified key is held down. */
BOOL input_key_down(UINT8 scancode);

/* Retrieves the current mouse position and buttons. */
void input_get_mouse(MouseState *mouse);

#endif
