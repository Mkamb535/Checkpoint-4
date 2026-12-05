/*
 * File:        consts.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the constants used throughout the shooter game, including screen dimensions, object sizes, starting 
 *              positions, movement speeds, array capacities, asteroid spawning, scoring, and score display positioning.
 *
 *              Movement speeds are measured in pixels per clock tick, with 70 ticks per second. Keeping constants 
 *              in one file allows game settings to be adjusted consistently.
 */
#ifndef CONSTS_H
#define CONSTS_H

#define SCREEN_WIDTH   640
#define SCREEN_HEIGHT  400

#define OBJECT_SIZE    8          /* ship, shot and asteroid are all 8x8 */

#define SHIP_WIDTH     16
#define SHIP_HEIGHT    16

#define ASTEROID_WIDTH  16
#define ASTEROID_HEIGHT 16

#define SHIP_START_X   ((SCREEN_WIDTH - SHIP_WIDTH) / 2)
#define SHIP_START_Y   (SCREEN_HEIGHT - 2 * SHIP_HEIGHT)
#define SHIP_SPEED     7
#define SHOT_SPEED     4
#define ASTEROID_SPEED 2

#define MAX_SHOTS      36
#define MAX_ASTEROIDS  10

#define SPAWN_INTERVAL_TICKS 25   /* one asteroid per second */
#define POINTS_PER_ASTEROID  100

#define SCORE_X        8
#define SCORE_Y        4
#define SCORE_HEIGHT   8          /* one row of the 8x8 font */
#define SCORE_WIDTH    136        /* "SCORE: " + up to 10 digits at 8 px each */

#endif
