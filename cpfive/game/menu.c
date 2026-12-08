/*
 * File:        menu.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Displays the splash screen and handles
 *          keyboard-based menu selection.
 */

#include "menu.h"
#include "raster.h"
#include "input.h"
#include "font.h"

#define BUTTON_X      208
#define BUTTON_WIDTH  224
#define BUTTON_HEIGHT 40

static const UINT16 menu_ship[16] = {
    0x0180, 0x0180, 0x03C0, 0x03C0,
    0x07E0, 0x07E0, 0x07E0, 0x0FF0,
    0x0FF0, 0x2FF4, 0x6FF6, 0xFFFF,
    0xFFFF, 0xF3CF, 0xC303, 0xC303
};

/* Draws one character at twice its normal size. */
static void draw_large_char(UINT8 *base, int row,
                            int col, char ch)
{
    UINT16 bitmap[16];
    UINT16 expanded;
    const UINT8 *glyph;
    int i;
    int j;

    if (!IS_PRINTABLE(ch))
        return;

    glyph = GLYPH_START(ch);

    for (i = 0; i < FONT_HEIGHT; i++) {
        expanded = 0;

        for (j = 0; j < 8; j++) {
            expanded <<= 2;

            if (glyph[i] & (0x80 >> j))
                expanded |= 3;
        }

        bitmap[i * 2] = expanded;
        bitmap[i * 2 + 1] = expanded;
    }

    plot_16bit_bitmap((UINT16 *)base,
                      row, col, bitmap, 16);
}

/* Draws a string using enlarged characters. */
static void draw_large_text(UINT8 *base, int row,
                            int col, const char *text)
{
    while (*text != '\0') {
        draw_large_char(base, row, col, *text);
        col += 16;
        text++;
    }
}

/* Draws a rectangular menu button. */
static void draw_button(UINT8 *base, int row,
                        int text_col, char *text)
{
    plot_rectangle((UINT32 *)base, row, BUTTON_X,
                   BUTTON_HEIGHT, BUTTON_WIDTH);

    plot_string(base, row + 16, text_col, text);
}

/* Draws decorative background stars. */
static void draw_stars(UINT8 *base)
{
    plot_pixel(base, 54, 52);
    plot_pixel(base, 108, 123);
    plot_pixel(base, 70, 550);
    plot_pixel(base, 180, 580);
    plot_pixel(base, 240, 64);
    plot_pixel(base, 310, 540);
    plot_pixel(base, 345, 130);
    plot_pixel(base, 48, 480);
    plot_pixel(base, 156, 72);
    plot_pixel(base, 352, 584);
}

/* Draws the complete welcome screen. */
static void draw_menu(UINT8 *base)
{
    clear_screen((UINT32 *)base);

    plot_rectangle((UINT32 *)base, 8, 8, 384, 624);

    draw_stars(base);

    draw_large_text(base, 72, 264, "SHOOTER");

    plot_string(base, 112, 256, "DEFEND YOUR SHIP");

    plot_16bit_bitmap((UINT16 *)base,
                      152, 312, menu_ship, 16);

    draw_button(base, 200, 264, "1 - ONE PLAYER");
    draw_button(base, 256, 288, "Q - QUIT");

    plot_string(base, 320, 212,
                "A: LEFT  D: RIGHT  S: STOP");

    plot_string(base, 340, 228,
                "SPACE: FIRE  P: PAUSE");

    plot_string(base, 368, 284, "COMP 2659");
}

/*
 * Displays the main menu.
 * Returns TRUE to start a game or FALSE to quit.
 */
BOOL show_menu(UINT8 *base)
{
    char key;

    draw_menu(base);

    while (TRUE) {
        if (has_input()) {
            key = get_input();

            if (key == '1' || key == 13)
                return TRUE;

            if (key == 'q' || key == 'Q' || key == 27)
                return FALSE;
        }
    }
}