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
 * Function: on_move_ship_tick
 * Purpose:  Moves the player's ship one clock tick.
 * Details:  This function recieves a pointer to the game model
 *           and accesses the ship structure using the "->"
 *           operator. It then uses address of "&" to obtain
 *           the memory address of the ship, and passes that to
 *           the move_ship function. The move_ship function then
 *           moves the ship object (more specifically updates the
 *           ships horizontal position).
 * Input:    Model *model - pointer to the game model.
 * Output:   Void - Updates the ship's horizontal position.
 */
void on_move_ship_tick(Model *model)
{
    move_ship(&model->ship);
}

/*
 * Function: on_move_shots_tick
 * Purpose:  Moves all active shots upward by one tick.
 * Details:  The function accesses the shots through the
 *           Model structure given in its parameter. It then
 *           accesses the address of the shots by using the 
 *           address of "&" operator. The function iterates
 *           through all the shots, in the array, until it
 *           reaches MAX_SHOTS - 1. During each iteration,
 *           the address of each individual shot is passed
 *           to the move_shot function, to move each 
 *           shot that is active. This happens until, the 
 *           loop fullfills the i < MAX_SHOTS, which then 
 *           terminates the loop, and ends the function.
 * Input:    Model *model - pointer to the game model.
 * Output:   Void - Updates the positions of active shots.
 */
void on_move_shots_tick(Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        move_shot(&model->shots[i]);
    }
}

/*
 * Function: on_move_asteroids
 * Purpose:  Moves all active asteroids downward by one clock tick.
 * Details:  The function accesses the asteroids through the
 *           Model structure given in its parameter. It then 
 *           goes into a loop, where it starts at 0, and it
 *           executes until every asteroid in the array has
 *           been accessed, and terminates when the condition 
 *           i = MAX_ASTEROIDS has been fullfilled. In each
 *           iteration, the address of the asteroids is passed
 *           to the move_asteroid function, which moves the 
 *           asteroids on the screen.
 * Input:    Model *model - pointer to the game model.
 * Output:   Void - Updates the positions of active asteroids.
 */
void on_move_asteroids_tick(Model *model)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        move_asteroid(&model->asteroids[i]);
    }
}

/*
 * Function: on_spawn_asteroid_tick
 * Purpose:  Advances the asteroid spawn timer and attempts to spawn an asteroid when the
 *           configured interval is reached.
 * Details:  The function waits until a certain amount of time has passed, so when the
 *           spawn_ticks == SPAWN_INTERVAL_TICKS, it then passes the model pointer to
 *           the model_spawn_asteroid function to spawn a new asteroid.
 * Input:    Model *model - pointer to the game model.
 * Output:   Void - Updates the spawn timer and may activate a new asteroid.
 * Notes:    Resets the timer after each spawn interval, even if no asteroid slot is available.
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
 * Function: on_clock_tick
 * Purpose:  Processes one complete game clock tick. Updates ship movement, shot movement,
 *           asteroid movement, timed spawning, and game conditions in that order.
 * Input:    Model *model - pointer to the game model.
 * Output:   Updates the game model based on movement, spawning, and condition checks.
 * Notes:    Does nothing when the game is paused, over, or a quit has been requested. The main game 
 *           loop should call this function rather than the individual synchronous event handlers.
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
