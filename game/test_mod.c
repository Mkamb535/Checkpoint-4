/*
 * File:        test_mod.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Tests the game model and event modules (asynch, synch, and cond).
 *
 *              Verifies initialization, ship movement, shooting, asteroid spawning, collisions,
 *              scoring, pause, resume, and game-over behaviour.
 *
 *              Includes equivalence-class, boundary, and interaction tests, along with a
 *              scripted gameplay session.
 *
 * Notes:       Prints PASS/FAIL results and the model state to the console. Does not require
 *              graphics and can run on a PC.
 */
#include <stdio.h>
#include <string.h>
#include "model.h"
#include "events.h"
#include "consts.h"

static int tests_run    = 0;
static int tests_failed = 0;

/*
 * Purpose: Records and displays the result of a test.
 * Input:   condition - nonzero if the test passed; description - explanation of the test.
 * Output:  Prints PASS or FAIL to the console. Increments the test counter and, if necessary, the failure counter.
 */
static void check(int condition, const char *description)
{
    tests_run++;
    if (condition) {
        printf("  pass: %s\n", description);
    } else {
        tests_failed++;
        printf("  FAIL: %s\n", description);
    }
}

/* ------------------------------------------------------------------ */
/* Printing and setup helpers                                          */
/* ------------------------------------------------------------------ */

/* Purpose: Prints every property of the ship. */
static void print_ship(const Ship *ship)
{
    printf("ship: x=%d y=%d w=%d h=%d dir=%d speed=%d\n",
           ship->x, ship->y, ship->width, ship->height,
           ship->direction, ship->speed);
}

/* Purpose: Prints every property of every active shot. */
static void print_shots(const Model *model)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        if (model->shots[i].active) {
            printf("shot[%d]: x=%d y=%d w=%d h=%d dir=%d speed=%d\n", i,
                   model->shots[i].x, model->shots[i].y,
                   model->shots[i].width, model->shots[i].height,
                   model->shots[i].direction, model->shots[i].speed);
        }
    }
}

/* Purpose: Prints every property of every active asteroid. */
static void print_asteroids(const Model *model)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        if (model->asteroids[i].active) {
            printf("asteroid[%d]: x=%d y=%d w=%d h=%d dir=%d speed=%d\n", i,
                   model->asteroids[i].x, model->asteroids[i].y,
                   model->asteroids[i].width, model->asteroids[i].height,
                   model->asteroids[i].direction,
                   model->asteroids[i].speed);
        }
    }
}

/* Purpose: Prints the score and the game-state flags. */
static void print_score_and_flags(const Model *model)
{
    printf("score: x=%d y=%d w=%d h=%d value=%lu\n", model->score.x,
           model->score.y, model->score.width, model->score.height,
           (unsigned long)model->score.value);
    printf("flags: paused=%d game_over=%d quit=%d spawn_ticks=%u\n",
           model->paused, model->game_over, model->quit_requested,
           (unsigned)model->spawn_ticks);
}

/*
 * Purpose: Prints the whole model state under a label.
 * Input:   label - text describing the moment being printed
 *          model - the model to print
 */
static void print_model(const char *label, const Model *model)
{
    printf("--- %s ---\n", label);
    print_ship(&model->ship);
    print_shots(model);
    print_asteroids(model);
    print_score_and_flags(model);
}

/* Purpose: Returns how many shot slots are in use. */
static int count_active_shots(const Model *model)
{
    int i, count = 0;

    for (i = 0; i < MAX_SHOTS; i++) {
        count += model->shots[i].active ? 1 : 0;
    }
    return count;
}

/* Purpose: Returns how many asteroid slots are in use. */
static int count_active_asteroids(const Model *model)
{
    int i, count = 0;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        count += model->asteroids[i].active ? 1 : 0;
    }
    return count;
}

/*
 * Purpose: Puts a fresh shot at (x, y) in slot 0.
 * Assumes: the model has no other shots.
 */
static void place_shot(Model *model, int x, int y)
{
    model_fire_shot(model);
    model->shots[0].x = x;
    model->shots[0].y = y;
}

/*
 * Purpose: Puts a fresh asteroid at (x, y) in slot 0.
 * Assumes: the model has no other asteroids.
 */
static void place_asteroid(Model *model, int x, int y)
{
    model_spawn_asteroid_at(model, x);
    model->asteroids[0].x = x;
    model->asteroids[0].y = y;
}

