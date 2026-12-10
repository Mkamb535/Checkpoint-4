/*
 * File:        test_vid.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Video hardware test driver.
 */

#include <stdio.h>
#include <osbind.h>
#include "raster.h"
#include "vbl.h"
#include "ikbd.h"
#include "isr.h"

#define SCREEN_BYTES 32000UL
#define SCREEN_ALIGN 256UL

static UINT8 test_screen[SCREEN_BYTES + SCREEN_ALIGN - 1UL];

/*
 * Returns a 256-byte aligned framebuffer.
 */
static UINT16 *aligned_screen(void)
{
    UINT32 address;

    address = (UINT32)test_screen;

    return (UINT16 *)((address + 255UL) & ~255UL);
}

/*
 * Draws a recognizable test image.
 */
static void draw_test_screen(UINT16 *base)
{
    clear_screen((UINT32 *)base);

    plot_rectangle((UINT32 *)base, 20, 20, 360, 600);

    plot_string((UINT8 *)base, 100, 240,
                "VIDEO BASE TEST");

    plot_string((UINT8 *)base, 160, 208,
                "SECOND FRAMEBUFFER");

    plot_string((UINT8 *)base, 220, 200,
                "PRESS ANY KEY TO RETURN");
}

/*
 * Waits for keyboard input using the custom IKBD driver.
 */
static void wait_for_key(void)
{
    while (!keyboard_pending())
        ;

    read_scancode();
}

/*
 * Schedules a framebuffer change and waits for
 * the next vertical blank interrupt.
 */
static void flip_and_wait(UINT16 *base)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    set_video_base(base);
    render_request = FALSE;

    restore_interrupts(old_sr);
    Super(old_ssp);

    while (!render_request)
        ;
}

int main(void)
{
    UINT16 *original;
    UINT16 *second;
    int passed;

    original = get_video_base();
    second = aligned_screen();

    printf("Original framebuffer: %lx\n",
           (unsigned long)original);

    printf("Second framebuffer: %lx\n",
           (unsigned long)second);

    printf("Press any key to test page flipping.\n");

    install_ikbd();
    install_vbl();

    wait_for_key();

    draw_test_screen(second);

    flip_and_wait(second);

    passed = (get_video_base() == second);

    wait_for_key();

    flip_and_wait(original);

    passed = passed && (get_video_base() == original);

    uninstall_ikbd();
    uninstall_vbl();

    if (passed)
        printf("PASS: Video base test\n");
    else
        printf("FAIL: Video base test\n");

    return 0;
}
