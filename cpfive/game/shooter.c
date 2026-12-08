/*
 * File:        shooter.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Runs Shooter with clock-driven updates and double buffering.
 */

#include <osbind.h>
#include <stdio.h>
#include "model.h"
#include "input.h"
#include "asynch.h"
#include "synch.h"
#include "renderer.h"
#include "raster.h"
#include "psg.h"
#include "music.h"
#include "effects.h"
#include "menu.h"

#define SCREEN_BYTES 32000UL
#define SCREEN_ALIGN 256UL
#define GAME_TICK_INTERVAL 4UL

/* Each screen has its own previous model for selective erasure. */
typedef struct {
    UINT8 *base;
    Model previous;
    BOOL valid;
} Frame;

typedef struct {
    Model model;
    BOOL shoot_requested;
    BOOL restart_requested;
    UINT32 pending_ticks;
} Game;

static UINT8 second_screen[SCREEN_BYTES + SCREEN_ALIGN - 1UL];
static Frame frames[2];

/*
 * Reads the protected clock and restores the original privilege mode.
 */
static UINT32 get_time(void)
{
    long old_ssp;
    UINT32 now;

    old_ssp = Super(0L);
    now = *(volatile UINT32 *)0x462L;
    Super(old_ssp);

    return now;
}

/*
 * Returns a 256-byte aligned address within static screen storage.
 */
static UINT8 *aligned_screen(void)
{
    UINT32 address;

    address = (UINT32)second_screen;

    return (UINT8 *)((address + 255UL) & ~255UL);
}

/*
 * Records keyboard requests without immediately changing positions or shot slots.
 */
static void handle_input(Game *game, char key)
{
    Model *model = &game->model;

    if (key == 'a' || key == 'A')
        on_move_left_request(model);

    else if (key == 'd' || key == 'D')
        on_move_right_request(model);

    else if (key == 's' || key == 'S')
        on_stop_movement_request(model);

    else if (key == ' ' && model_is_running(model))
        game->shoot_requested = TRUE;

    else if (key == 'p' || key == 'P') {
    if (model->paused) {
        on_resume_request(model);

        if (model_is_running(model))
            start_music();
    }
    else if (model_is_running(model)) {
        on_pause_request(model);
        stop_music();
        stop_effects();
    }
}

    else if ((key == 'r' || key == 'R') && model->game_over)
        game->restart_requested = TRUE;
        
    else if (key == 27)
        on_quit_request(model);
}

/*
 * Resets the game model, screen history and sound
 * when the player requests a restart.
 */
static void restart_game(Game *game)
{
    stop_sound();

    init_model(&game->model, get_time());

    game->shoot_requested = FALSE;
    game->restart_requested = FALSE;
    game->pending_ticks = 0;

    frames[0].valid = FALSE;
    frames[1].valid = FALSE;

    start_music();
}

/*
 * Processes pending input and advances the model
 * according to the elapsed VBL clock ticks.
 */
static void update_game(Game *game, UINT32 elapsed)
{
    if (game->restart_requested) {
        restart_game(game);
        return;
    }

    if (game->shoot_requested)
        on_shoot_request(&game->model);

    game->shoot_requested = FALSE;

    if (!model_is_running(&game->model)) {
        game->pending_ticks = 0;
        return;
    }

    game->pending_ticks += elapsed;

    while (game->pending_ticks >= GAME_TICK_INTERVAL &&
           model_is_running(&game->model)) {

        game->pending_ticks -= GAME_TICK_INTERVAL;

        on_clock_tick(&game->model);
    }

    if (game->model.game_over)
        stop_music();
}

/*
 * Clears a rectangular object footprint using the raster library's row/column convention.
 */
static void erase_object(UINT8 *base, int x, int y,
                         int w, int h)
{
    clear_region((UINT32 *)base, y, x,
                 (UINT16)h, (UINT16)w);
}

/*
 * Erases previous object footprints instead of clearing the entire framebuffer.
 */
static void erase_previous(Frame *frame)
{
    const Model *old = &frame->previous;
    UINT8 *base = frame->base;
    int i;

    erase_object(base, old->ship.x, old->ship.y,
                 old->ship.width, old->ship.height);

    for (i = 0; i < MAX_SHOTS; i++)
        if (old->shots[i].active)
            erase_object(base,
                         old->shots[i].x,
                         old->shots[i].y,
                         old->shots[i].width,
                         old->shots[i].height);

    for (i = 0; i < MAX_ASTEROIDS; i++)
        if (old->asteroids[i].active)
            erase_object(base,
                         old->asteroids[i].x,
                         old->asteroids[i].y,
                         old->asteroids[i].width,
                         old->asteroids[i].height);

    erase_object(base, old->score.x, old->score.y,
                 old->score.width * 2,
                 old->score.height * 2);

    if (old->game_over)
        erase_object(base, 160, 152, 320, 88);
    else if (old->paused)
        erase_object(base, 296, 192, 48, 8);
}

/*
 * Updates the selected screen and saves its model for the next time that framebuffer is used.
 */
static void draw_frame(Frame *frame, const Model *model)
{
    if (frame->valid)
        erase_previous(frame);
    else
        clear_screen((UINT32 *)frame->base);

    render(model, frame->base);

    frame->previous = *model;
    frame->valid = TRUE;
}

/*
 * Schedules a physical screen buffer flip and waits for the next vertical blank.
 */
static void show_frame(Frame *frame)
{
    Setscreen((void *)-1L, (void *)frame->base, -1);

    Vsync();
}

/*
 * Updates background music while the game is running.
 */
static void update_game_music(const Game *game,
                              UINT32 elapsed)
{
    if (model_is_running(&game->model))
        update_music(elapsed);
}

/*
 * Runs the main game loop.
 * Polls keyboard input and the system clock independently. Updates and renders the game only when the clock advances.
 */
/*
 * Runs the main game loop using elapsed VBL ticks,
 * keyboard input, music and double buffering.
 */
static void run_game(Game *game)
{
    int back = 1;
    UINT32 previous, current, elapsed;

    draw_frame(&frames[0], &game->model);

    enable_effects(TRUE);
    start_music();

    previous = get_time();

    while (!game->model.quit_requested) {

        while (has_input() && !game->model.quit_requested)
            handle_input(game, get_input());

        current = get_time();

        if (current != previous &&
            !game->model.quit_requested) {

            elapsed = current - previous;
            previous = current;

            update_game(game, elapsed);
            update_game_music(game, elapsed);

            draw_frame(&frames[back], &game->model);
            show_frame(&frames[back]);

            back = 1 - back;
        }
    }

    stop_music();
    enable_effects(FALSE);
    stop_sound();
}

/*
 * Initializes the game and restores the original physical screen when the game exits.
 * Returns: 0 on normal exit.; 1 if the screen resolution is unsupported.
 * Requires Atari ST high resolution (640x400).
 */
/*
 * Initializes the screen, displays the main menu,
 * runs the game and restores the original screen.
 */
int main(void)
{
    Game game;

    if (Getrez() != 2) {
        printf("Shooter requires ST high resolution (640x400).\n");
        return 1;
    }

    frames[0].base = (UINT8 *)Physbase();
    frames[1].base = aligned_screen();

    frames[0].valid = FALSE;
    frames[1].valid = FALSE;

    stop_sound();

    if (show_menu(frames[0].base)) {

        init_model(&game.model, get_time());

        game.shoot_requested = FALSE;
        game.restart_requested = FALSE;
        game.pending_ticks = 0;

        run_game(&game);
    }

    stop_sound();

    show_frame(&frames[0]);
    clear_screen((UINT32 *)frames[0].base);

    return 0;
}
