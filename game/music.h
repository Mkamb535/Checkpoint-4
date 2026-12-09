/*
 * File:        music.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Holds the function declarations for music.c to use.
 */
#ifndef MUSIC_H
#define MUSIC_H

#include "types.h"

void start_music(void);
void update_music(UINT32 time_elapsed);
void stop_music(void);

#endif