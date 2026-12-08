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
 */
#include "model.h"

/*
 * Purpose: Initializes the entire game model to its starting state. Positions the ship at the
 *          bottom centre, initializes all shot and asteroid slots, and resets the score.
 * Input:   model - pointer to the model to initialize; seed - initial value for the random generator.
 * Output:  Updates all model fields, clears the spawn timer, and sets paused, game_over, and
 *          quit_requested to FALSE.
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
 * Purpose: Reports whether the game is currently playable.
 * Input: model - the model to inspect
 * Output: TRUE unless the game is paused, over, or quit
 */
BOOL model_is_running(const Model *model)
{
    return !model->paused && !model->game_over && !model->quit_requested;
}

/*
 * Purpose: Fires a shot from the ship into the first free shot slot.
 * Input: model - the model to add the shot to
 * Output: TRUE if fired; FALSE (nothing changes) if every slot is in use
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
 * Purpose: Spawns an asteroid at the top of the screen in the first free slot.
 * Input: model - the model to add to;  x - left column (clamped on screen)
 * Output: TRUE if spawned; FALSE (nothing changes) if every slot is in use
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
 * Purpose: Spawns an asteroid at a random column.
 * Input: model - the model to add to
 * Output: TRUE if spawned; FALSE if every slot is in use
 */
BOOL model_spawn_asteroid(Model *model)
{
    int max_x = SCREEN_WIDTH - OBJECT_SIZE;

    return model_spawn_asteroid_at(model, model_random(model, max_x + 1));
}

/*
 * Purpose: Generates a pseudo-random integer using the model's linear congruential generator.
 * Input:   model - pointer to the model containing the random generator's current seed.
 *          range - number of possible output values.
 * Output:  Returns a value between 0 and range - 1. Returns 0 if range is zero.
 * Notes:   Updates the stored random seed when range is nonzero. The generator is intended for
 *          game behaviour, not cryptographic use.
 */
UINT16 model_random(Model *model, UINT16 range)
{
    if (range == 0) {
        return 0;
    }
    model->random_seed = model->random_seed * 1103515245L + 12345L;
    return (UINT16)(((model->random_seed >> 16) & 0x7FFF) % range);
}
