/*
 * File:        renderer.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 * 
 * Purpose:     Implements the rendering functions that display the game model on the Atari ST
 *              screen. Draws the ship, shots, asteroids, score, pause message, and game-over message.
 *
 * Notes:       Uses the raster library to draw 8x8 bitmaps and text directly into the framebuffer.
 *              Bitmap data uses one byte per row, with the most significant bit on the left.
 *
 *              The render() function draws the complete game state but does not clear the screen.
 */
#include "renderer.h"
#include "raster.h"
#include "font.h"

#define MESSAGE_ROW        192
#define PAUSE_MESSAGE_COL  296
#define OVER_MESSAGE_COL   248
#define OVER_MESSAGE_ROW   152
#define RESTART_ROW        192
#define RESTART_COL        176
#define EXIT_ROW           224
#define EXIT_COL           184
#define SCORE_TEXT_SIZE    20
#define LARGE_FONT_COUNT   95

static UINT16 large_font[LARGE_FONT_COUNT][16];
static BOOL large_font_ready[LARGE_FONT_COUNT];

static const UINT16 ship_bitmap[SHIP_HEIGHT] = {
    0x0180,
    0x0180,
    0x03C0,
    0x03C0,
    0x07E0,
    0x07E0,
    0x07E0,
    0x0FF0,
    0x0FF0,
    0x2FF4,
    0x6FF6,
    0xFFFF,
    0xFFFF,
    0xF3CF,
    0xC303,
    0xC303
};

static const UINT8 shot_bitmap[OBJECT_SIZE] = {
    0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18
};

static const UINT16 asteroid_bitmap[ASTEROID_HEIGHT] = {
    0x07E0,
    0x1FF8,
    0x3FFC,
    0x7FFE,
    0x7FFE,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0x7FFE,
    0x7FFE,
    0x3FFC,
    0x1FF8,
    0x07E0
};

static char pause_text[]     = "PAUSED";
static char game_over_text[] = "GAME OVER";
static char restart_text[]   = "PRESS R TO RESTART";
static char exit_text[]      = "PRESS ESC TO EXIT";

/*
 * Function: plot_large_character
 * Purpose:  Draws a character at twice its original font size.
 * Details:  The function first checks if the character is printable or not.
 *           If it is then, it calculates the character's index inside of the
 *           font array, by subtracting its ASCII value from it. It then 
 *           checks if the enlarged bitmap has already been generated or not,
 *           if it hasn't the function then gets the memory address of the 
 *           character, and then it iterates through the bitmap using loops 
 *           to enlarge the character. Once the enlargement is done, the 
 *           large_font_ready for the index is set to TRUE, so the large
 *           character can be reused.
 * Input:    UINT8 *base - framebuffer
 *           int row - horizontal position on the screen
 *           int col - vertical position on the screen 
 *           char ch - character to draw.
 */
static void plot_large_character(UINT8 *base, int row,
                                 int col, char ch)
{
    const UINT8 *glyph;
    UINT16 expanded;
    int i, j, index;

    if (!IS_PRINTABLE(ch))
        return;

    index = ch - ' ';

    if (!large_font_ready[index]) {
        glyph = GLYPH_START(ch);

        for (i = 0; i < FONT_HEIGHT; i++) {
            expanded = 0;

            for (j = 0; j < 8; j++) {
                expanded <<= 2;

                if (glyph[i] & (0x80 >> j))
                    expanded |= 0x0003;
            }

            large_font[index][i * 2] = expanded;
            large_font[index][i * 2 + 1] = expanded;
        }

        large_font_ready[index] = TRUE;
    }

    plot_16bit_bitmap((UINT16 *)base, row, col,
                      large_font[index], 16);
}

/*
 * Function: plot_large_string
 * Purpose:  Draws a string using 16x16 characters.
 * Input:    UINT8 *base - framebuffer; 
 *           int row and col - screen position;
 *           const char text - string to draw.
 */
static void plot_large_string(UINT8 *base, int row,
                              int col, const char *text)
{
    while (*text != '\0') {
        plot_large_character(base, row, col, *text);

        col += 16;
        text++;
    }
}

/*
 * Function: render_ship
 * Purpose:  Draws the ship using its 16x16 bitmap.
 * Input:    const Ship *ship - pointer to the ship to draw
 *           UINT8 base - pointer to the framebuffer.
 * Output:   Void - Draws the ship at its current position. No return value.
 */
