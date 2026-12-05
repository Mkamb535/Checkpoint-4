/*
 * File:        ship.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the Ship structure used to represent the player's ship, including its position,
 *              dimensions, movement direction, and speed.
 *
 *              Declares functions for initializing the ship, setting its horizontal direction,
 *              and moving it within screen boundaries.
 *
 *              The ship moves horizontally only and remains within the screen boundaries.
 */
#ifndef SHIP_H
#define SHIP_H

#include "types.h"

typedef struct {
    int x, y;           /* top-left pixel position                      */
    int width, height;  /* constant size in pixels                      */
    int direction;      /* -1 = left, 0 = stopped, 1 = right            */
    int speed;          /* pixels moved per tick                        */
} Ship;

/* Puts the ship at its starting position (bottom centre), stopped. */
void init_ship(Ship *ship);

/* Sets the ship's horizontal direction (-1, 0 or 1). */
void set_ship_direction(Ship *ship, int direction);

/* Moves the ship one tick: direction * speed pixels, clamped so the ship
   never leaves the left or right edge of the screen. */
void move_ship(Ship *ship);

#endif
