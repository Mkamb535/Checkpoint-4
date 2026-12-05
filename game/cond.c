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
 * Purpose: Destroys the first asteroid the shot overlaps, and the shot with it.
 * Input: model - owner of the asteroids;  shot - the shot to test
 * Output: TRUE if an asteroid was destroyed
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
 * Purpose: Checks all shots for collisions with asteroids. When a collision occurs, both objects are
 *          deactivated, the score increases, and a replacement asteroid is requested.
 * Input: model - pointer to the current game model.
 * Output: Updates shot and asteroid states, score, and potentially spawns new asteroids.
 * Notes: Each shot can destroy at most one asteroid. No replacement is spawned if all asteroid slots are occupied.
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
 * Purpose: Spawns a new asteroid at a random column after one was destroyed.
 * Input: model - the game model
 * Notes: Nothing happens if every asteroid slot is in use.
 */
void on_spawn_replacement_asteroid(Model *model)
{
    model_spawn_asteroid(model);
}

/*
 * Purpose: Removes every shot that has reached the top of the screen.
 * Input: model - the game model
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
 * Purpose: Ends the game if any asteroid has reached the ship's horizontal level.
 * Input: model - the game model
 * Notes: Also covers hitting the ship and the bottom of the screen, since the ship sits above the bottom.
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
 * Purpose: Processes all conditional events in the correct order for the current game state.
 * Input:   model - pointer to the current game model.
 * Output:  Updates the model based on collisions, shots leaving the screen, and game-over conditions.
 * Notes:   Shot collisions are processed first so that an asteroid destroyed during the
 *          current update cannot trigger game over.
 */
void process_conditions(Model *model)
{
    on_shot_hits_asteroid(model);
    on_shot_leaves_screen(model);
    on_asteroid_reaches_ship_level(model);
}
