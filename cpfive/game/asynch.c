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
 * Function: on_move_left_request
 * Purpose: Left arrow pressed: sets the ship moving left.
 * Details: This function first checks if the game is running, if it isn't running then it the function does
 *          nothing, otherwise it calls set_ship_direction where it passes the memory address of the ship, 
 *          along with a direction of -1 to the function. The function doesn't directly change the horizontal
 *          position of the ship, it just changes it's direction.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - It modifies the ship's movement when the game is running, specifically for left movement
 * Notes:   Ignored unless the game is running.
 */
void on_move_left_request(Model *model)
{
    if (model_is_running(model)) {
        set_ship_direction(&model->ship, -1);
    }
}

/*
 * Function: on_move_right_request
 * Purpose: Right arrow pressed: sets the ship moving right.
 * Details: This function first checks if the game is running, if it isn't running then it the function does
 *          nothing, otherwise it calls set_ship_direction where it passes the memory address of the ship, 
 *          along with a direction of 1 to the function. The function doesn't directly change the horizontal
 *          position of the ship, it just changes it's direction.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - It modifies the ship's movement when the game is running, specifically for right movement
 * Notes:   Ignored unless the game is running.
 */
void on_move_right_request(Model *model)
{
    if (model_is_running(model)) {
        set_ship_direction(&model->ship, 1);
    }
}

/*
 * Function: on_stop_movement_request
 * Purpose: Arrow key released: stops the ship.
 * Details: Unlike the previous functions, this function calls set_ship_direction without
 *          checking if the game is running first. It passes to the set_ship_direction
 *          the memory address of the ship along with the value 0, to effectively stop the
 *          ships movement.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - It modifies the ship's movement by setting the ship's direction to 0.
 * Notes:   Works even while paused, so a key released during a pause still stops the ship.
 */
void on_stop_movement_request(Model *model)
{
    set_ship_direction(&model->ship, 0);
}

/*
 * Function: on_shoot_request
 * Purpose: Handles a shooting request when the spacebar is pressed.
 * Details: The function first checks if the game is running, it is not, nothing happens, but when the game
 *          is running, the function calls model_fire_shot, which generates a shot request. While the shoot
 *          request is made, it also plays the sound effect of a shot being generated.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - Attempts to activate a shot through model_fire_shot().
 * Notes:   Shooting is ignored if the game is not running. No shot is created if all shot slots are occupied.
 */
void on_shoot_request(Model *model)
{
    if (model_is_running(model)) {
        if (model_fire_shot(model))
            play_shoot_effect();
    }
}

/*
 * Function: on_pause_request
 * Purpose:  P pressed during play: pauses the game.
 * Details: The function first checks if the game is running. If the game
 *          is not running, the function doesn't do anything, but if it is
 *          the function than updates the model's paused variable by setting
 *          it to TRUE through the model pointer variable given in the function's
 *          parameters.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - Attempts to update the model's paused variable
 * Notes:   Ignored unless the game is running.
 */
void on_pause_request(Model *model)
{
    if (model_is_running(model)) {
        model->paused = TRUE;
    }
}

/*
 * Function: on_pause_request
 * Purpose:  P pressed during play: pauses the game.
 * Details: The function first checks if the game is paused, if the game is over,
 *          and if the player hasn't requested to quit the game. If those conditions
 *          are met, then the function updated the model structure's paused variable,
 *          by setting it to FALSE, effectively resuming the game.
 * Input:   Model *model - pointer to the game model structure
 * Output:  Void - Attempts to update the model's paused variable
 * Notes:   Does nothing if the game is not paused, is over, or has been quit.
 */
void on_resume_request(Model *model)
{
    if (model->paused && !model->game_over && !model->quit_requested) {
        model->paused = FALSE;
    }
}

/*
 * Function: on_quit_request
 * Purpose:  Esc pressed: marks the game as quit.
 * Details:  The function updates the game model structure's
 *           quit_requested variable, by setting it TRUE through
 *           the model structure pointer provided in the function's
 *           parameters.
 * Output:   Void - Attempts to update the model's quit variable
 * Notes:    Always works, even while paused.
 */
void on_quit_request(Model *model)
{
    model->quit_requested = TRUE;
}