/*
 * Purpose: Checks one shot position against an asteroid fixed at (100, 200).
 * Input:   shot_x, shot_y - where the shot is placed
 *          expect_hit - TRUE if the collision handler should score it
 *          description - what the case is
 */
static void check_hit(int shot_x, int shot_y, BOOL expect_hit,
                      const char *description)
{
    Model model;
    BOOL scored, untouched;

    init_model(&model, 7);
    place_asteroid(&model, 100, 200);
    place_shot(&model, shot_x, shot_y);
    on_shot_hits_asteroid(&model);
    scored    = (model.score.value == 100) && !model.shots[0].active;
    untouched = (model.score.value == 0) && model.shots[0].active;
    check(expect_hit ? scored : untouched, description);
}

/* ------------------------------------------------------------------ */
/* Ship                                                                */
/* ------------------------------------------------------------------ */

/* Purpose: Checks the model's starting state. */
static void test_initial_state(void)
{
    Model model;

    printf("\n== initial state ==\n");
    init_model(&model, 1);
    print_model("after init_model", &model);

    check(model.ship.x == SHIP_START_X &&
          model.ship.y == SHIP_START_Y,
          "ship at bottom centre");

    check(model.ship.direction == 0, "ship starts stopped");

    check(model.ship.width == SHIP_WIDTH &&
          model.ship.height == SHIP_HEIGHT,
          "ship has correct dimensions");

    check(model.score.value == 0, "score starts at zero");
    check(count_active_shots(&model) == 0, "no shots");
    check(count_active_asteroids(&model) == 0, "no asteroids");

    check(!model.paused && !model.game_over &&
          !model.quit_requested, "all flags clear");

    check(model_is_running(&model), "model is running");
}

/* Purpose: Checks left, right and stop requests move the ship correctly. */
static void test_ship_movement(void)
{
    Model model;

    printf("\n== ship movement ==\n");
    init_model(&model, 1);

    on_move_right_request(&model);
    check(model.ship.direction == 1,
          "right request sets direction 1");

    on_move_ship_tick(&model);
    check(model.ship.x == SHIP_START_X + SHIP_SPEED,
          "one tick right moves at ship speed");

    on_stop_movement_request(&model);
    on_move_ship_tick(&model);

    check(model.ship.direction == 0 &&
          model.ship.x == SHIP_START_X + SHIP_SPEED,
          "stop request halts the ship");

    on_move_left_request(&model);
    check(model.ship.direction == -1,
          "left request sets direction -1");

    on_move_ship_tick(&model);
    on_move_ship_tick(&model);

    check(model.ship.x == SHIP_START_X - SHIP_SPEED,
          "two ticks left move at correct speed");

    check(model.ship.y == SHIP_START_Y,
          "ship y never changes");
}

/* Purpose: Checks the ship cannot pass the left screen edge. */
static void test_ship_left_edge(void)
{
    Model model;

    printf("\n== ship left boundary ==\n");
    init_model(&model, 1);

    on_move_left_request(&model);

    model.ship.x = SHIP_SPEED;
    on_move_ship_tick(&model);
    check(model.ship.x == 0, "lands exactly on left edge");

    on_move_ship_tick(&model);
    check(model.ship.x == 0, "cannot pass left edge");

    model.ship.x = SHIP_SPEED - 1;
    on_move_ship_tick(&model);
    check(model.ship.x == 0, "overshoot clamps to left edge");
}

/* Purpose: Checks the ship cannot pass the right screen edge. */
static void test_ship_right_edge(void)
{
    Model model;
    int max_x = SCREEN_WIDTH - SHIP_WIDTH;

    printf("\n== ship right boundary ==\n");
    init_model(&model, 1);

    on_move_right_request(&model);

    model.ship.x = max_x - SHIP_SPEED;
    on_move_ship_tick(&model);
    check(model.ship.x == max_x, "lands exactly on right edge");

    on_move_ship_tick(&model);
    check(model.ship.x == max_x, "cannot pass right edge");

    model.ship.x = max_x - SHIP_SPEED + 1;
    on_move_ship_tick(&model);
    check(model.ship.x == max_x, "overshoot clamps to right edge");
}

/* ------------------------------------------------------------------ */
/* Shots                                                               */
/* ------------------------------------------------------------------ */

