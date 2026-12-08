/*
 * File:        effects.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Generates game sound effects using
 *          PSG channel C and the envelope generator.
 */

#include "effects.h"
#include "psg.h"

#define ENVELOPE_VOLUME 16
#define DECAY_ENVELOPE  9

#define SHOOT_TONE      90
#define SHOOT_DURATION  700

#define EXPLOSION_NOISE    15
#define EXPLOSION_DURATION 3500

#define GAME_OVER_TONE     850
#define GAME_OVER_DURATION 7000

static BOOL effects_enabled = FALSE;

#define EXPLOSION_TICKS 35
#define GAME_OVER_TICKS 70

static int effect_ticks = 0;

/*
 * Enables or disables game sound effects.
 * Disabling effects also silences channel C.
 */
void enable_effects(BOOL enabled)
{
    effects_enabled = enabled;

    if (!enabled)
        stop_effects();
}

/* Plays a shooting sound if no priority effect is active. */
void play_shoot_effect(void)
{
    if (!effects_enabled || effect_ticks > 0)
        return;

    set_volume(CHANNEL_C, 0);

    set_tone(CHANNEL_C, SHOOT_TONE);
    enable_channel(CHANNEL_C, 1, 0);

    set_envelope(DECAY_ENVELOPE, SHOOT_DURATION);
    set_volume(CHANNEL_C, ENVELOPE_VOLUME);
}

/* Plays a fading explosion using PSG noise. */
void play_explosion_effect(void)
{
    if (!effects_enabled)
        return;

    if (effect_ticks > EXPLOSION_TICKS)
        return;

    effect_ticks = EXPLOSION_TICKS;

    set_volume(CHANNEL_C, 0);

    set_noise(EXPLOSION_NOISE);
    enable_channel(CHANNEL_C, 0, 1);

    set_envelope(DECAY_ENVELOPE, EXPLOSION_DURATION);
    set_volume(CHANNEL_C, ENVELOPE_VOLUME);
}

/* Plays a high-priority game-over sound. */
void play_game_over_effect(void)
{
    if (!effects_enabled)
        return;

    effect_ticks = GAME_OVER_TICKS;

    set_volume(CHANNEL_C, 0);

    set_tone(CHANNEL_C, GAME_OVER_TONE);
    enable_channel(CHANNEL_C, 1, 0);

    set_envelope(DECAY_ENVELOPE, GAME_OVER_DURATION);
    set_volume(CHANNEL_C, ENVELOPE_VOLUME);
}

/* Silences effects and resets the priority timer. */
void stop_effects(void)
{
    effect_ticks = 0;

    set_volume(CHANNEL_C, 0);
    enable_channel(CHANNEL_C, 0, 0);
}

/* Updates the sound effect priority timer every VBL. */
void update_effects(void)
{
    if (effect_ticks > 0)
        effect_ticks--;
}
