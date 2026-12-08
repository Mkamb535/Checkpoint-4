/*
 * COMP 2659 - Checkpoint 5
 * Video hardware test driver.
 */

#include <stdio.h>
#include <osbind.h>
#include "raster.h"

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

    Cnecin();

    draw_test_screen(second);

    set_video_base(second);
    Vsync();

    passed = (get_video_base() == second);

    Cnecin();

    set_video_base(original);
    Vsync();

    if (passed && get_video_base() == original)
        printf("PASS: Video base test\n");
    else
        printf("FAIL: Video base test\n");

    return 0;
}
