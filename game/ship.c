/*
 * File:        ship.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements the movement and initialization functions for the player's ship.
 *
 *              Initializes the ship at its starting position, controls horizontal movement,
 *              and ensures the ship remains within the screen boundaries.
 *
 *              The ship moves horizontally only. Its vertical position remains fixed.
 */
#include "ship.h"
#include "consts.h"

/*
 * Purpose: Initializes the ship at the bottom centre of the screen with no movement.
 * Input: ship - pointer to the ship to initialize.
 * Output:  Sets the ship's position, dimensions, movement direction, and speed.
 */
void init_ship(Ship *ship)
{
    ship->x         = SHIP_START_X;
    ship->y         = SHIP_START_Y;
    ship->width     = SHIP_WIDTH;
    ship->height    = SHIP_HEIGHT;
    ship->direction = 0;
    ship->speed     = SHIP_SPEED;
}

/*
 * Purpose: Sets the ship's horizontal movement direction.
 * Input: ship - pointer to the ship; direction - -1 for left, 0 for stopped, and 1 for right.
 * Output: Updates the ship's direction.
 * Notes: Assumes direction is -1, 0, or 1.
 */
void set_ship_direction(Ship *ship, int direction)
{
    ship->direction = direction;
}

/*
 * Purpose: Moves the ship horizontally by its speed multiplied by its current direction.
 * Input: ship - pointer to the ship to move.
 * Output: Updates the ship's horizontal position.
 * Notes: Keeps the ship within the screen boundaries. The vertical position does not change.
 */
void move_ship(Ship *ship)
{
    int max_x = SCREEN_WIDTH - ship->width;

    ship->x += ship->direction * ship->speed;

    if (ship->x < 0) {
        ship->x = 0;
    } else if (ship->x > max_x) {
        ship->x = max_x;
    }
}