/* Purpose: Checks a shoot request creates a correctly placed shot. */
static void test_shooting_basic(void)
{
    Model model;

    printf("\n== shooting ==\n");
    init_model(&model, 1);

    on_shoot_request(&model);

    check(count_active_shots(&model) == 1,
          "shoot request creates a shot");

    check(model.shots[0].x ==
          SHIP_START_X + (SHIP_WIDTH - OBJECT_SIZE) / 2 &&
          model.shots[0].y == SHIP_START_Y - OBJECT_SIZE,
          "shot appears just above the ship");

    check(model.shots[0].direction == -1,
          "shot travels upward");

    on_shoot_request(&model);
    check(count_active_shots(&model) == 2,
          "second shot uses next slot");
}

/* Purpose: Checks shot capacity, slot reuse, and shots from both edges. */
static void test_shooting_limits(void)
{
    Model model;
    int i;

    printf("\n== shooting limits ==\n");
    init_model(&model, 1);

    for (i = 0; i < MAX_SHOTS + 3; i++) {
        on_shoot_request(&model);
    }

    check(count_active_shots(&model) == MAX_SHOTS,
          "extra shots beyond capacity are ignored");

    model.shots[3].active = FALSE;

    check(model_fire_shot(&model) && model.shots[3].active,
          "freed shot slot is reused");

    init_model(&model, 1);
    model.ship.x = 0;
    on_shoot_request(&model);

    check(model.shots[0].x == (SHIP_WIDTH - OBJECT_SIZE) / 2,
          "shot centred on ship at left edge");

    init_model(&model, 1);
    model.ship.x = SCREEN_WIDTH - SHIP_WIDTH;
    on_shoot_request(&model);

    check(model.shots[0].x ==
          SCREEN_WIDTH - SHIP_WIDTH +
          (SHIP_WIDTH - OBJECT_SIZE) / 2,
          "shot centred on ship at right edge");
}

/* Purpose: Checks a shot rises 4 px per tick without changing x. */
static void test_shot_rises(void)
{
    Model model;

    printf("\n== shot movement ==\n");
    init_model(&model, 1);

    on_shoot_request(&model);
    on_move_shots_tick(&model);

    check(model.shots[0].y ==
          SHIP_START_Y - OBJECT_SIZE - SHOT_SPEED,
          "shot rises at correct speed");

    check(model.shots[0].x ==
          SHIP_START_X + (SHIP_WIDTH - OBJECT_SIZE) / 2,
          "shot x unchanged");
}

/*
 * Purpose: Moves a shot starting at start_y one tick and checks whether it
 *          has left the screen.
 * Input:   start_y - the shot's y before the tick
 *          expect_gone - TRUE if the shot should have disappeared
 *          description - what the case is
 */
static void check_shot_at_top(int start_y, BOOL expect_gone,
                              const char *description)
{
    Model model;

    init_model(&model, 1);
    place_shot(&model, 100, start_y);
    on_move_shots_tick(&model);
    on_shot_leaves_screen(&model);
    check(expect_gone ? !model.shots[0].active : model.shots[0].active,
          description);
}

/* Purpose: Checks the top-of-screen boundary for shots. */
static void test_shot_top_boundary(void)
{
    printf("\n== shot top boundary ==\n");
    check_shot_at_top(5, FALSE, "one pixel below the top stays active");
    check_shot_at_top(4, TRUE, "exactly reaching the top disappears");
    check_shot_at_top(2, TRUE, "overshooting the top disappears");
}

/* ------------------------------------------------------------------ */
/* Asteroids                                                           */
/* ------------------------------------------------------------------ */

/* Purpose: Checks asteroid spawn position, falling, and edge clamping. */
static void test_asteroid_spawn_position(void)
{
    Model model;

    printf("\n== asteroid spawning and movement ==\n");
    init_model(&model, 1);

    check(model_spawn_asteroid_at(&model, 100),
          "spawn succeeds");

    check(model.asteroids[0].x == 100 &&
          model.asteroids[0].y == 0,
          "asteroid appears at requested x, top of screen");

    on_move_asteroids_tick(&model);

    check(model.asteroids[0].y == ASTEROID_SPEED,
          "asteroid falls at correct speed");

    init_model(&model, 1);

    model_spawn_asteroid_at(&model, -5);

    check(model.asteroids[0].x == 0,
          "negative x clamps to left edge");

    model_spawn_asteroid_at(&model, SCREEN_WIDTH);

    check(model.asteroids[1].x ==
          SCREEN_WIDTH - ASTEROID_WIDTH,
          "x past right edge clamps on-screen");
}

