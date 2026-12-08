/*
 * File:        asteroid.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the Asteroid data structure and declares the functions used to initialize,
 *              spawn, move, and check the position of asteroids in the shooter game.
 */
#ifndef ASTEROID_H
#define ASTEROID_H

#include "types.h"
#include "bool.h"

typedef struct {
    int x, y;           /* top-left pixel position                      */
    int width, height;  /* constant size in pixels                      */
    int direction;      /* vertical direction, 1 = down                 */
    int speed;          /* pixels fallen per tick                       */
    BOOL active;        /* FALSE = slot unused / asteroid destroyed     */
} Asteroid;

/* Makes the asteroid an inactive, correctly sized slot. */
void init_asteroid(Asteroid *asteroid);

/* Activates the asteroid at the top of the screen at column x.
   x is clamped so the asteroid lies fully on screen. */
void spawn_asteroid_at(Asteroid *asteroid, int x);

/* Moves an active asteroid down by direction * speed pixels. */
void move_asteroid(Asteroid *asteroid);

/* TRUE if the asteroid is active and its bottom edge has reached
   (or passed) the horizontal level level_y. */
BOOL asteroid_reached_level(const Asteroid *asteroid, int level_y);

#endif
