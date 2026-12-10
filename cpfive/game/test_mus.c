/*
 * File:        test_mus.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Tests continuous background music playback.
 */

#include <stdio.h>
#include "music.h"
#include "psg.h"
#include "vbl.h"
#include "ikbd.h"

/*
 * Updates the music on every vertical blank interrupt.
 */
static void music_vbl_handler(void)
{
    update_music(1UL);
}

/*
 * Waits for a key using the custom keyboard driver.
 */
static void wait_for_key(void)
{
    while (!keyboard_pending())
        ;

    read_scancode();
}

/*
 * Plays the melody until a key is pressed.
 */
static void test_playback(void)
{
    start_music();

    set_vbl_handler(music_vbl_handler);

    wait_for_key();

    set_vbl_handler(0);

    stop_music();
}

int main(void)
{
    stop_sound();

    printf("Music playback test\n");
    printf("Listen for a repeating melody.\n");
    printf("Press any key to stop.\n");

    install_ikbd();
    install_vbl();

    test_playback();

    uninstall_ikbd();
    uninstall_vbl();

    printf("\nPress any key to restart music.\n");

    install_ikbd();
    install_vbl();

    wait_for_key();
    test_playback();

    stop_sound();

    uninstall_ikbd();
    uninstall_vbl();

    printf("\nMusic test complete.\n");

    return 0;
}