/* Purpose: Checks the asteroid array fills up and then refuses spawns. */
static void test_asteroid_capacity(void)
{
    Model model;
    int i;

    printf("\n== asteroid capacity ==\n");
    init_model(&model, 1);
    for (i = 0; i < MAX_ASTEROIDS; i++) {
        model_spawn_asteroid_at(&model, 10);
    }
    check(count_active_asteroids(&model) == MAX_ASTEROIDS, "array fills up");
    check(!model_spawn_asteroid_at(&model, 10), "spawn fails when full");
}

/* Purpose: Checks random spawn columns stay on screen. */
static void test_random_range(void)
{
    Model model;
    int i;
    int all_in_range = 1;

    printf("\n== random numbers ==\n");
    init_model(&model, 12345);
    for (i = 0; i < 1000; i++) {
        if (model_random(&model, 633) >= 633) {
            all_in_range = 0;
        }
    }
    check(all_in_range, "1000 random columns all within 0..632");
    check(model_random(&model, 0) == 0, "random with range 0 returns 0");
}

/* Purpose: Checks the same seed always gives the same sequence. */
static void test_random_repeatable(void)
{
    Model first, second;
    int i;
    int same = 1;

    init_model(&first, 42);
    init_model(&second, 42);
    for (i = 0; i < 20; i++) {
        if (model_random(&first, 633) != model_random(&second, 633)) {
            same = 0;
        }
    }
    check(same, "same seed gives the same random sequence");
}

/* ------------------------------------------------------------------ */
/* Collisions                                                          */
/* ------------------------------------------------------------------ */

/* Purpose: Checks a direct hit scores, removes the shot, and respawns. */
static void test_direct_hit(void)
{
    Model model;

    printf("\n== direct hit ==\n");
    init_model(&model, 7);
    place_asteroid(&model, 100, 200);
    place_shot(&model, 100, 196);
    on_shot_hits_asteroid(&model);
    print_model("after direct hit", &model);
    check(!model.shots[0].active, "shot disappears on hit");
    check(model.score.value == 100, "score increases by 100");
    check(count_active_asteroids(&model) == 1 && model.asteroids[0].y == 0,
          "hit asteroid replaced by a new one at the top");
}

/* Purpose: Checks every edge of the collision rectangle. */
static void test_collision_boundaries(void)
{
    printf("\n== collision boundaries ==\n");

    check_hit(100 + ASTEROID_WIDTH - 1,
              200 + ASTEROID_HEIGHT - 1,
              TRUE, "one-pixel corner overlap is a hit");

    check_hit(100 + ASTEROID_WIDTH, 200,
              FALSE, "edge-touching on the right is a miss");

    check_hit(100 - OBJECT_SIZE, 200,
              FALSE, "edge-touching on the left is a miss");

    check_hit(100, 200 + ASTEROID_HEIGHT,
              FALSE, "edge-touching below is a miss");

    check_hit(100, 200 - OBJECT_SIZE,
              FALSE, "edge-touching above is a miss");
}

/* Purpose: Checks two shots destroy two asteroids in one pass. */
static void test_two_hits_at_once(void)
{
    Model model;

    printf("\n== two hits at once ==\n");
    init_model(&model, 7);
    model_spawn_asteroid_at(&model, 100);
    model_spawn_asteroid_at(&model, 300);
    model.asteroids[0].y = 200;
    model.asteroids[1].y = 200;
    model_fire_shot(&model);
    model_fire_shot(&model);
    model.shots[0].x = 100;  model.shots[0].y = 196;
    model.shots[1].x = 300;  model.shots[1].y = 196;
    on_shot_hits_asteroid(&model);
    check(model.score.value == 200, "two shots, two asteroids: score 200");
    check(count_active_shots(&model) == 0, "both shots disappear");
    check(count_active_asteroids(&model) == 2, "two replacements spawn");
}

/* Purpose: Checks a hit on an asteroid that is not in slot 0. */
static void test_hit_in_later_slot(void)
{
    Model model;

    printf("\n== hit in a later slot ==\n");
    init_model(&model, 7);
    model_spawn_asteroid_at(&model, 10);
    model_spawn_asteroid_at(&model, 300);
    model.asteroids[1].y = 200;
    place_shot(&model, 300, 196);
    on_shot_hits_asteroid(&model);
    check(model.score.value == 100, "hit on a non-first slot scores");
    check(model.asteroids[0].active && model.asteroids[0].x == 10,
          "unhit asteroid in slot 0 is untouched");
}

