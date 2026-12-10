/*
 * File:        test_ikb.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Keyboard and mouse interrupt test driver.
 */

#include <stdio.h>
#include "ikbd.h"

int main(void)
{
    MouseState mouse;
    MouseState previous;

    UINT8 code;
    BOOL running = TRUE;

    printf("IKBD interrupt test\n");
    printf("Press keys and move the mouse.\n");
    printf("Press ESC to exit.\n");

    install_ikbd();

    get_mouse_state(&previous);

    while (running) {

        if (keyboard_pending()) {

            code = read_scancode();

            printf("Key: %02x\n", (unsigned int)code);

            if (code == KEY_ESC)
                running = FALSE;
        }

        get_mouse_state(&mouse);

        if (mouse.x != previous.x ||
            mouse.y != previous.y ||
            mouse.buttons != previous.buttons) {

            printf("Mouse: X=%d Y=%d L=%d R=%d\n",
                   mouse.x,
                   mouse.y,
                   (mouse.buttons & MOUSE_LEFT) != 0,
                   (mouse.buttons & MOUSE_RIGHT) != 0);

            previous = mouse;
        }
    }

    uninstall_ikbd();

    printf("IKBD test completed.\n");

    return 0;
}
