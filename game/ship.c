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
 * Function: init_ship
 * Purpose:  Initializes the ship at the bottom centre of the screen with no movement.
 * Details:  This function initializes the ship structure, by assigning default values to
 *           the variables of the ship structure. This is done using the "->" operator with
 *           the ship structure pointer given through the function's parameters.
 * Input:    Ship *ship - pointer to ship structure
 * Output:   Void - Updates the ship's position, dimensions, movement direction, and speed.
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
 * Function: set_ship_direction
 * Purpose:  Sets the ship's horizontal movement direction.
 * Details:  The function accesses the direction variable of the Ship structure through
 *           the pointer given in its parameters. Then it updates that variable with the
 *           requested direction value by doing ship->direction = direction.
 * Input:    Ship *ship - pointer to ship structure
 *           int direction - integer that represents the requested horizontal movement
 *                           direction of the ship.
 * Output:   Void - Updates the ship's direction.
 * Notes:    Assumes direction is -1, 0, or 1.
 */
void set_ship_direction(Ship *ship, int direction)
{
    ship->direction = direction;
}

/*
 * Function: move_ship
 * Purpose:  Moves the ship horizontally by its speed multiplied by its current direction.
 * Details:  The function first calculates the maximum horizontal position that is allowed for
 *           the ship. It then calculates the ship's horizontal displacement and adding that 
 *           result to the current horizontal position of the ship. The function then checks
 *           if the ship's horizontal distance is within the boundaries. If it is less than 0, 
 *           the horizontal position is set to 0, otherwise if the horizontal position is 
 *           greater than the maximum allowed position, then the current horizontal position
 *           is set to the max_x. This is done, so that the ship does not go outside of the 
 *           allowed boundaries.
 * Output:   Void - Updates the ship's horizontal position.
 * Notes:    Keeps the ship within the screen boundaries. The vertical position does not change.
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
