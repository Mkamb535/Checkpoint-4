/*
 * File:        asteroid.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements the behaviour of asteroids in the shooter game. This module initializes 
 *              asteroid objects, spawns them at valid screen positions, updates their vertical 
 *              movement, and checks whether they have reached a specified level.
 */
#include "asteroid.h"
#include "consts.h"

/*
 * Purpose: Makes the asteroid an inactive, correctly sized slot.
 * Input: asteroid - the asteroid to initialize
 */
void init_asteroid(Asteroid *asteroid)
{
    asteroid->x         = 0;
    asteroid->y         = 0;
    asteroid->width     = ASTEROID_WIDTH;
    asteroid->height    = ASTEROID_HEIGHT;
    asteroid->direction = 1;
    asteroid->speed     = ASTEROID_SPEED;
    asteroid->active    = FALSE;
}

/*
 * Purpose: Activates an asteroid at the top of the screen and ensures its horizontal position is valid.
 * Input: asteroid - pointer to the asteroid to spawn; x - requested horizontal position in pixels.
 * Output: Updates the asteroid's position, direction, speed, and active status.
 * Assumption: The asteroid has already been initialized with a valid width.
 */
void spawn_asteroid_at(Asteroid *asteroid, int x)
{
    int max_x = SCREEN_WIDTH - asteroid->width;

    if (x < 0) {
        x = 0;
    } else if (x > max_x) {
        x = max_x;
    }
    asteroid->x         = x;
    asteroid->y         = 0;
    asteroid->direction = 1;
    asteroid->speed     = ASTEROID_SPEED;
    asteroid->active    = TRUE;
}

/*
 * Purpose: Moves an active asteroid down by direction * speed pixels; does nothing if inactive.
 * Input: asteroid - the asteroid to move
 */
void move_asteroid(Asteroid *asteroid)
{
    if (asteroid->active) {
        asteroid->y += asteroid->direction * asteroid->speed;
    }
}

/*
 * Purpose: Reports whether the asteroid has fallen to a given horizontal level.
 * Input: asteroid - the asteroid to test;  level_y - the row of the level (e.g. top of the ship)
 * Output: TRUE if the asteroid is active and its bottom edge is at or below level_y
 */
BOOL asteroid_reached_level(const Asteroid *asteroid, int level_y)
{
    return asteroid->active && (asteroid->y + asteroid->height >= level_y);
}
