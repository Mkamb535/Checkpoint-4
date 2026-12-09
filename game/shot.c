/*
 * File:        shot.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements the behaviour of laser shots fired by the player's ship. Initializes shots, 
 *              launches them from the ship, updates their positions, and detects collisions with asteroids.
 *
 *.             Shots move upward and are tracked using an active flag. Collision detection uses
 *              rectangular bounding boxes.
 *
 * Limitation:  Collisions are checked only at tick boundaries. The combined movement speed of shots and 
 *              asteroids must remain below the object height (8 pixels) to avoid missed collisions between ticks.
 */
#include "shot.h"
#include "consts.h"

/*
 * Function: init_shot
 * Purpose:  Initializes a shot as an inactive object with its default dimensions and speed.
 * Details:  The function initializes the Shot structure, by assigning default values to its 
 *           variables. This is done using the "->" operator through the pointer shot, which 
 *           points to the Shot structure.
 * Input:    Shot *shot - pointer to the Shot structure being initialized
 * Output:   Void - Updates the shot's position, dimensions, direction, speed, and active flag.
 */
void init_shot(Shot *shot)
{
    shot->x         = 0;
    shot->y         = 0;
    shot->width     = OBJECT_SIZE;
    shot->height    = OBJECT_SIZE;
    shot->direction = -1;
    shot->speed     = SHOT_SPEED;
    shot->active    = FALSE;
}

/*
 * Function: launch_shot
 * Purpose:  Launches a shot directly above the ship, horizontally centred on the ship.
 * Details:  The function first calculates the horizontal position of the shot by subtracting
 *           the ship width with the shot width. It then divides that by 2, and adds that to
 *           the width of the ship. This is done so that the shot is generated from the middle
 *           area, half way point, of the ship's width. It then calculates the shot's vertical 
 *           position, so that it generates from the top of the ship without overlapping the pixels.
 *           Lastly, the shot is activated to tell the game that there is an active shot, and it
 *           now can be processed by the game's other functions.
 * Input:    Shot *shot - pointer to the shot to launch
 *           const Ship *ship - pointer to the Ship structure that is firing.
 * Output:   Void - Updates the shot's position and sets its active flag to TRUE.
 */
void launch_shot(Shot *shot, const Ship *ship)
{
    shot->x      = ship->x + (ship->width - shot->width) / 2;
    shot->y      = ship->y - shot->height;
    shot->active = TRUE;
}

/*
 * Function: move_shot
 * Purpose:  Moves an active shot upward according to its direction and speed.
 * Details:  The function first checks if the shot is active, if it isn't nothing happens
 *           otherwise, the function then calculates the shot's vertical displacement
 *           (shot->direction * shot->speed) and adds the result to the shot's current
 *           vertical position.
 * Input:    Shot *shot - pointer to the shot to move.
 * Output:   Updates the shot's vertical position if the shot is active.
 * Notes:    Inactive shots are not moved. Shots are not deactivated here when
 *           reaching the top of the screen.
 */
void move_shot(Shot *shot)
{
    if (shot->active) {
        shot->y += shot->direction * shot->speed;
    }
}

/*
 * Function: shot_reached_top
 * Purpose:  Reports whether the shot has reached the top of the screen.
 * Details:  The function evaluates if the shot is currently active, and 
 *           it has reached the top of the screen. If both conditions are
 *           TRUE, than the function returns a TRUE value for the BOOL, 
 *           otherwise, a FALSE is returned.
 * Input:    const Shot *shot - the shot to test
 * Output:   BOOL -> TRUE - if the shot is active and its y is 0 or less
 *                -> FALSE - if the shot is inactive or it hasn't reached the top
 */
BOOL shot_reached_top(const Shot *shot)
{
    return shot->active && (shot->y <= 0);
}

/*
 * Function: shot_hits_asteroid
 * Purpose:  Reports whether the shot and asteroid overlap.
 * Details:  The function first checks if eith of the objects are 
 *           inactive, if either of them are then the function 
 *           returns a false flag. Otherwise then function then
 *           performs four comparisons using the objects' horizontal
 *           and vertical positions, with their widths and heights
 *           to determine if their rectangles overlap. First two 
 *           conditions compare the horizontal positions, and the
 *           last two compare vertical positions. If all the the 
 *           comparisons come back as TRUE, only then does the 
 *           function return a TRUE flag, otherwise it returns a 
 *           FALSE flag.
 * Input:    const SHOT *shot - pointer to the Shot structure that is 
 *                              being compared
 *           const Asteroid *asteroid - pointer to the Asteroid structure
 *                                      that are being compared
 * Output:   BOOL -> TRUE - if both are active and their rectangles overlap
 *                -> FALSE - if either of the objects are inactive, or 
 *                           their rectangle boundaries do not overlap
 * Notes:    - Rectangles that only touch along an edge do not overlap.
 *           - Both parameters are const, because they are being compared
 *             they do not need to be modified
 */
BOOL shot_hits_asteroid(const Shot *shot, const Asteroid *asteroid)
{
    if (!shot->active || !asteroid->active) {
        return FALSE;
    }
    return (shot->x < asteroid->x + asteroid->width)
        && (asteroid->x < shot->x + shot->width)
        && (shot->y < asteroid->y + asteroid->height)
        && (asteroid->y < shot->y + shot->height);
}
