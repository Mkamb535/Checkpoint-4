/*
 * File:        isr.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 */
#ifndef ISR_H
#define ISR_H

#include "types.h"

#define VBL_VECTOR 28
#define IKBD_VECTOR 70

typedef void (*Vector)(void);

Vector install_vector(int num, Vector vector);

UINT16 disable_interrupts(void);
void restore_interrupts(UINT16 old_sr);
UINT16 in_supervisor_mode(void);

#endif