/* Purpose: Checks one shot overlapping two asteroids hits only one. */
static void test_shot_overlapping_two(void)
{
    Model model;

    printf("\n== shot overlapping two asteroids ==\n");
    init_model(&model, 7);
    model_spawn_asteroid_at(&model, 100);
    model_spawn_asteroid_at(&model, 104);
    model.asteroids[0].y = 200;
    model.asteroids[1].y = 200;
    place_shot(&model, 102, 200);
    on_shot_hits_asteroid(&model);
    check(model.score.value == 100, "scores once");
    check(model.asteroids[1].active && model.asteroids[1].x == 104,
          "the second overlapped asteroid survives");
}

/* Purpose: Checks inactive shots and asteroids never collide. */
static void test_inactive_cannot_collide(void)
{
    Model model;

    printf("\n== inactive objects cannot collide ==\n");
    init_model(&model, 7);
    place_asteroid(&model, 100, 200);
    place_shot(&model, 100, 196);
    model.shots[0].active = FALSE;
    on_shot_hits_asteroid(&model);
    check(model.score.value == 0 && model.asteroids[0].active,
          "inactive shot cannot hit");

    init_model(&model, 7);
    place_asteroid(&model, 100, 200);
    place_shot(&model, 100, 196);
    model.asteroids[0].active = FALSE;
    on_shot_hits_asteroid(&model);
    check(model.score.value == 0 && model.shots[0].active,
          "inactive asteroid cannot be hit");
}

/* ------------------------------------------------------------------ */
/* Game over, pause, quit                                              */
/* ------------------------------------------------------------------ */

/*
 * Purpose: Puts one asteroid at height y, runs the game-over handler, and
 *          checks the result.
 * Input:   y - asteroid's top edge;  expect_over - expected game_over value
 *          description - what the case is
 */
static void check_ship_level(int y, BOOL expect_over, const char *description)
{
    Model model;

    init_model(&model, 1);
    place_asteroid(&model, 50, y);
    on_asteroid_reaches_ship_level(&model);
    check(model.game_over == expect_over, description);
}

/* Purpose: Checks the ship-level boundary for game over. */
static void test_game_over_boundary(void)
{
    printf("\n== game over boundary ==\n");

    check_ship_level(SHIP_START_Y - ASTEROID_HEIGHT - 1,
                     FALSE,
                     "asteroid just above ship level: not over");

    check_ship_level(SHIP_START_Y - ASTEROID_HEIGHT,
                     TRUE,
                     "asteroid reaching ship level: game over");

    check_ship_level(SHIP_START_Y - ASTEROID_HEIGHT + 1,
                     TRUE,
                     "asteroid past ship level: game over");
}

/* Purpose: Checks game over through the clock and that it is final. */
static void test_game_over_via_clock(void)
{
    Model model;
    int boundary = SHIP_START_Y - ASTEROID_HEIGHT;

    printf("\n== game over via clock ==\n");
    init_model(&model, 1);

    place_asteroid(&model, 50, boundary - ASTEROID_SPEED);

    on_clock_tick(&model);

    check(model.game_over,
          "clock tick cascades into game over");

    print_model("after game over", &model);

    on_clock_tick(&model);

    check(model.asteroids[0].y == boundary,
          "nothing moves after game over");

    on_shoot_request(&model);
    on_move_left_request(&model);

    check(count_active_shots(&model) == 0 &&
          model.ship.direction == 0,
          "input is ignored after game over");

    on_resume_request(&model);

    check(model.game_over,
          "game over cannot be undone by resume");
}

/* Purpose: Checks nothing moves or fires while paused. */
static void test_pause_freezes(void)
{
    Model model;

    printf("\n== pause ==\n");
    init_model(&model, 1);
    on_move_right_request(&model);
    place_asteroid(&model, 50, 100);
    on_pause_request(&model);
    check(model.paused, "pause request pauses");
    on_clock_tick(&model);
    check(model.ship.x == SHIP_START_X &&
          model.asteroids[0].y == 100 &&
          model.spawn_ticks == 0, "clock tick does nothing while paused");
    on_shoot_request(&model);
    on_move_left_request(&model);
    check(count_active_shots(&model) == 0 && model.ship.direction == 1,
          "shoot and move requests ignored while paused");
    on_stop_movement_request(&model);
    check(model.ship.direction == 0, "key release still works while paused");
}

