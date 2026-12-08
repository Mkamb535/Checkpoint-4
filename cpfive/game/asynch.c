/*
 * File:        asynch.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 
 *
 * Purpose:     Implements asynchronous event handlers for player input in the shooter game. These
 *              functions respond to movement, shooting, pausing, resuming, and quitting requests.
 *              Each handler updates the game model or delegates the action to a model function.
 */
#include "asynch.h"
#include "effects.h"

/*
 * Purpose: Left arrow pressed: sets the ship moving left.
 * Input: model - the game model
 * Notes: Ignored unless the game is running.
 */
void on_move_left_request(Model *model)
{
    if (model_is_running(model)) {
        set_ship_direction(&model->ship, -1);
    }
}

/*
 * Purpose: Right arrow pressed: sets the ship moving right.
 * Input: model - the game model
 * Notes: Ignored unless the game is running.
 */
void on_move_right_request(Model *model)
{
    if (model_is_running(model)) {
        set_ship_direction(&model->ship, 1);
    }
}

/*
 * Purpose: Arrow key released: stops the ship.
 * Input: model - the game model
 * Notes: Works even while paused, so a key released during a pause still stops the ship.
 */
void on_stop_movement_request(Model *model)
{
    set_ship_direction(&model->ship, 0);
}

/*
 * Purpose: Fires a shot and plays the shooting sound.
 * Input: model - pointer to the current game model.
 * Notes: Ignored if the game is not running or
 *        all shot slots are occupied.
 */
void on_shoot_request(Model *model)
{
    if (model_is_running(model)) {
        if (model_fire_shot(model))
            play_shoot_effect();
    }
}

/*
 * Purpose: P pressed during play: pauses the game.
 * Input: model - the game model
 * Notes: Ignored unless the game is running.
 */
void on_pause_request(Model *model)
{
    if (model_is_running(model)) {
        model->paused = TRUE;
    }
}

/*
 * Purpose: P pressed while paused: resumes the game.
 * Input: model - the game model
 * Notes: Does nothing if the game is not paused, is over, or has been quit.
 */
void on_resume_request(Model *model)
{
    if (model->paused && !model->game_over && !model->quit_requested) {
        model->paused = FALSE;
    }
}

/*
 * Purpose: Esc pressed: marks the game as quit.
 * Input: model - the game model
 * Notes: Always works, even while paused.
 */
void on_quit_request(Model *model)
{
    model->quit_requested = TRUE;
}