/*
 * File:        cond.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Declares the conditional event handlers used in the shooter game. These functions handle shot 
 *              and asteroid collisions, replacement asteroid spawning, shots leaving the screen, and game-over conditions.
 *
 * Notes:       Conditional events are triggered by changes in the game model, typically following a clock tick. 
 *              The function process_conditions() handles these events in the required order.
 */
#ifndef COND_H
#define COND_H

#include "model.h"

/* Shot/asteroid collision: both disappear, score += 100, and a
   replacement asteroid spawns at a random column. */
void on_shot_hits_asteroid(Model *model);

/* Spawns a replacement asteroid (cascade of a destroyed asteroid). */
void on_spawn_replacement_asteroid(Model *model);

/* A shot reached the top of the screen and is removed. */
void on_shot_leaves_screen(Model *model);

/* An asteroid reached the ship's horizontal level (this also covers
   hitting the ship and the bottom of the screen): game over. */
void on_asteroid_reaches_ship_level(Model *model);

/* Runs every condition handler in the order above.  A shot that hits
   an asteroid on the same tick it would end the game saves the ship. */
void process_conditions(Model *model);

#endif
