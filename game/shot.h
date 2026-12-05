/*
 * File:        shot.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the Shot structure used to represent laser shots fired by the player's ship,
 *              including their position, dimensions, movement direction, speed, and active status.
 *
 *              Declares functions for initializing, launching, moving, and checking shots
 *              for screen boundaries and asteroid collisions.
 *
 *              Shots travel upward and use an active flag to indicate whether they are in use.
 */
#ifndef SHOT_H
#define SHOT_H

#include "types.h"
#include "bool.h"
#include "ship.h"
#include "asteroid.h"

typedef struct {
    int x, y;           /* top-left pixel position                      */
    int width, height;  /* constant size in pixels                      */
    int direction;      /* vertical direction, -1 = up                  */
    int speed;          /* pixels moved per tick                        */
    BOOL active;        /* FALSE = slot unused / shot has disappeared   */
} Shot;

/* Makes the shot an inactive, correctly sized slot. */
void init_shot(Shot *shot);

/* Activates the shot directly above the ship, horizontally centred on it. */
void launch_shot(Shot *shot, const Ship *ship);

/* Moves an active shot upward by speed pixels (direction is -1). */
void move_shot(Shot *shot);

/* TRUE if the shot is active and has reached the top of the screen. */
BOOL shot_reached_top(const Shot *shot);

/* TRUE if both objects are active and their rectangles overlap.
   Rectangles that merely touch along an edge do not overlap. */
BOOL shot_hits_asteroid(const Shot *shot, const Asteroid *asteroid);

#endif
