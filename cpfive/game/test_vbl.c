/*
 * File:        test_vbl.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: VBL interrupt test driver.
 */

#include <stdio.h>
#include "vbl.h"

static volatile UINT16 test_ticks = 0;

/*
 * Purpose: Counts custom VBL interrupts.
 */
static void count_tick(void)
{
    test_ticks++;
}

int main(void)
{
    int passed;

    printf("Testing custom VBL ISR...\n");
    printf("Please wait approximately 3 seconds.\n");

    test_ticks = 0;

    set_vbl_handler(count_tick);
    install_vbl();

    while (test_ticks < 210)
        ;

    passed = render_request;

    uninstall_vbl();

    printf("VBL interrupts received: %u\n", test_ticks);

    if (test_ticks >= 210 && passed)
        printf("PASS: VBL interrupt test\n");
    else
        printf("FAIL: VBL interrupt test\n");

    return 0;
}
