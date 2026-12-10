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
 * Function: enable_effects
 * Purpose:  Enables or disables the game's sound effects
 * Inputs:   BOOL enabled - TRUE -> enables the effects
 *                        - FALSE -> disables the effects
 */
void enable_effects(BOOL enabled)
{
    effects_enabled = enabled;

    if (!enabled)
        stop_effects();
}

/*
 * Function: play_short_effect
 * Purpose:  Plays a short, high pitched shooting sound
 * Details:  The function first checks if the sound effects is
 *           enabled or not. Then it sets channel C's volume to
 *           0, to stop any effects that would be previously 
 *           playing. Then it calls set_tone, passing SHOOT_TONE
 *           into channel C, then it enables the channel to
 *           enable the tone and disable noise generation. Then
 *           the function configures the envelope so that the sound
 *           effect fades out, due to the shape of the envelope. It
 *           then sets the volume register, allowing the envelope to 
 *           control the channel's volume automatically.
 * Inputs:   Void
 * Outputs:  Void
 */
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

/*
 * Function: play_explosion_effect
 * Purpose:  Plays a fading explosion using PSG noise.
 * Details:  The function first checks if the sound effects is
 *           enabled or not. Then it sets channel C's volume to
 *           0, to stop any effects that would be previously 
 *           playing. Then it calls set_noise with the EXPLOSION_NOISE
 *           to configure the psg noise. After that enable channel is 
 *           called to disable tone generation, then the envelope happens
 *           to give the effect its shape, and lastly set_volume sets 
 *           the volume register to 16 to allow the envelope to 
 *           automatically control the volume of the effect.
 * Inputs:   Void
 * Outputs:  Void
 */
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

/*
 * Function: play_game_over_effect
 * Purpose:  Plays a longer, low-pitched game-over sound. (Game over sound)
 * Details:  This function basically follows the same steps as 
 *           the previous functions where first it checks if the
 *           effects are enabled or not, after that it sets the volume
 *           to 0 to stop any prevous sound effects that were playing
 *           in channel C. Then the tone is set with GAME_OVER_TONE,
 *           and the channel is enabled for tone generation. AFter 
 *           that the envelope is set to give the effect its shape,
 *           and then the volume is set with the ENVELOPE_VOLUME, 
 *           so that the envelope shape can control the volume of the
 *           effect automatically.
 * Inputs:   Void
 * Outputs:  Void
 */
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

/*
 * Function: stop_effects
 * Purpose:  Stops any currently playing sound effects
 * Inputs:   Void
 * Outputs:  void
 */
void stop_effects(void)
{
    effect_ticks = 0;

    set_volume(CHANNEL_C, 0);
    enable_channel(CHANNEL_C, 0, 0);
}

/*
 * Function: update_effects
 * Purpose:  Updates the sound effect priority timer every VBL.
 * Inputs:   Void
 * Outputs:  void
 */
void update_effects(void)
{
    if (effect_ticks > 0)
        effect_ticks--;
}
