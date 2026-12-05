#ifndef PSG_H
#define PSG_H

#include "types.h"
#include "bool.h"

#define CHANNEL_A 0
#define CHANNEL_B 1
#define CHANNEL_C 2

BOOL read_psg(UINT8 reg, UINT8 *value);
void write_psg(UINT8 reg, UINT8 val);

void set_tone(UINT8 channel, UINT16 tuning);
void set_volume(UINT8 channel, UINT8 volume);

void enable_channel(UINT8 channel, UINT8 tone_on,
                    UINT8 noise_on);

void set_noise(UINT8 tuning);
void set_envelope(UINT8 shape, UINT16 sustain);
void stop_sound(void);

#endif