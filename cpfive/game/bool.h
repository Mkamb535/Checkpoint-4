/*
 * File:        bool.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Boolean type and constants used by the game modules.
 *              Kept separate from types.h, which belongs to the raster module.
 */
#ifndef BOOL_H
#define BOOL_H

#include "types.h"

typedef int BOOL;

#ifndef TRUE
#define TRUE  1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#endif
