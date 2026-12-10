/*
 * File:        input.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Game keyboard input interface.
 *
 */
#include "input.h"
#include "ikbd.h"

/*
 * Function: has_input
 * Purpose:  Checks whether keyboard input is pending.
 * Input:    Void - no inputs
 * Output:   int -> 1 - Keyboard input is available
 *               -> 0 - No keyboard input is availabe
 */
int has_input(void)
{
    return keyboard_pending();
}

/*
 * Function: translate_scancode
 * Purpose:  Converts a hardware scan code into
 *           a character recognized by the game.
 * Details:  The function retrieves a scancode from 
 *           its parameters, and uses a switch statement
 *           to compare that scancode against predefined 
 *           keyboard constants. If any scancode matchs
 *           the corresponding ASCII value is returned.
 * Input:    UINT8 code - the scancode that needs to 
 *                        translated
 * Output:   char - ASCII character
 */
/*
 * Purpose: Converts a hardware scan code into
 *          a character recognized by the game.
 */
static char translate_scancode(UINT8 code)
{
    switch (code) {

        case KEY_ESC:
            return 27;

        case KEY_1:
            return '1';

        case KEY_ENTER:
            return 13;

        case KEY_Q:
            return 'q';

        case KEY_A:
            return 'a';

        case KEY_D:
            return 'd';

        case KEY_S:
            return 's';

        case KEY_SPACE:
            return ' ';

        case KEY_P:
            return 'p';

        case KEY_R:
            return 'r';

        default:
            return 0;
    }
}

/*
 * Function: get_input
 * Purpose:  Retrieves the next game input.
 * Input:    Void - no inputs
 * Output:   Void
 */
char get_input(void)
{
    return translate_scancode(read_scancode());
}
