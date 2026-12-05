/*
 * File:        model.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Defines the main Model structure used to represent the complete shooter game world. The structure 
 *              contains the ship, shots, asteroids, score, timers, random generator state, and game status flags.
 *
 *              Also declares functions for initializing the model, checking game status, firing
 *              shots, spawning asteroids, and generating pseudo-random numbers.
 */
#ifndef MODEL_H
#define MODEL_H

#include "types.h"
#include "bool.h"
#include "consts.h"
#include "ship.h"
#include "shot.h"
#include "asteroid.h"
#include "score.h"

typedef struct {
    Ship     ship;                        /* player-controlled ship */
    Shot     shots[MAX_SHOTS];            /* available shot slots */
    Asteroid asteroids[MAX_ASTEROIDS];    /* available asteroid slots */
    Score    score;                       /* current player score */
    UINT16   spawn_ticks;                 /* ticks since last timed spawn */
    UINT32   random_seed;                 /* random generator state */
    BOOL     paused;                      /* TRUE when game is paused */
    BOOL     game_over;                   /* asteroid reached ship level */
    BOOL     quit_requested;              /* player pressed Esc */
} Model;

/* Puts the model in its starting state: score 0, ship bottom-centre,
   no shots or asteroids, not paused.  seed starts the random generator. */
void init_model(Model *model, UINT32 seed);

/* TRUE while the game is neither paused, over, nor quit. */
BOOL model_is_running(const Model *model);

/* Fires a shot from the ship into the first free slot.
   Returns FALSE (and does nothing) if all slots are in use. */
BOOL model_fire_shot(Model *model);

/* Spawns an asteroid at column x (clamped on-screen) in the first free
   slot.  Returns FALSE (and does nothing) if all slots are in use. */
BOOL model_spawn_asteroid_at(Model *model, int x);

/* Spawns an asteroid at a random column.  Same return value as above. */
BOOL model_spawn_asteroid(Model *model);

/* Returns a pseudo-random number in the range 0 .. range-1
   (0 if range is 0). */
UINT16 model_random(Model *model, UINT16 range);

#endif