void render_ship(const Ship *ship, UINT8 *base)
{
    plot_16bit_bitmap((UINT16 *)base, ship->y, ship->x,
                      ship_bitmap, ship->height);
}

/*
 * Function: render_shot
 * Purpose:  Draws one shot.
 * Input:    const Shot *shot - the shot to draw
 *           UINT8 *base - frame buffer start
 */
void render_shot(const Shot *shot, UINT8 *base)
{
    plot_8bit_bitmap(base, shot->y, shot->x, shot_bitmap, shot->height);
}

/*
 * Function: render_asteroid
 * Purpose:  Draws one asteroid.
 * Input:    const Asteroid *asteroid - the asteroid to draw
 *           UINT8 *base - frame buffer start
 */
void render_asteroid(const Asteroid *asteroid, UINT8 *base)
{
    plot_16bit_bitmap((UINT16 *)base, asteroid->y, asteroid->x,
                      asteroid_bitmap, asteroid->height);
}


/*
 * Function: render_score
 * Purpose:  Draws "SCORE: <value>" at the score's position.
 * Input:    const Score *score - the score to draw
 *           UINT8 *base - frame buffer start
 */
void render_score(const Score *score, UINT8 *base)
{
    char text[SCORE_TEXT_SIZE];

    format_score_text(score, text);
    plot_large_string(base, score->y, score->x, text);
}

/*
 * Function: render_pause_message 
 * Purpose:  Draws the PAUSED message in the middle of the screen.
 * Input:    UINT8 *base - frame buffer start
 */
void render_pause_message(UINT8 *base)
{
    plot_string(base, MESSAGE_ROW, PAUSE_MESSAGE_COL, pause_text);
}

/*
 * Function: render_game_over_message
 * Purpose:  Draws the GAME OVER message in the middle of the screen.
 * Input:    UINT8 *base - frame buffer start
 */
void render_game_over_message(UINT8 *base)
{
    plot_large_string(base, OVER_MESSAGE_ROW,
                      OVER_MESSAGE_COL, game_over_text);

    plot_large_string(base, RESTART_ROW,
                      RESTART_COL, restart_text);

    plot_large_string(base, EXIT_ROW,
                      EXIT_COL, exit_text);
}

/*
 * Function: render_all_shots
 * Purpose:  Draws all active shots in the shot array.
 * Input:    const Shot *shots - array containing MAX_SHOTS entries
 *           UINT *base - pointer to the framebuffer.
 * Output:   Void - Draws active shots at their current positions. 
 *                  Inactive shots are skipped. No return value.
 */
static void render_all_shots(const Shot *shots, UINT8 *base)
{
    int i;

    for (i = 0; i < MAX_SHOTS; i++) {
        if (shots[i].active) {
            render_shot(&shots[i], base);
        }
    }
}

/*
 * Function: render_all_asteroids
 * Purpose:  Draws all active asteroids in the asteroid array.
 * Input:    const Asteroid *asteroids - array containing MAX_ASTEROIDS entries
 *           UINT8 *base - pointer to the framebuffer.
 * Output:   Void -Draws active asteroids at their current positions.
 *           Inactive asteroids are skipped. No return value.
 */
static void render_all_asteroids(const Asteroid *asteroids, UINT8 *base)
{
    int i;

    for (i = 0; i < MAX_ASTEROIDS; i++) {
        if (asteroids[i].active) {
            render_asteroid(&asteroids[i], base);
        }
    }
}

/*
 * Function: render
 * Purpose:  Renders one complete frame using the current game model. Draws the score, ship, active shots,
 *           active asteroids, and any game status message.
 * Input:    const Model *model - pointer to the current game state
 *           UINT8 *base - pointer to the framebuffer.
 * Output:   Void - Updates the framebuffer with the game objects and applicable status message. No return value.
 * Notes:    Displays GAME OVER when the game has ended, otherwise displays PAUSED when paused.
 *           Does not clear the framebuffer before drawing.
 */
void render(const Model *model, UINT8 *base)
{
    render_score(&model->score, base);
    render_ship(&model->ship, base);
    render_all_shots(model->shots, base);
    render_all_asteroids(model->asteroids, base);

    if (model->game_over) {
        render_game_over_message(base);
    } else if (model->paused) {
        render_pause_message(base);
    }
}
