/*
 * COMP 2659 - Checkpoint 5
 * Interrupt vector management.
 */

#include <osbind.h>
#include "isr.h"

/*
 * Purpose: Installs a custom interrupt vector.
 * Input: Vector number and new ISR address.
 * Returns: Original interrupt vector.
 * Precondition: Called from user mode.
 */
Vector install_vector(int num, Vector vector)
{
    Vector original;
    Vector *vectp;
    long old_ssp;
    UINT16 old_sr;

    vectp = (Vector *)((long)num << 2);

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    original = *vectp;
    *vectp = vector;

    restore_interrupts(old_sr);
    Super(old_ssp);

    return original;
}
