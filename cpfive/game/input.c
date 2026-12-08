/*
 * COMP 2659 - Checkpoint 5
 * Game keyboard input interface.
 */

#include "input.h"
#include "ikbd.h"

/*
 * Purpose: Checks whether keyboard input exists.
 */
int has_input(void)
{
    return keyboard_pending();
}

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
 * Purpose: Retrieves the next game input.
 */
char get_input(void)
{
    return translate_scancode(read_scancode());
}
