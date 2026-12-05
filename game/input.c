
/*
 * File:        input.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements reusable keyboard input unctions for Atari ST applications.
 *              Wraps TOS operating-system calls to detect and read keyboard input without
 *              exposing hardware-specific operations to the application.
 *
 * Notes:       This module is game-independent. Only keyboard input is supported.
 */

#include <osbind.h>
#include "input.h"

/*
 * Purpose: Checks whether keyboard input is pending.
 * Input: None.
 * Returns: 1 if input is available, 0 otherwise.
 * Notes: Does not consume the pending character.
 */
int has_input(void)
{
    return Cconis() != 0;
}

/*
 * Purpose: Reads the next keyboard character.
 * Input: None.
 * Returns: The next character from the keyboard.
 * Notes: Uses Cnecin() to read without echoing. May block if no input is available.
 */
char get_input(void)
{
    return (char)Cnecin();
}
