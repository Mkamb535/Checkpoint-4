/*
 * File:        vbl.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 */
#ifndef VBL_H
#define VBL_H

#include "types.h"
#include "bool.h"

#define GAME_TICK_INTERVAL 4

typedef void (*VBLHandler)(void);

extern volatile BOOL render_request;

void install_vbl(void);
void uninstall_vbl(void);

void set_vbl_handler(VBLHandler handler);
void do_VBL_ISR(void);
void vbl_isr(void);

#endif
