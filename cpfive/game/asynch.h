/*
 * File:        asynch.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 
 *
 * Purpose:     Declares the asynchronous event handlers used to process keyboard input in the shooter game. 
 *              These handlers control player movement, shooting, pausing, resuming, and quitting.
 *
 * Notes:       Movement, shooting, and pausing are ignored unless the game is running. Stopping
 *              movement, resuming, and quitting are handled independently of the running state.
 */
#ifndef ASYNCH_H
#define ASYNCH_H

#include "model.h"

void on_move_left_request(Model *model);     /* left arrow pressed   */
void on_move_right_request(Model *model);    /* right arrow pressed  */
void on_stop_movement_request(Model *model); /* arrow key released   */
void on_shoot_request(Model *model);         /* spacebar pressed     */
void on_pause_request(Model *model);         /* P pressed, running   */
void on_resume_request(Model *model);        /* P pressed, paused    */
void on_quit_request(Model *model);          /* Esc pressed          */

#endif