/* Purpose: Checks resume, double pause, and resume when not paused. */
static void test_resume(void)
{
    Model model;

    printf("\n== resume ==\n");
    init_model(&model, 1);
    place_asteroid(&model, 50, 100);
    on_pause_request(&model);
    on_pause_request(&model);
    check(model.paused, "pausing twice leaves it paused");
    on_resume_request(&model);
    check(!model.paused, "resume request resumes");
    on_move_right_request(&model);
    on_clock_tick(&model);
    check(model.ship.x == SHIP_START_X + SHIP_SPEED &&
          model.asteroids[0].y == 100 + ASTEROID_SPEED,
          "objects move again after resume");
    on_resume_request(&model);
    check(!model.paused, "resume when not paused changes nothing");
}

/* Purpose: Checks resume is refused when the game is also over. */
static void test_resume_when_over(void)
{
    Model model;

    printf("\n== resume while over ==\n");
    init_model(&model, 1);
    on_pause_request(&model);
    model.game_over = TRUE;
    on_resume_request(&model);
    check(model.paused, "cannot resume while game is over");
}

/* Purpose: Checks quit works, even while paused, and is final. */
static void test_quit(void)
{
    Model model;

    printf("\n== quit ==\n");
    init_model(&model, 1);
    on_quit_request(&model);
    check(model.quit_requested, "quit request sets quit flag");
    on_move_right_request(&model);
    on_clock_tick(&model);
    check(model.ship.x == SHIP_START_X, "nothing moves after quit");

    init_model(&model, 1);
    on_pause_request(&model);
    on_quit_request(&model);
    check(model.quit_requested, "quit works while paused");
    on_resume_request(&model);
    check(model.paused, "cannot resume after quit");
}

/* ------------------------------------------------------------------ */
/* Clock-driven behaviour                                              */
/* ------------------------------------------------------------------ */

/* Purpose: Checks the one-per-second spawn timer. */
static void test_spawn_timer(void)
{
    Model model;
    int i;

    printf("\n== timed asteroid spawning ==\n");
    init_model(&model, 99);

    for (i = 0; i < SPAWN_INTERVAL_TICKS - 1; i++) {
        on_clock_tick(&model);
    }

    check(count_active_asteroids(&model) == 0,
          "no asteroid before spawn interval");

    on_clock_tick(&model);

    check(count_active_asteroids(&model) == 1,
          "asteroid appears at spawn interval");

    check(model.spawn_ticks == 0,
          "spawn counter resets");

    for (i = 0; i < SPAWN_INTERVAL_TICKS; i++) {
        on_clock_tick(&model);
    }

    check(count_active_asteroids(&model) == 2,
          "second asteroid appears at next interval");

    check(model.asteroids[0].y ==
          SPAWN_INTERVAL_TICKS * ASTEROID_SPEED,
          "first asteroid falls at correct speed");
}

/* Purpose: Checks pausing freezes the spawn counter, not resets it. */
static void test_pause_keeps_spawn_counter(void)
{
    Model model;
    int i;
    int partial_ticks = SPAWN_INTERVAL_TICKS / 2;

    printf("\n== pause and the spawn counter ==\n");
    init_model(&model, 1);

    for (i = 0; i < partial_ticks; i++) {
        on_clock_tick(&model);
    }

    on_pause_request(&model);

    for (i = 0; i < 100; i++) {
        on_clock_tick(&model);
    }

    check(model.spawn_ticks == partial_ticks,
          "pause freezes the spawn counter");

    on_resume_request(&model);

    for (i = partial_ticks;
         i < SPAWN_INTERVAL_TICKS - 1; i++) {
        on_clock_tick(&model);
    }

    check(count_active_asteroids(&model) == 0,
          "no spawn before required running ticks");

    on_clock_tick(&model);

    check(count_active_asteroids(&model) == 1,
          "spawn occurs at required running ticks");
}

/* Purpose: Checks a shot is shot down through ordinary clock ticks. */
static void test_shoot_down_via_clock(void)
{
    Model model;
    int i;

    printf("\n== shoot down via clock ==\n");
    init_model(&model, 3);
    place_asteroid(&model, 316, 100);
    on_shoot_request(&model);
    for (i = 0; i < 100 && model.score.value == 0; i++) {
        on_clock_tick(&model);
    }
    check(model.score.value == 100, "asteroid shot down through clock ticks");
    check(count_active_shots(&model) == 0, "shot is gone after the hit");
    check(!model.game_over, "game continues");
}

/* Purpose: Checks a shot reaching the top is removed in the same tick. */
static void test_clock_removes_shot(void)
{
    Model model;

    printf("\n== clock removes shot at top ==\n");
    init_model(&model, 1);
    place_shot(&model, 100, 4);
    on_clock_tick(&model);
    check(!model.shots[0].active, "clock tick cascades to shot leaving screen");
}

