/*
 * File:        asynch.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 
 *
 */
#ifndef IKBD_H
#define IKBD_H

#include "types.h"
#include "bool.h"

#define KEY_BUFFER_SIZE 64

#define KEY_ESC   0x01
#define KEY_1     0x02
#define KEY_ENTER 0x1C
#define KEY_Q     0x10
#define KEY_R     0x13
#define KEY_P     0x19
#define KEY_A     0x1E
#define KEY_S     0x1F
#define KEY_D     0x20
#define KEY_SPACE 0x39

#define MOUSE_LEFT  0x02
#define MOUSE_RIGHT 0x01

typedef struct {
    int x;
    int y;
    UINT8 buttons;
} MouseState;

void install_ikbd(void);
void uninstall_ikbd(void);

void ikbd_isr(void);
void do_IKBD_ISR(void);

BOOL keyboard_pending(void);
UINT8 read_scancode(void);
BOOL key_is_down(UINT8 scancode);

void get_mouse_state(MouseState *mouse);

#endif
