/*
 * File:        test_mus.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Tests continuous background music playback.
 */

#include <stdio.h>
#include <osbind.h>
#include "music.h"
#include "psg.h"

#define VBL_CLOCK_ADDRESS 0x462UL

/* Reads the system's 70 Hz VBL clock. */
static UINT32 get_time(void)
{
    long old_ssp;
    UINT32 time;

    old_ssp = Super(0L);

    time = *(volatile UINT32 *)VBL_CLOCK_ADDRESS;

    Super(old_ssp);

    return time;
}

/* Plays the melody until a key is pressed. */
static void test_playback(void)
{
    UINT32 previous;
    UINT32 current;

    start_music();

    previous = get_time();

    while (!Cconis()) {
        current = get_time();

        if (current != previous) {
            update_music(current - previous);
            previous = current;
        }
    }

    Cnecin();
    stop_music();
}

int main(void)
{
    stop_sound();

    printf("Music playback test\n");
    printf("Listen for a repeating melody.\n");
    printf("Press any key to stop.\n");

    test_playback();

    printf("\nPress any key to restart music.\n");
    Cnecin();

    test_playback();

    stop_sound();

    printf("\nMusic test complete.\n");

    return 0;
}