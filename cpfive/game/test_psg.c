/*
 * File:        test_psg.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Tests the PSG library.
 */

#include <stdio.h>
#include <osbind.h>
#include "psg.h"

static int passed = 0;
static int failed = 0;

/* Reports the result of a test. */
static void check(BOOL result, const char *message)
{
    if (result) {
        printf("PASS: %s\n", message);
        passed++;
    }
    else {
        printf("FAIL: %s\n", message);
        failed++;
    }
}

/* Checks the contents of a PSG register. */
static BOOL register_equals(UINT8 reg, UINT8 expected)
{
    UINT8 value;

    return read_psg(reg, &value) && value == expected;
}

/* Waits for a key before continuing. */
static void wait_key(void)
{
    printf("Press any key to continue.\n");
    Cnecin();
}

/* Tests register reading and writing. */
static void test_registers(void)
{
    UINT8 value;

    write_psg(0, 248);

    check(read_psg(0, &value) && value == 248,
          "Register read/write");

    check(!read_psg(16, &value),
          "Invalid register rejected");

    check(!read_psg(0, 0),
          "Null pointer rejected");

    write_psg(16, 255);

    check(register_equals(0, 248),
          "Invalid write ignored");
}

/* Tests tone tuning and channel validation. */
static void test_tone(void)
{
    set_tone(CHANNEL_A, 0x123);

    check(register_equals(0, 0x23),
          "Fine tone register");

    check(register_equals(1, 0x01),
          "Coarse tone register");

    set_tone(CHANNEL_A, 4096);

    check(register_equals(0, 0x23) &&
          register_equals(1, 0x01),
          "Invalid tuning ignored");

    set_tone(3, 100);

    check(register_equals(6, 0),
          "Invalid tone channel ignored");
}

/* Tests fixed volume and envelope mode. */
static void test_volume(void)
{
    set_volume(CHANNEL_A, 10);

    check(register_equals(8, 10),
          "Fixed volume");

    set_volume(CHANNEL_A, 16);

    check(register_equals(8, 16),
          "Envelope volume");

    set_volume(CHANNEL_A, 32);

    check(register_equals(8, 16),
          "Invalid volume ignored");

    set_volume(CHANNEL_A, 0);
}

/* Tests noise tuning. */
static void test_noise(void)
{
    set_noise(15);

    check(register_equals(6, 15),
          "Noise tuning");

    set_noise(32);

    check(register_equals(6, 15),
          "Invalid noise tuning ignored");
}

/* Tests envelope period and shape. */
static void test_envelope(void)
{
    set_envelope(9, 0x1234);

    check(register_equals(11, 0x34),
          "Envelope fine register");

    check(register_equals(12, 0x12),
          "Envelope coarse register");

    check(register_equals(13, 9),
          "Envelope shape");

    set_envelope(16, 100);

    check(register_equals(11, 0x34),
          "Invalid envelope shape ignored");
}

/* Tests mixer settings and I/O preservation. */
static void test_mixer(void)
{
    UINT8 before;
    UINT8 after;

    stop_sound();
    read_psg(7, &before);

    enable_channel(CHANNEL_A, 1, 0);
    read_psg(7, &after);

    check((after & 0x01) == 0,
          "Channel A tone enabled");

    check((after & 0x08) != 0,
          "Channel A noise disabled");

    check((before & 0xC0) == (after & 0xC0),
          "I/O bits preserved");

    before = after;
    enable_channel(CHANNEL_A, 2, 0);
    read_psg(7, &after);

    check(before == after,
          "Invalid mixer input ignored");
}

/* Plays an audible tone. */
static void test_audible_tone(void)
{
    stop_sound();

    printf("\nListen for a continuous tone.\n");

    set_tone(CHANNEL_A, 248);
    enable_channel(CHANNEL_A, 1, 0);
    set_volume(CHANNEL_A, 10);

    wait_key();
    stop_sound();
}

/* Plays noise using a decreasing envelope. */
static void test_audible_noise(void)
{
    printf("\nListen for fading noise.\n");

    set_noise(15);
    enable_channel(CHANNEL_C, 0, 1);
    set_envelope(9, 4000);
    set_volume(CHANNEL_C, 16);

    wait_key();
    stop_sound();
}

/* Verifies that all channels are silenced. */
static void test_stop(void)
{
    stop_sound();

    check(register_equals(8, 0) &&
          register_equals(9, 0) &&
          register_equals(10, 0),
          "All channels silenced");
}

int main(void)
{
    stop_sound();
    set_noise(0);

    test_registers();
    test_tone();
    test_volume();
    test_noise();
    test_envelope();
    test_mixer();
    test_audible_tone();
    test_audible_noise();
    test_stop();

    printf("\n%d tests passed, %d failed.\n",
           passed, failed);

    wait_key();

    return 0;
}