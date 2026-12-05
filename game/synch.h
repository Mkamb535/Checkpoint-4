/*
 * File:        synch.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:    Declares the synchronous event handlers esponsible for updating the game state during each clock tick.
 *             Includes handlers for moving the ship, shots, and asteroids, spawning asteroids, and processing a complete game tick.
 *
 * Notes:      One clock tick represents 1/70 second. Individual handlers do not check whether the game is paused or over.
 *             The main game loop should call on_clock_tick(), which checks the game status before running the handlers.
 */
#ifndef SYNCH_H
#define SYNCH_H

#include "model.h"

void on_move_ship_tick(Model *model);       /* move spaceship          */
void on_move_shots_tick(Model *model);      /* move lasers             */
void on_move_asteroids_tick(Model *model);  /* move asteroids          */
void on_spawn_asteroid_tick(Model *model);  /* count down to next spawn*/

/* One full clock tick: does nothing unless the game is running;
   otherwise runs the four handlers above, then process_conditions(). */
void on_clock_tick(Model *model);

#endif
