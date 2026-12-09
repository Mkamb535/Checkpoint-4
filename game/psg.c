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

static volatile UINT8 *psg_select =
    (volatile UINT8 *)PSG_SELECT_ADDRESS;

static volatile UINT8 *psg_write =
    (volatile UINT8 *)PSG_WRITE_ADDRESS;

/*
 * Function: read_psg
 * Purpose:  Reads the value of a PSG register.
 * Details:  Handles input validation to see if the register
 *           number supplied is valid or not, also sees if the 
 *           value provided is also valid or not. It then 
 *           enters supervisor mode, and writes the register
 *           number to psg_select, and reads the contents in
 *           value. Then the execution mode is restored and 
 *           a TRUE is sent back to tell that the read was a 
 *           success.
 * Inputs:   UINT8 reg - register number to read
 *           UINT8 *value - pointer to the register value
 * Outputs:  BOOL -> TRUE - if the operation was successful
 *                -> FALSE - if the register number or pointer
 *                           is invalid.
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
 * Function: write_psg
 * Purpose:  Writes a byte to a PSG register.
 * Inputs:   UINT8 reg - register number to write
 *           UINT8 val - pointer to the register value
 * Outputs:  void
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
 * Function: set_tone
 * Purpose:  Sets the 12-bit tone period of a channel.
 * Inputs:   UINT8 channel - the channel to set
 *           UINT16 tuning - 12 bit tone period
 * Outputs:  void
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
 * Function: set_volume
 * Purpose:  Sets channel volume or envelope mode.
 * Inputs:   UINT8 channel - the channel in which this is going to happen
 *           UINT16 volume - volume register value
 * Outputs:  void
 */
void set_volume(UINT8 channel, UINT8 volume)
{
    if (channel > CHANNEL_C || volume > MAX_VOLUME)
        return;

    write_psg(PSG_VOLUME_A + channel, volume);
}


/*
 * Function: enable_channel
 * Purpose:  Enables or disables tone and noise
 *           for the specified channel.
 * Inputs:   UINT8 channel - the channel to enable
 *           UINT8 tone_on - tone enabler 
 *           UINT8 noise_on - noise enabler
 * Outputs:  void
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
 * Function: set_noise
 * Purpose:  Sets the 5-bit noise tuning value.
 * Inputs:   UINT8 tuning - noise period value
 * Outputs:  void
 */
void set_noise(UINT8 tuning)
{
    if (tuning > MAX_NOISE)
        return;

    write_psg(PSG_NOISE, tuning);
}

/*
 * Function: set_envelope
 * Purpose:  Configures envelope shape and sustain.
 * Details:  The function first validates the shape
 *           of the envelope. Then it writes the 
 *           lower 8 bits of the envelope period,
 *           then writes the upper 8 bits of the
 *           envelope period, and then it sets the
 *           shape of the envelope. The period is
 *           divided into its lower and upper bits
 *           because the PSG register can only store
 *           8 bits, and the period uses all its 16 bits.
 * Inputs:   UINT8 shape - envelope shape
 *           UINT16 sustain - envelope period
 * Outputs:  void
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
 * Function: stop_sound
 * Purpose:  Silences all three PSG channels.
 * Inputs:   Void
 * Outputs:  void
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
