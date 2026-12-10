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
static char translate_scancode(UINT8 code)
{
    static const char number_row[] = "1234567890-=";
    static const char top_row[] = "qwertyuiop[]";
    static const char middle_row[] = "asdfghjkl;'`";
    static const char bottom_row[] = "zxcvbnm,./";

    if (code >= 0x02 && code <= 0x0D)
        return number_row[code - 0x02];

    if (code >= 0x10 && code <= 0x1B)
        return top_row[code - 0x10];

    if (code >= 0x1E && code <= 0x29)
        return middle_row[code - 0x1E];

    if (code >= 0x2C && code <= 0x35)
        return bottom_row[code - 0x2C];

    switch (code) {
        case 0x01: return 27;
        case 0x0E: return 8;
        case 0x0F: return 9;
        case 0x1C: return 13;
        case 0x2B: return '\\';
        case 0x39: return ' ';
        case 0x53: return 127;
        default:   return 0;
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

/*
 * Function: input_key_down
 * Outputs:  BOOL -> TRUE if the specified key is held down.
 *                -> FALSE otherwise
 */
BOOL input_key_down(UINT8 scancode)
{
    return key_is_down(scancode);
}

/*
 * Function: input_get_mouse
 * Purpose:  Retrieves the current mouse coordinates
 *           and mouse button state.
 */
void input_get_mouse(MouseState *mouse)
{
    get_mouse_state(mouse);
}
