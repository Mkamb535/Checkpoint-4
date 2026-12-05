/*
 * File:        psg.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Provides low-level control of the Atari ST YM2149 Programmable Sound Generator.
 */

#include <osbind.h>
#include "psg.h"

#define PSG_SELECT_ADDRESS 0xFF8800UL
#define PSG_WRITE_ADDRESS  0xFF8802UL

#define PSG_NOISE          6
#define PSG_MIXER          7
#define PSG_VOLUME_A       8
#define PSG_ENV_FINE       11
#define PSG_ENV_COARSE     12
#define PSG_ENV_SHAPE      13

#define MAX_PSG_REGISTER   15
#define MAX_TONE           4095
#define MAX_NOISE          31
#define MAX_VOLUME         31
#define MAX_ENV_SHAPE      15

static volatile UINT8 * const psg_select =
    (volatile UINT8 *)PSG_SELECT_ADDRESS;

static volatile UINT8 * const psg_write =
    (volatile UINT8 *)PSG_WRITE_ADDRESS;


/*
 * Purpose: Reads the value of a PSG register.
 * Returns: TRUE on success, FALSE for invalid input.
 */
BOOL read_psg(UINT8 reg, UINT8 *value)
{
    long old_ssp;

    if (reg > MAX_PSG_REGISTER || value == 0)
        return FALSE;

    old_ssp = Super(0L);

    *psg_select = reg;
    *value = *psg_select;

    Super(old_ssp);

    return TRUE;
}


/*
 * Purpose: Writes a byte to a PSG register.
 */
void write_psg(UINT8 reg, UINT8 val)
{
    long old_ssp;

    if (reg > MAX_PSG_REGISTER)
        return;

    old_ssp = Super(0L);

    *psg_select = reg;
    *psg_write = val;

    Super(old_ssp);
}


/*
 * Purpose: Sets the 12-bit tone period of a channel.
 */
void set_tone(UINT8 channel, UINT16 tuning)
{
    UINT8 reg;

    if (channel > CHANNEL_C || tuning > MAX_TONE)
        return;

    reg = channel * 2;

    write_psg(reg, (UINT8)(tuning & 0xFF));
    write_psg(reg + 1, (UINT8)((tuning >> 8) & 0x0F));
}


/*
 * Purpose: Sets channel volume or envelope mode.
 */
void set_volume(UINT8 channel, UINT8 volume)
{
    if (channel > CHANNEL_C || volume > MAX_VOLUME)
        return;

    write_psg(PSG_VOLUME_A + channel, volume);
}


/*
 * Purpose: Enables or disables tone and noise
 *          for the specified channel.
 */
void enable_channel(UINT8 channel, UINT8 tone_on,
                    UINT8 noise_on)
{
    UINT8 mixer;
    UINT8 tone_mask;
    UINT8 noise_mask;

    if (channel > CHANNEL_C ||
        tone_on > 1 || noise_on > 1)
        return;

    if (!read_psg(PSG_MIXER, &mixer))
        return;

    tone_mask = (UINT8)(1 << channel);
    noise_mask = (UINT8)(1 << (channel + 3));

    if (tone_on)
        mixer &= (UINT8)~tone_mask;
    else
        mixer |= tone_mask;

    if (noise_on)
        mixer &= (UINT8)~noise_mask;
    else
        mixer |= noise_mask;

    write_psg(PSG_MIXER, mixer);
}


/*
 * Purpose: Sets the 5-bit noise tuning value.
 */
void set_noise(UINT8 tuning)
{
    if (tuning > MAX_NOISE)
        return;

    write_psg(PSG_NOISE, tuning);
}


/*
 * Purpose: Configures envelope shape and sustain.
 */
void set_envelope(UINT8 shape, UINT16 sustain)
{
    if (shape > MAX_ENV_SHAPE)
        return;

    write_psg(PSG_ENV_FINE, (UINT8)(sustain & 0xFF));
    write_psg(PSG_ENV_COARSE, (UINT8)(sustain >> 8));
    write_psg(PSG_ENV_SHAPE, shape);
}


/*
 * Purpose: Silences all three PSG channels.
 */
void stop_sound(void)
{
    UINT8 mixer;

    set_volume(CHANNEL_A, 0);
    set_volume(CHANNEL_B, 0);
    set_volume(CHANNEL_C, 0);

    if (read_psg(PSG_MIXER, &mixer))
        write_psg(PSG_MIXER, (UINT8)(mixer | 0x3F));
}