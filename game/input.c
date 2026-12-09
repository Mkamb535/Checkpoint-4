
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
 * Function: has_input
 * Purpose:  Checks whether keyboard input is pending.
 * Details:  The function Cconis() to check if any keyboard input is waiting in the console
 *           buffer, if it is available, the function returns a 1, otherwise if not input
 *           is available the function returns a 0.
 * Input:    Void - no inputs
 * Output:   int -> 1 - Keyboard input is available
 *               -> 0 - No keyboard input is availabe
 * Notes:    Does not consume the pending character.
 */
int has_input(void)
{
    return Cconis() != 0;
}

/*
 * Function: get_input
 * Purpose:  Reads the next keyboard character.
 * Details:  The function uses Cnecin() to retrieve the character from the input buffer,
 *           it then uses a typecast (char) to retain only the character portion of the
 *           input. This is because Cnecin() returns a long int which also contains
 *           keyboard information, that isn't really needed for this function.
 * Input:    Void - no inputs
 * Output:   char - the character retrieved from the keyboard
 * Notes:    Uses Cnecin() to read without echoing. May block if no input is available.
 */
char get_input(void)
{
    return (char)Cnecin();
}