/* Purpose: Checks the ship stays put on the edge over a long run. */
static void test_long_run(void)
{
    Model model;
    int i;

    printf("\n== long run ==\n");
    init_model(&model, 1);

    on_move_right_request(&model);

    for (i = 0; i < 250; i++) {
        on_move_ship_tick(&model);
    }

    check(model.ship.x == SCREEN_WIDTH - SHIP_WIDTH &&
          !model.game_over,
          "ship stays on right edge over a long run");
}

/* ------------------------------------------------------------------ */
/* Inactive objects, loops, initialization                             */
/* ------------------------------------------------------------------ */

/* Purpose: Checks inactive shots and asteroids do not move or end the game. */
static void test_inactive_movement(void)
{
    Shot shot;
    Asteroid asteroid;

    printf("\n== inactive objects ==\n");
    init_shot(&shot);
    shot.y = 50;
    move_shot(&shot);
    check(shot.y == 50, "inactive shot does not move");
    init_asteroid(&asteroid);
    asteroid.y = 50;
    move_asteroid(&asteroid);
    check(asteroid.y == 50, "inactive asteroid does not move");
    asteroid.y = 380;
    check(!asteroid_reached_level(&asteroid, 384),
          "inactive asteroid never reaches ship level");
}

/* Purpose: Checks the shot loop handles several shots (0, some, all). */
static void test_several_shots_leave(void)
{
    Model model;

    printf("\n== several shots leaving ==\n");
    init_model(&model, 1);
    model_fire_shot(&model);
    model_fire_shot(&model);
    model_fire_shot(&model);
    model.shots[0].y = 0;
    model.shots[1].y = 0;
    model.shots[2].y = 100;
    on_shot_leaves_screen(&model);
    check(!model.shots[0].active && !model.shots[1].active &&
          model.shots[2].active, "only the shots at the top vanish");
}

/* Purpose: Checks the asteroid loop finds one at ship level among several. */
static void test_several_asteroids_game_over(void)
{
    Model model;

    printf("\n== several asteroids and game over ==\n");
    init_model(&model, 1);
    model_spawn_asteroid_at(&model, 10);
    model_spawn_asteroid_at(&model, 20);
    model_spawn_asteroid_at(&model, 30);
    on_asteroid_reaches_ship_level(&model);
    check(!model.game_over, "three asteroids, none at ship level: not over");
    model.asteroids[2].y = SHIP_START_Y - ASTEROID_HEIGHT;
    on_asteroid_reaches_ship_level(&model);
    check(model.game_over, "only the last asteroid at ship level ends game");
}

/* Purpose: Checks every handler is harmless on an empty model. */
static void test_empty_model_handlers(void)
{
    Model model;

    printf("\n== empty model ==\n");
    init_model(&model, 1);
    on_shot_hits_asteroid(&model);
    on_shot_leaves_screen(&model);
    on_asteroid_reaches_ship_level(&model);
    on_move_shots_tick(&model);
    on_move_asteroids_tick(&model);
    check(model.score.value == 0 && !model.game_over &&
          count_active_shots(&model) == 0, "handlers do nothing");
}

/* Purpose: Checks init_model clears every field of a heavily used model. */
static void test_init_model_resets(void)
{
    Model model;

    printf("\n== re-initialization ==\n");
    init_model(&model, 1);
    on_shoot_request(&model);
    model_spawn_asteroid_at(&model, 50);
    model.score.value = 500;
    model.paused = TRUE;
    model.game_over = TRUE;
    model.quit_requested = TRUE;
    model.spawn_ticks = 33;
    init_model(&model, 1);
    check(model.score.value == 0 && !model.paused && !model.game_over &&
          !model.quit_requested && model.spawn_ticks == 0 &&
          count_active_shots(&model) == 0 &&
          count_active_asteroids(&model) == 0,
          "init_model fully resets a used model");
}

/* ------------------------------------------------------------------ */
/* Score                                                               */
/* ------------------------------------------------------------------ */

/* Purpose: Checks score text for zero, typical, and largest values. */
static void test_score_text(void)
{
    Score score;
    char text[20];

    printf("\n== score text ==\n");
    init_score(&score);
    format_score_text(&score, text);
    check(strcmp(text, "SCORE: 0") == 0, "zero formats as SCORE: 0");
    add_points(&score, 100);
    format_score_text(&score, text);
    check(strcmp(text, "SCORE: 100") == 0, "100 formats correctly");
    score.value = 12300;
    format_score_text(&score, text);
    check(strcmp(text, "SCORE: 12300") == 0, "12300 formats correctly");
    score.value = 4294967295UL;
    format_score_text(&score, text);
    check(strcmp(text, "SCORE: 4294967295") == 0, "max 32-bit value formats");
}

