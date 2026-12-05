/*
 * File:        renderer.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:    Declares the functions responsible for rendering the shooter game using the raster graphics library.
 *             Includes functions for drawing the complete game frame, ship, shots, asteroids, score, and status messages.
 *
 * Notes:      All rendering functions receive a pointer to the framebuffer and modify screen memory directly.
 *             The renderer does not clear the screen before drawing a new frame.
 */
#ifndef RENDERER_H
#define RENDERER_H

#include "types.h"
#include "model.h"

/* Renders the complete game frame. */
void render(const Model *model, UINT8 *base);

/* Draws the player ship at its current position. */
void render_ship(const Ship *ship, UINT8 *base);

/* Draws a shot at its current position. */
void render_shot(const Shot *shot, UINT8 *base);

/* Draws an asteroid at its current position. */
void render_asteroid(const Asteroid *asteroid, UINT8 *base);

/* Displays the player's current score. */
void render_score(const Score *score, UINT8 *base);

/* Displays the PAUSED message. */
void render_pause_message(UINT8 *base);

/* Displays the GAME OVER message. */
void render_game_over_message(UINT8 *base);

#endif
