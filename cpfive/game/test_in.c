
/*
 * File:        test_in.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Tests the keyboard input module by checking for pending input and reading
 *              characters entered by the user.
 */

#include <stdio.h>
#include "input.h"
#include "ikbd.h"

/*
 * Purpose: Tests keyboard input by polling for pending characters and displaying them.
 * Returns: 0 when the user presses Q.
 */
int main(void)
{
    char key;
    int running = 1;

    printf("Keyboard Input Test\n");
    printf("Press keys to test input.\n");
    printf("Press Q to quit.\n\n");

    install_ikbd();
    
    while (running) {
        if (has_input()) {
            key = get_input();

            printf("Key received: %c\n", key);

            if (key == 'q' || key == 'Q') {
                running = 0;
            }
        }
    }

    uninstall_ikbd();
    
    printf("Input test completed.\n");

    return 0;
}
