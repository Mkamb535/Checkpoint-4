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
 * Function: init_asteroid
 * Purpose: Makes the asteroid an inactive, correctly sized slot.
 * Details: This function initializes the asteroid structure with default values through the provided
 *          through the provided asteroid pointer in the function parameters by using the "->" arrow operator. 
 * Input:   Asteroid *asteroid - Pointer to the asteroid structure that needs to be initialized 
 * Output:  Void - It modifies the asteroid structure that is provided through the pointer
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
 * Function: spawn_asteroid_at
 * Purpose: Activates an asteroid at the top of the screen and ensures its horizontal position is valid.
 * Details: The function first calculates the max horizontal position that the asteroid can spawn at without going outside the screen.
 *          It then checks if the x, horizontal position provided from the function parameters, is within the screen. If it is below 0,
 *          negative, then it sets the x value to 0, and if x is greater than max_x it then sets x to max_x. This is to prevent the 
 *          asteroid from spawning outside of the screen. After the validation is complete, the function than assigns the asteroid structure's
 *          x value, to the validated horizontal position, sets the vertical position to 0 so it spawns at the top of the screen, and then
 *          it resets the asteroid's speed and direction to the default values and finally activates the asteroid, by setting it to TRUE,
 *          to indicate the asteroid is available for game play.
 * Input:   Asteroid *asteroid - Pointer to the asteroid structure that needs to be spawned
 *          int x - The horizontal position where the asteroid should spawn
 * Output:  Void - Function updates the asteroid's position, direction, speed, and active status.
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
 * Function: move_asteroid
 * Purpose: Moves an active asteroid down by direction * speed pixels; does nothing if inactive.
 * Details: First the function checks if the asteroid is active, if it isn't the function does
 *          nothing. But when it is active, the function calculates the asteroid's vertical 
 *          displacement (asteroid->direction * asteroid->speed), and then adds that value to
 *          the asteroid's current vertical position. Nothing is returned from this function,
 *          only the vertical position of the asteroid is updated through its pointer.
 * Input:   Asteroid *asteroid - Pointer to the asteroid structure that needs to be spawned
 * Output:  Void - Function updates the asteroid's vertical position.
 */
void move_asteroid(Asteroid *asteroid)
{
    if (asteroid->active) {
        asteroid->y += asteroid->direction * asteroid->speed;
    }
}

/*
 * Function: asteroid_reached_level
 * Purpose: Reports whether the asteroid has fallen to a given horizontal level.
 * Details: This function checks if asteroid is active, and if it has reached the indicated vertical
 *          position on the screen, level_y. If the asteroid satisfies both conditions, the function
 *          returns a TRUE, otherwise FALSE.
 * Input:   Asteroid *asteroid - Pointer to the asteroid structure that needs to be spawned
 *          int level_y - The vertical coordinate that the asteroid's vertical position 
 *          is being compared with
 * Output:  BOOL -> TRUE - if the asteroid is active and its bottom edge is at or below level_y
 *               -> FALSE - The asteroid is inactive or has not yet reached level_y
 */
BOOL asteroid_reached_level(const Asteroid *asteroid, int level_y)
{
    return asteroid->active && (asteroid->y + asteroid->height >= level_y);
}