/* Purpose: Checks repeated awards add up. */
static void test_score_accumulates(void)
{
    Score score;
    int i;

    printf("\n== score accumulation ==\n");
    init_score(&score);
    for (i = 0; i < 10; i++) {
        add_points(&score, 100);
    }
    check(score.value == 1000, "ten 100-point awards add up to 1000");
}

/* ------------------------------------------------------------------ */
/* Scripted session: prints every property after every action          */
/* ------------------------------------------------------------------ */

/*
 * Purpose: Runs one clock tick and prints the whole model afterward.
 * Input:   model - the model to tick;  tick_number - shown in the output
 */
static void tick_and_print(Model *model, int tick_number)
{
    on_clock_tick(model);
    printf("-- clock tick %d occurred --\n", tick_number);
    print_model("state after tick", model);
}

/* Purpose: Scripted part 1: move right for three ticks, then stop. */
static void session_move(Model *model)
{
    int tick;

    on_move_right_request(model);
    print_model("after move-right request", model);
    for (tick = 1; tick <= 3; tick++) {
        tick_and_print(model, tick);
    }
    check(model->ship.x == SHIP_START_X + 3 * SHIP_SPEED,
        "session: ship moved 3 ticks right");
    on_stop_movement_request(model);
    print_model("after stop-movement request", model);
}

/* Purpose: Scripted part 2: fire at an asteroid and tick until it is hit. */
static void session_shoot(Model *model)
{
    int tick;

    on_shoot_request(model);
    print_model("after shoot request", model);
    model_spawn_asteroid_at(model, model->ship.x);
    model->asteroids[0].y = 330;
    print_model("asteroid placed above the shot", model);
    for (tick = 4; tick <= 24 && model->score.value == 0; tick++) {
        tick_and_print(model, tick);
    }
    check(model->score.value == 100, "session: shot destroyed the asteroid");
}

/* Purpose: Runs the scripted session, printing state after every action. */
static void test_scripted_session(void)
{
    Model model;

    printf("\n== scripted session ==\n");
    init_model(&model, 11);
    print_model("initial placement", &model);
    session_move(&model);
    session_shoot(&model);
}

/* Purpose: Runs the ship and shot tests. */
static void run_ship_and_shot_tests(void)
{
    test_initial_state();
    test_ship_movement();
    test_ship_left_edge();
    test_ship_right_edge();
    test_shooting_basic();
    test_shooting_limits();
    test_shot_rises();
    test_shot_top_boundary();
}

/* Purpose: Runs the asteroid, random-number and collision tests. */
static void run_asteroid_and_collision_tests(void)
{
    test_asteroid_spawn_position();
    test_asteroid_capacity();
    test_random_range();
    test_random_repeatable();
    test_direct_hit();
    test_collision_boundaries();
    test_two_hits_at_once();
    test_hit_in_later_slot();
    test_shot_overlapping_two();
    test_inactive_cannot_collide();
}

/* Purpose: Runs the game-over, pause and quit tests. */
static void run_game_state_tests(void)
{
    test_game_over_boundary();
    test_game_over_via_clock();
    test_pause_freezes();
    test_resume();
    test_resume_when_over();
    test_quit();
}

/* Purpose: Runs the clock-driven, loop, re-initialization and score tests. */
static void run_clock_loop_and_score_tests(void)
{
    test_spawn_timer();
    test_pause_keeps_spawn_counter();
    test_shoot_down_via_clock();
    test_clock_removes_shot();
    test_long_run();
    test_inactive_movement();
    test_several_shots_leave();
    test_several_asteroids_game_over();
    test_empty_model_handlers();
    test_init_model_resets();
    test_score_text();
    test_score_accumulates();
}

/*
 * Purpose: Runs all model and event tests, followed by the scripted gameplay session.
 * Input:   None.
 * Output:  Prints the total number of tests and failures. Returns the failure count.
 */
int main(void)
{
    run_ship_and_shot_tests();
    run_asteroid_and_collision_tests();
    run_game_state_tests();
    run_clock_loop_and_score_tests();
    test_scripted_session();

    printf("\n%d tests run, %d failed\n", tests_run, tests_failed);
    return tests_failed;
}
