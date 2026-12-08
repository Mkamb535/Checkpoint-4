/*
 * File:        test_ren.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Tests the renderer by displaying predefined game states on the Atari ST.
 *              Verifies the visual appearance of the ship, shots, asteroids, score, collisions,
 *              paused screens, and game-over screens.
 *              Includes boundary cases, overlapping objects, and screens containing the
 *              maximum number of game objects.
 *
 * Notes:       Each scene is displayed until a key is pressed, allowing visual inspection
 *              before advancing to the next scene.
 *
 * Assumption:  Runs on the Atari ST with the raster and renderer modules linked.
 */
#include <osbind.h>
#include "types.h"
#include "model.h"
#include "events.h"
#include "raster.h"
#include "renderer.h"

#define SHIP_RIGHT_EDGE_X      (SCREEN_WIDTH - SHIP_WIDTH)
#define SHOT_RIGHT_EDGE_X      (SCREEN_WIDTH - OBJECT_SIZE)
#define ASTEROID_RIGHT_EDGE_X  (SCREEN_WIDTH - ASTEROID_WIDTH)

#define ABOVE_LEVEL_Y         (SHIP_START_Y - ASTEROID_HEIGHT - 1)
#define AT_LEVEL_Y            (SHIP_START_Y - ASTEROID_HEIGHT)

#define SCORE_VALUE_COUNT  5

static const UINT32 score_values[SCORE_VALUE_COUNT] = {
    0, 100, 1000, 12300, 4294967295UL
};

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

/*
 * Purpose: Renders the model, waits for a keypress, then clears the screen.
 * Input:   model - the snapshot to draw;  base - frame buffer start
 */
static void show(const Model *model, UINT8 *base)
{
    render(model, base);
    Cconin();
    clear_screen((UINT32 *)base);
}

/*
 * Purpose: Puts an active asteroid at (x, y) in the first free slot.
 * Input:   model - the model to add to;  x, y - top-left pixel position
 * Notes:   Does nothing if every slot is in use.
 */
static void add_asteroid(Model *model, int x, int y)
{
    int i = 0;

    while (i < MAX_ASTEROIDS && model->asteroids[i].active) {
        i++;
    }
    if (i < MAX_ASTEROIDS) {
        spawn_asteroid_at(&model->asteroids[i], x);
        model->asteroids[i].y = y;
    }
}

/*
 * Purpose: Puts an active shot at (x, y) in the first free slot.
 * Input:   model - the model to add to;  x, y - top-left pixel position
 * Notes:   Does nothing if every slot is in use.
 */
static void add_shot(Model *model, int x, int y)
{
    int i = 0;

    while (i < MAX_SHOTS && model->shots[i].active) {
        i++;
    }
    if (i < MAX_SHOTS) {
        launch_shot(&model->shots[i], &model->ship);
        model->shots[i].x = x;
        model->shots[i].y = y;
    }
}

/*
 * Purpose: Creates a busy game screen for testing rendering with maximum object capacity.
 * Input:   model - pointer to the game model.
 * Output:  Sets the score to 12300 and fills all asteroid and shot slots with active
 *          objects at different screen positions.
 */
static void fill_busy_model(Model *model)
{
    int i;

    model->score.value = 12300;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        add_asteroid(model, 60 * i + 20, 30 * i + 20);
    }

    for (i = 0; i < MAX_SHOTS; i++) {
        add_shot(model,
                 70 * (i % 9) + 10,
                 60 * (i / 9) + 60);
    }
}

/* ------------------------------------------------------------------ */
/* Ship scenes                                                         */
/* ------------------------------------------------------------------ */

/* Expect: SCORE: 0 top-left, ship bottom-centre, nothing else. */
static void scene_initial(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    show(&model, base);
}

/* Expect: ship flush against the left edge. */
static void scene_ship_left_edge(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    model.ship.x = 0;
    show(&model, base);
}

/* Expect: ship flush against the right edge. */
static void scene_ship_right_edge(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    model.ship.x = SHIP_RIGHT_EDGE_X;
    show(&model, base);
}

/* ------------------------------------------------------------------ */
/* Shot scenes                                                         */
/* ------------------------------------------------------------------ */

/* Expect: one shot directly above the ship. */
static void scene_fired_shot(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    on_shoot_request(&model);
    show(&model, base);
}

