/*
 * File:        vbl.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Vertical blank interrupt management.
 */

#include <osbind.h>
#include "vbl.h"
#include "isr.h"

volatile BOOL render_request = FALSE;

static Vector original_vbl;
static BOOL installed = FALSE;

static VBLHandler volatile game_handler = 0;

/*
 * Function: install_vbl
 * Purpose:  Installs the custom VBL interrupt handler.
 */
void install_vbl(void)
{
    if (installed)
        return;

    render_request = FALSE;

    original_vbl = install_vector(VBL_VECTOR, vbl_isr);

    installed = TRUE;
}

/*
 * Function: uninstall_vbl
 * Purpose:  Restores the original TOS VBL handler.
 */
void uninstall_vbl(void)
{
    if (!installed)
        return;

    set_vbl_handler(0);

    install_vector(VBL_VECTOR, original_vbl);

    installed = FALSE;
    render_request = FALSE;
}

/*
 * Function:     set_vbl_handler
 * Purpose:      Registers a function to execute on
 *               each vertical blank.
 * Precondition: Called from user mode.
 */
void set_vbl_handler(VBLHandler handler)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    game_handler = handler;

    restore_interrupts(old_sr);
    Super(old_ssp);
}

/*
 * Function: do_VBL_ISR
 * Purpose:  Processes vertical blank events and
 *           requests the next frame.
 * Note:     Called by the assembly ISR.
 */
void do_VBL_ISR(void)
{
    if (game_handler != 0)
        game_handler();

    render_request = TRUE;
}
