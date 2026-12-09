/*
 * File:        cond.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements conditional event handlers for the shooter game. These functions detect collisions between 
 *              shots and asteroids, update the score, spawn replacement asteroids, remove shots that leave the
 *              screen, and detect game-over conditions.
 */
#include "cond.h"
#include "effects.h"

/*
 * Function: destroy_asteroid_hit_by
 * Purpose:  Destroys the first asteroid the shot overlaps, and the shot with it.
 * Details:  This function is used to disable a shot object and an asteroid
 *           object when a collision is detected. This function iterates through all
 *           the asteroids in the array, and within each iteration, it checks
 *           if a collision occured. If it did occur, then the active flags of both
 *           asteroid and shot are set to FALSE, and a return value of TRUE is sent
 *           back as confirmation that those objects have been disabled.
 * Input:    Model *model - main game model containing the array of asteroids
 *           Shot *shot - the shot being checked for collision
 * Output:   BOOL -> TRUE - if an asteroid was destroyed
 *                -> FALSE - if the asteroid was not destroyed
 */
static BOOL destroy_asteroid_hit_by(Model *model, Shot *shot)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        if (shot_hits_asteroid(shot, &model->asteroids[i])) {
            shot->active = FALSE;
            model->asteroids[i].active = FALSE;
            return TRUE;
        }
    }
    return FALSE;
}

/*
 * Function: on_shot_hits_asteroid
 * Purpose:  Checks all shots for collisions with asteroids. When a collision occurs, both objects are
 *           deactivated, the score increases, and a replacement asteroid is requested.
 * Details:  This function deals with the after math of a collision between a shot and asteroid. When a 
 *           collision is detected, and the necessary flags have been set to FALSE, destroy_asteroid_hit_by
 *           would return a TRUE value and from there this function would then update the player score,
 *           and spawn a new asteroid. After the function to spawn a new asteroid is called, and explosion
 *           sound is played as an effect of the asteroid being hit.
 * Input:    Model *model - pointer to the current game model.
 * Output:   Void - Updates shot and asteroid states, score, and potentially spawns new asteroids.
 * Notes:    Each shot can destroy at most one asteroid. No replacement is spawned if all asteroid slots are occupied.
 */
void on_shot_hits_asteroid(Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        if (destroy_asteroid_hit_by(model, &model->shots[i])) {
            add_points(&model->score, POINTS_PER_ASTEROID);
            on_spawn_replacement_asteroid(model);
            play_explosion_effect();
        }
    }
}

/*
 * Function: on_spawn_replacement_asteroid
 * Purpose:  Spawns a new asteroid at a random column after one was destroyed.
 * Input:    Model *model - the game model
 * Notes:    Nothing happens if every asteroid slot is in use.
 */
void on_spawn_replacement_asteroid(Model *model)
{
    model_spawn_asteroid(model);
}

/*
 * Function: on_shot_leaves_screen
 * Purpose:  Removes every shot that has reached the top of the screen.
 * Details:  This function loops through the array of shots, and checks
 *           in each iteration if a shot has reached the top of the 
 *           screen. It detects that by using the function shot_reached_top
 *           and if that returns as true, then the active flag of that 
 *           individual shot is set to FALSE, telling the game that the 
 *           shot is inactive.
 * Input:    Model *model - the game model
 */
void on_shot_leaves_screen(Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        if (shot_reached_top(&model->shots[i])) {
            model->shots[i].active = FALSE;
        }
    }
}

/*
 * Function: on_asteroid_reaches_ship_level
 * Purpose:  Ends the game if any asteroid has reached the ship's horizontal level.
 * Details:  After the game over flag has been set to TRUE, the game over effect sound
 *           effect is played.
 * Input:    Model *model - the game model
 * Notes:    Also covers hitting the ship and the bottom of the screen, since the ship sits above the bottom.
 */
void on_asteroid_reaches_ship_level(Model *model)
{
    int i;

    if (model->game_over)
        return;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        if (asteroid_reached_level(&model->asteroids[i],
                                   model->ship.y)) {
            model->game_over = TRUE;
            play_game_over_effect();
            return;
        }
    }
}

/*
 * Function: process_conditions
 * Purpose:  Processes all conditional events in the correct order for the current game state.
 * Input:    Model *model - pointer to the current game model.
 * Output:   Void - Updates the model based on collisions, shots leaving the screen, and game-over conditions.
 * Notes:    Shot collisions are processed first so that an asteroid destroyed during the
 *           current update cannot trigger game over.
 */
void process_conditions(Model *model)
{
    on_shot_hits_asteroid(model);
    on_shot_leaves_screen(model);
    on_asteroid_reaches_ship_level(model);
}
