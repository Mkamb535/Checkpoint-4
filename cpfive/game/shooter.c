/*
 * File:        shooter.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Runs Shooter with clock-driven updates and double buffering.
 */

#include <osbind.h>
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
#include "isr.h"
#include "vbl.h"
#include "ikbd.h"

extern void write_video_base(UINT32 address);

#define SCREEN_BYTES 32000UL
#define SCREEN_ALIGN 256UL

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
static Game game;
static Model render_snapshot;
static volatile BOOL quit_game = FALSE;
static UINT32 game_seed = 1UL;
static UINT16 fire_ticks = 0;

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
    stop_effects();

    game_seed++;

    init_model(&game->model, game_seed);

    game->shoot_requested = FALSE;
    game->restart_requested = FALSE;
    game->pending_ticks = 0;

    fire_ticks = 0;

    start_music();
}

/*
 * Processes pending input and advances the model
 * according to elapsed VBL ticks.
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
 * Generates repeated shooting requests while
 * the spacebar is held down.
 */
static void update_auto_fire(Game *game)
{
    if (!model_is_running(&game->model) ||
        !key_is_down(KEY_SPACE)) {

        fire_ticks = 0;
        return;
    }

    fire_ticks++;

    if (fire_ticks >= 8) {

        game->shoot_requested = TRUE;
        fire_ticks = 0;
    }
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
 * Schedules a framebuffer flip and clears
 * the current render request.
 */
static void show_frame(Frame *frame)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    write_video_base((UINT32)frame->base);

    render_request = FALSE;

    restore_interrupts(old_sr);
    Super(old_ssp);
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
 * Performs game updates once per vertical blank.
 * Called from the custom VBL ISR.
 */
static void game_vbl_handler(void)
{
    if (game.model.quit_requested) {
        quit_game = TRUE;
        return;
    }

    update_effects();
    update_auto_fire(&game);
    update_game(&game, 1UL);
    update_game_music(&game, 1UL);
}

/*
 * Processes keyboard input without allowing
 * concurrent VBL updates to the game model.
 */
static void process_game_input(char key)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    handle_input(&game, key);

    if (game.model.quit_requested)
        quit_game = TRUE;

    restore_interrupts(old_sr);
    Super(old_ssp);
}

/*
 * Copies the game model for rendering without
 * concurrent modifications from the VBL ISR.
 */
static void capture_model(void)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    render_snapshot = game.model;

    restore_interrupts(old_sr);
    Super(old_ssp);
}

/*
 * Runs the interrupt-driven main game loop.
 */
static void run_game(void)
{
    int back;

    quit_game = FALSE;

    frames[0].valid = FALSE;
    frames[1].valid = FALSE;

    if (get_video_base() == (UINT16 *)frames[0].base)
        back = 1;
    else
        back = 0;

    enable_effects(TRUE);

    start_music();

    set_vbl_handler(game_vbl_handler);

    while (!quit_game) {

        while (has_input() && !quit_game)
            process_game_input(get_input());

        if (render_request && !quit_game) {

            capture_model();

            draw_frame(&frames[back],
                       &render_snapshot);

            show_frame(&frames[back]);

            back = 1 - back;
        }
    }

    set_vbl_handler(0);

    stop_music();

    enable_effects(FALSE);

    stop_sound();
}

/*
 * Checks whether the Atari ST is operating
 * in monochrome high-resolution mode.
 */
static BOOL high_resolution(void)
{
    long old_ssp;
    UINT8 resolution;

    volatile UINT8 *video_mode =
        (volatile UINT8 *)0xFF8260UL;

    old_ssp = Super(0L);

    resolution = *video_mode;

    Super(old_ssp);

    return (resolution & 0x03) == 2;
}

/*
 * Initializes the hardware, displays the menu,
 * runs the game and restores the original
 * hardware state before exiting.
 */
int main(void)
{
    UINT16 *original_screen;

    if (!high_resolution())
        return 1;

    original_screen = get_video_base();

    frames[0].base = (UINT8 *)original_screen;
    frames[1].base = aligned_screen();

    frames[0].valid = FALSE;
    frames[1].valid = FALSE;

    stop_sound();

    install_ikbd();

    install_vbl();

    if (show_menu(frames[0].base,
                  frames[1].base)) {

        init_model(&game.model, game_seed);

        game.shoot_requested = FALSE;
        game.restart_requested = FALSE;
        game.pending_ticks = 0;

        run_game();
    }

    set_vbl_handler(0);

    stop_sound();

    show_frame(&frames[0]);

    /*
     * Wait for the hardware to reload the
     * original framebuffer address.
     */
    while (!render_request)
        ;

    uninstall_ikbd();

    uninstall_vbl();

    clear_screen((UINT32 *)original_screen);

    return 0;
}
