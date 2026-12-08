/*
 * File:        synch.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements synchronous event handlers executed during each game clock tick.
 *
 *              Handles ship movement, shot movement, asteroid movement, timed asteroid spawning,
 *              and processing game conditions.
 *
 * Notes:       The on_clock_tick() function coordinates all synchronous events and only processes
 *              them while the game is running.
 */
#include "synch.h"
#include "cond.h"

/*
 * Purpose: Moves the player's ship one clock tick.
 * Input: model - pointer to the game model.
 * Output: Updates the ship's horizontal position.
 */
void on_move_ship_tick(Model *model)
{
    move_ship(&model->ship);
}

/*
 * Purpose: Moves all active shots upward by one tick.
 * Input: model - pointer to the game model.
 * Output: Updates the positions of active shots.
 */
void on_move_shots_tick(Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        move_shot(&model->shots[i]);
    }
}

/*
 * Purpose: Moves all active asteroids downward by one clock tick.
 * Input: model - pointer to the game model.
 * Output: Updates the positions of active asteroids.
 */
void on_move_asteroids_tick(Model *model)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        move_asteroid(&model->asteroids[i]);
    }
}

/*
 * Purpose: Advances the asteroid spawn timer and attempts to spawn an asteroid when the
 *          configured interval is reached.
 * Input: model - pointer to the game model.
 * Output: Updates the spawn timer and may activate a new asteroid.
 * Notes:   Resets the timer after each spawn interval, even if no asteroid slot is available.
 */
void on_spawn_asteroid_tick(Model *model)
{
    model->spawn_ticks++;
    if (model->spawn_ticks >= SPAWN_INTERVAL_TICKS) {
        model->spawn_ticks = 0;
        model_spawn_asteroid(model);
    }
}

/*
 * Purpose: Processes one complete game clock tick. Updates ship movement, shot movement,
 *          asteroid movement, timed spawning, and game conditions in that order.
 * Input:   model - pointer to the game model.
 * Output:  Updates the game model based on movement, spawning, and condition checks.
 * Notes:   Does nothing when the game is paused, over, or a quit has been requested. The main game 
 *          loop should call this function rather than the individual synchronous event handlers.
 */
void on_clock_tick(Model *model)
{
    if (!model_is_running(model)) {
        return;
    }
    on_move_ship_tick(model);
    on_move_shots_tick(model);
    on_move_asteroids_tick(model);
    on_spawn_asteroid_tick(model);
    process_conditions(model);
}
