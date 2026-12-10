/*
 * File:        model.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements operations on the main game model. This module initializes the game
 *              state, checks whether the game is running, manages shots and asteroid spawning, and
 *              generates pseudo-random positions for asteroids.
 *
 *              The model stores the game state independently of the graphics and rendering modules.
 *
* References:  [1] "Rand(3) - Linux Manual Page" Man7.org, 2025.
 *              https://man7.org/linux/man-pages/man3/rand.3.html 
 *              (accessed Oct 23, 2026)
 */
#include "model.h"

/*
 * Function: init_model
 * Purpose:  Initializes the entire game model to its starting state. Positions the ship at the
 *           bottom centre, initializes all shot and asteroid slots, and resets the score.
 * Input:    Model *model - pointer to the model to initialize
 *           UINT32 seed - initial value for the random generator.
 * Output:   Void - Updates all model fields, clears the spawn timer, and sets paused, game_over, and
 *           quit_requested to FALSE.
 */
void init_model(Model *model, UINT32 seed)
{
    int i;

    init_ship(&model->ship);
    for (i = 0; i < MAX_SHOTS; i++) {
        init_shot(&model->shots[i]);
    }
    for (i = 0; i < MAX_ASTEROIDS; i++) {
        init_asteroid(&model->asteroids[i]);
    }
    init_score(&model->score);
    model->spawn_ticks    = 0;
    model->random_seed    = seed;
    model->paused         = FALSE;
    model->game_over      = FALSE;
    model->quit_requested = FALSE;
}

/*
 * Function: model_is_running
 * Purpose:  Reports whether the game is currently playable.
 * Input:    const Model *model - the model to inspect
 *                                (const because this is for
 *                                 mainly inspection, not to 
 *                                 modify anything)
 * Output:   BOOL -> TRUE - if the game is not paused,
 *                          over, and a quit request wasn't
 *                          submitted
 *                -> FALSE - If the paused flag, game over 
 *                           flag, or the quit request flag
 *                           has been raised
 */
BOOL model_is_running(const Model *model)
{
    return !model->paused && !model->game_over && !model->quit_requested;
}

/*
 * Function: model_fire_shot
 * Purpose:  Fires a shot from the ship into the first free shot slot.
 * Input:    Model *model - the model to add the shot to
 * Output:   BOOL -> TRUE - if fired
 *                -> FALSE - (nothing changes) if every slot is in use
 */
BOOL model_fire_shot(Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        if (!model->shots[i].active) {
            launch_shot(&model->shots[i], &model->ship);
            return TRUE;
        }
    }
    return FALSE;
}

/*
 * Function: model_spawn_asteroid_at
 * Purpose:  Spawns an asteroid at the top of the screen in the first free slot.
 * Input:    Model *model - the model to add to
 *           int x - left column (clamped on screen)
 * Output:   BOOL -> TRUE - if spawned
 *                -> FALSE - (nothing changes) if every slot is in use
 */
BOOL model_spawn_asteroid_at(Model *model, int x)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        if (!model->asteroids[i].active) {
            spawn_asteroid_at(&model->asteroids[i], x);
            return TRUE;
        }
    }
    return FALSE;
}

/*
 * Function: model_spawn_asteroid
 * Purpose:  Spawns an asteroid at a random column.
 * Input:    Model *model - pointer to the model to add to
 * Output:   BOOL -> TRUE - if spawned
 *                -> FALSE - if every slot is in use
 */
BOOL model_spawn_asteroid(Model *model)
{
    int max_x = SCREEN_WIDTH - OBJECT_SIZE;

    return model_spawn_asteroid_at(model, model_random(model, max_x + 1));
}

/*
 * Function: model_random
 * Purpose:  Generates a pseudo-random integer using the model's linear congruential generator.
 * Input:    Model *model - pointer to the model containing the random generator's current seed.
 *           UINT16 range - number of possible output values.
 * Details:  The function first checks if the range given is 0, if it is, it returns a 0. 
 *           Otherwise the function calculates a new pseudo random seed using the Linear 
 *           Congruential Generator algorithm. Then the updated seed is shifted 16 bits to
 *           right for the function to use the higher order bits, getting rid of the lower ones.
 *           It then ANDs the seed with a bit mask, to clear the highest bit in the seed. Then
 *           the modulus operator is used to restrict the result to the requested range, and
 *           that value is sent back by converting it into UINT16 to use, in the function that
 *           called model_random.
 * Output:   UINT16 - Returns a value between 0 and range - 1. Returns 0 if range is zero.
 * Notes:    Updates the stored random seed when range is nonzero. The generator is intended for
 *           game behaviour, not cryptographic use.
 * Note:     Reference [1] used for this function
 */
UINT16 model_random(Model *model, UINT16 range)
{
    if (range == 0) {
        return 0;
    }
    model->random_seed = model->random_seed * 1103515245L + 12345L;
    return (UINT16)(((model->random_seed >> 16) & 0x7FFF) % range);
}
