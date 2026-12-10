/*
 * File:        music.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Plays a looping background melody
 *          using PSG channel A.
 */

#include "music.h"
#include "psg.h"

#define MUSIC_VOLUME 8

#define NOTE_C4 478
#define NOTE_D4 426
#define NOTE_E4 379
#define NOTE_F4 358
#define NOTE_G4 319
#define NOTE_A4 284
#define NOTE_B4 253
#define NOTE_C5 239
#define NOTE_E5 190
#define NOTE_G5 159

#define SHORT_NOTE  8
#define MEDIUM_NOTE 16
#define LONG_NOTE   24

typedef struct {
    UINT16 tuning;
    UINT16 duration;
} Note;

static const Note melody[] = {
    {NOTE_C4, SHORT_NOTE},
    {NOTE_E4, SHORT_NOTE},
    {NOTE_G4, SHORT_NOTE},
    {NOTE_C5, MEDIUM_NOTE},

    {NOTE_G4, SHORT_NOTE},
    {NOTE_E4, SHORT_NOTE},
    {NOTE_D4, SHORT_NOTE},
    {NOTE_G4, MEDIUM_NOTE},

    {NOTE_A4, SHORT_NOTE},
    {NOTE_C5, SHORT_NOTE},
    {NOTE_E5, SHORT_NOTE},
    {NOTE_G5, MEDIUM_NOTE},

    {NOTE_E5, SHORT_NOTE},
    {NOTE_C5, SHORT_NOTE},
    {NOTE_G4, SHORT_NOTE},
    {NOTE_C4, LONG_NOTE}
};

#define NOTE_COUNT (sizeof(melody) / sizeof(melody[0]))
#define MELODY_TICKS 168UL

static UINT16 current_note = 0;
static UINT32 elapsed_ticks = 0;
static BOOL playing = FALSE;

/*
 * Function: play_note
 * Purpose:  Loads the current note into the PSG.
 * Inputs:   Void
 * Outputs:  void
 */
static void play_note(void)
{
    set_tone(CHANNEL_A, melody[current_note].tuning);
}

/*
 * Function: start_music
 * Purpose:  Starts the melody from its first note.
 * Inputs:   Void
 * Outputs:  void
 */
void start_music(void)
{
    current_note = 0;
    elapsed_ticks = 0;
    playing = TRUE;

    play_note();

    enable_channel(CHANNEL_A, 1, 0);
    set_volume(CHANNEL_A, MUSIC_VOLUME);
}

/*
 * Function: update_music
 * Purpose:  Advances the melody according to elapsed VBL ticks.
 * Details:  It also handles multiple elapsed notes when necessary.
 * Inputs:   Void
 * Outputs:  void
 */
void update_music(UINT32 time_elapsed)
{
    BOOL changed = FALSE;

    if (!playing)
        return;

    elapsed_ticks += time_elapsed % MELODY_TICKS;

    while (elapsed_ticks >= melody[current_note].duration) {
        elapsed_ticks -= melody[current_note].duration;

        current_note++;

        if (current_note >= NOTE_COUNT)
            current_note = 0;

        changed = TRUE;
    }

    if (changed)
        play_note();
}

/*
 * Function: stop_music
 * Purpose:  Stops music without interrupting sound effects.
 * Inputs:   Void
 * Outputs:  void
 */
void stop_music(void)
{
    playing = FALSE;

    set_volume(CHANNEL_A, 0);
    enable_channel(CHANNEL_A, 0, 0);
}