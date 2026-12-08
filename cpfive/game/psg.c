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
#include "isr.h"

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

typedef struct {
    long old_ssp;
    UINT16 old_sr;
    BOOL switched_mode;
} PSGCritical;

/*
 * Purpose: Enters a protected PSG critical section.
 */
static void begin_psg_access(PSGCritical *state)
{
    state->switched_mode = FALSE;

    if (!in_supervisor_mode()) {
        state->old_ssp = Super(0L);
        state->switched_mode = TRUE;
    }

    state->old_sr = disable_interrupts();
}

/*
 * Purpose: Restores the previous CPU state.
 */
static void end_psg_access(PSGCritical *state)
{
    restore_interrupts(state->old_sr);

    if (state->switched_mode)
        Super(state->old_ssp);
}


/*
 * Purpose: Reads the value of a PSG register.
 * Returns: TRUE on success, FALSE for invalid input.
 */
BOOL read_psg(UINT8 reg, UINT8 *value)
{
    PSGCritical state;

    if (reg > MAX_PSG_REGISTER || value == 0)
        return FALSE;

    begin_psg_access(&state);

    *psg_select = reg;
    *value = *psg_select;

    end_psg_access(&state);

    return TRUE;
}


/*
 * Purpose: Writes a byte to a PSG register.
 */
void write_psg(UINT8 reg, UINT8 val)
{
    PSGCritical state;

    if (reg > MAX_PSG_REGISTER)
        return;

    begin_psg_access(&state);

    *psg_select = reg;
    *psg_write = val;

    end_psg_access(&state);
}


/*
 * Purpose: Sets the 12-bit tone period of a channel.
 */
void set_tone(UINT8 channel, UINT16 tuning)
{
    UINT8 reg;
    PSGCritical state;

    if (channel > CHANNEL_C || tuning > MAX_TONE)
        return;

    reg = channel * 2;

    begin_psg_access(&state);

    *psg_select = reg;
    *psg_write = (UINT8)(tuning & 0xFF);

    *psg_select = reg + 1;
    *psg_write = (UINT8)((tuning >> 8) & 0x0F);

    end_psg_access(&state);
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
    PSGCritical state;

    if (channel > CHANNEL_C ||
        tone_on > 1 || noise_on > 1)
        return;

    tone_mask = (UINT8)(1 << channel);
    noise_mask = (UINT8)(1 << (channel + 3));

    begin_psg_access(&state);

    *psg_select = PSG_MIXER;
    mixer = *psg_select;

    if (tone_on)
        mixer &= (UINT8)~tone_mask;
    else
        mixer |= tone_mask;

    if (noise_on)
        mixer &= (UINT8)~noise_mask;
    else
        mixer |= noise_mask;

    *psg_select = PSG_MIXER;
    *psg_write = mixer;

    end_psg_access(&state);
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
    PSGCritical state;

    if (shape > MAX_ENV_SHAPE)
        return;

    begin_psg_access(&state);

    *psg_select = PSG_ENV_FINE;
    *psg_write = (UINT8)(sustain & 0xFF);

    *psg_select = PSG_ENV_COARSE;
    *psg_write = (UINT8)(sustain >> 8);

    *psg_select = PSG_ENV_SHAPE;
    *psg_write = shape;

    end_psg_access(&state);
}


/*
 * Purpose: Silences all three PSG channels.
 */
void stop_sound(void)
{
    UINT8 mixer;
    PSGCritical state;

    begin_psg_access(&state);

    *psg_select = PSG_VOLUME_A;
    *psg_write = 0;

    *psg_select = PSG_VOLUME_A + 1;
    *psg_write = 0;

    *psg_select = PSG_VOLUME_A + 2;
    *psg_write = 0;

    *psg_select = PSG_MIXER;
    mixer = *psg_select;

    *psg_select = PSG_MIXER;
    *psg_write = (UINT8)(mixer | 0x3F);

    end_psg_access(&state);
}
