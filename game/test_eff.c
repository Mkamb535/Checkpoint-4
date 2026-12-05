/*
 * File:        test_eff.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Independently tests each sound effect.
 */

#include <stdio.h>
#include <osbind.h>
#include "effects.h"
#include "psg.h"

/* Displays the available test commands. */
static void show_options(void)
{
    printf("\nSound Effects Test\n\n");
    printf("1 - Shooting sound\n");
    printf("2 - Explosion sound\n");
    printf("3 - Game-over sound\n");
    printf("4 - Stop effects\n");
    printf("Q - Quit\n\n");
}

/* Plays the selected sound effect. */
static void handle_key(char key)
{
    switch (key) {
        case '1':
            printf("Shooting sound\n");
            play_shoot_effect();
            break;

        case '2':
            printf("Explosion sound\n");
            play_explosion_effect();
            break;

        case '3':
            printf("Game-over sound\n");
            play_game_over_effect();
            break;

        case '4':
            printf("Effects stopped\n");
            stop_effects();
            break;
    }
}

int main(void)
{
    char key;

    stop_sound();
    enable_effects(TRUE);

    show_options();

    do {
        key = (char)Cnecin();
        handle_key(key);

    } while (key != 'q' && key != 'Q');

    enable_effects(FALSE);
    stop_sound();

    return 0;
}