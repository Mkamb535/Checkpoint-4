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
 * Purpose: Initializes a shot as an inactive object with its default dimensions and speed.
 * Input: shot - pointer to the shot to initialize.
 * Output:  Sets the shot's position, dimensions, direction, speed, and active flag.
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
 * Purpose: Launches a shot directly above the ship, horizontally centred on the ship.
 * Input: shot - pointer to the shot to launch; ship - pointer to the firing ship.
 * Output: Updates the shot's position and sets its active flag to TRUE.
 */
void launch_shot(Shot *shot, const Ship *ship)
{
    shot->x      = ship->x + (ship->width - shot->width) / 2;
    shot->y      = ship->y - shot->height;
    shot->active = TRUE;
}

/*
 * Purpose: Moves an active shot upward according to its direction and speed.
 * Input: shot - pointer to the shot to move.
 * Output: Updates the shot's vertical position if the shot is active.
 * Notes: Inactive shots are not moved. Shots are not deactivated here when
 *        reaching the top of the screen.
 */
void move_shot(Shot *shot)
{
    if (shot->active) {
        shot->y += shot->direction * shot->speed;
    }
}

/*
 * Purpose: Reports whether the shot has reached the top of the screen.
 * Input: shot - the shot to test
 * Output: TRUE if the shot is active and its y is 0 or less
 */
BOOL shot_reached_top(const Shot *shot)
{
    return shot->active && (shot->y <= 0);
}

/*
 * Purpose: Reports whether the shot and asteroid overlap.
 * Input: shot, asteroid - the two objects to compare
 * Output: TRUE if both are active and their rectangles overlap
 * Notes: Rectangles that only touch along an edge do not overlap.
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
