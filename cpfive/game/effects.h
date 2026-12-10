/*
 * File:        effects.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Contains the function declarations of effects.c to 
 *          use.
 */
#ifndef EFFECTS_H
#define EFFECTS_H

#include "bool.h"

void enable_effects(BOOL enabled);

void play_shoot_effect(void);
void play_explosion_effect(void);
void play_game_over_effect(void);
void stop_effects(void);
void update_effects(void);

#endif