/* Expect: two shots touching the top edge (one at y = 0, one at y = 4). */
static void scene_shots_at_top(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_shot(&model, 100, 0);
    add_shot(&model, 200, 4);
    show(&model, base);
}

/* Expect: two shots flush with the left and right screen edges. */
static void scene_shots_at_side_edges(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_shot(&model, 0, 100);
    add_shot(&model, SHOT_RIGHT_EDGE_X, 100);
    show(&model, base);
}

/* ------------------------------------------------------------------ */
/* Asteroid scenes                                                     */
/* ------------------------------------------------------------------ */

/* Expect: asteroids in the top-left and top-right screen corners. */
static void scene_asteroid_corners(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_asteroid(&model, 0, 0);
    add_asteroid(&model, ASTEROID_RIGHT_EDGE_X, 0);
    show(&model, base);
}

/* Expect: one asteroid 1 px above ship level, one exactly at ship level. */
static void scene_asteroids_near_ship_level(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_asteroid(&model, 200, ABOVE_LEVEL_Y);
    add_asteroid(&model, 400, AT_LEVEL_Y);
    show(&model, base);
}

/* Expect: an asteroid and a shot overlapping (drawn, no event run). */
static void scene_overlapping_objects(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_asteroid(&model, 300, 200);
    add_shot(&model, 304, 204);
    show(&model, base);
}

/* ------------------------------------------------------------------ */
/* Score, aftermath, and busy scenes                                   */
/* ------------------------------------------------------------------ */

/* Expect: five screens, SCORE: 0, 100, 1000, 12300, 4294967295. */
static void scene_score_values(UINT8 *base)
{
    Model model;
    int i;

    for (i = 0; i < SCORE_VALUE_COUNT; i++) {
        init_model(&model, 1);
        model.score.value = score_values[i];
        show(&model, base);
    }
}

/* Expect: SCORE: 100, no shot, one new asteroid at the top of the screen. */
static void scene_after_direct_hit(UINT8 *base)
{
    Model model;

    init_model(&model, 7);
    add_asteroid(&model, 100, 200);
    add_shot(&model, 100, 196);
    on_shot_hits_asteroid(&model);
    show(&model, base);
}

/* Expect: SCORE: 12300; all asteroid and shot slots visible on screen. */
static void scene_busy_screen(UINT8 *base)
{
    Model model;

    init_model(&model, 5);
    fill_busy_model(&model);
    show(&model, base);
}

/* ------------------------------------------------------------------ */
/* Pause and game-over scenes                                          */
/* ------------------------------------------------------------------ */

/* Expect: starting screen with PAUSED centred. */
static void scene_paused_plain(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    on_pause_request(&model);
    show(&model, base);
}

/* Expect: the busy screen with PAUSED centred on top of it. */
static void scene_paused_busy(UINT8 *base)
{
    Model model;

    init_model(&model, 5);
    fill_busy_model(&model);
    on_pause_request(&model);
    show(&model, base);
}

/* Expect: asteroid at ship level, SCORE: 700, GAME OVER centred. */
static void scene_game_over(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    model.score.value = 700;
    add_asteroid(&model, 100, AT_LEVEL_Y);
    process_conditions(&model);
    show(&model, base);
}

/* Expect: asteroid drawn on top of the ship, GAME OVER centred. */
static void scene_game_over_on_ship(UINT8 *base)
{
    Model model;

    init_model(&model, 1);
    add_asteroid(&model, SHIP_START_X, SHIP_START_Y);
    process_conditions(&model);
    show(&model, base);
}

/* Purpose: Draws every scene in turn; a keypress advances each one. */
int main(void)
{
    UINT8 *base = (UINT8 *)Physbase();

    clear_screen((UINT32 *)base);
    scene_initial(base);
    scene_ship_left_edge(base);
    scene_ship_right_edge(base);
    scene_fired_shot(base);
    scene_shots_at_top(base);
    scene_shots_at_side_edges(base);
    scene_asteroid_corners(base);
    scene_asteroids_near_ship_level(base);
    scene_overlapping_objects(base);
    scene_score_values(base);
    scene_after_direct_hit(base);
    scene_busy_screen(base);
    scene_paused_plain(base);
    scene_paused_busy(base);
    scene_game_over(base);
    scene_game_over_on_ship(base);
    return 0;
}
