/*
 * File:        menu.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose: Displays the splash screen and handles
 *          mouse and keyboard-based menu selection.
 */

#include "menu.h"
#include "raster.h"
#include "input.h"
#include "font.h"
#include "vbl.h"
#include "isr.h"
#include <osbind.h>

#define BUTTON_X      208
#define BUTTON_WIDTH  224
#define BUTTON_HEIGHT 40
#define PLAY_BUTTON_Y 200
#define QUIT_BUTTON_Y 256

static const UINT16 menu_ship[16] = {
    0x0180, 0x0180, 0x03C0, 0x03C0,
    0x07E0, 0x07E0, 0x07E0, 0x0FF0,
    0x0FF0, 0x2FF4, 0x6FF6, 0xFFFF,
    0xFFFF, 0xF3CF, 0xC303, 0xC303
};

static const UINT16 mouse_pointer[16] = {
    0x8000,
    0xC000,
    0xE000,
    0xF000,
    0xF800,
    0xFC00,
    0xFE00,
    0xFF00,
    0xFF80,
    0xFC00,
    0xDC00,
    0x8E00,
    0x0E00,
    0x0700,
    0x0700,
    0x0000
};

typedef struct {
    UINT8 pixels[16][3];
    int row;
    int col;
    BOOL valid;
} CursorBackground;

typedef struct {
    MouseState mouse;
    CursorBackground backgrounds[2];
    UINT8 *buffers[2];
    UINT8 previous_buttons;
    int back_index;
} MenuState;

/*
 * Function: draw_large_char
 * Purpose:  Draws a character at twice its original font size.
 * Details:  The function first checks if the character is printable or not.
 *           If it is then, it retrieves the character from the font table.
 *           Then it goes through each row of the character bitmap gotten 
 *           from the font table, and expands the character, effectively
 *           increasing its size. Lastly the character is plotted to the screen.
 * Input:    UINT8 *base - framebuffer
 *           int row - vertical position on the screen
 *           int col - horizontal position on the screen 
 *           char ch - character to draw.
 */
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

/*
 * Function: draw_large_text
 * Purpose:  Draws a string using enlarged characters
 * Input:    UINT8 *base - framebuffer
 *           int row - vertical position on the screen
 *           int col - horizontal position on the screen 
 *           const char *text - pointer to the string that 
 *                              needs to be plotted
 */
static void draw_large_text(UINT8 *base, int row,
                            int col, const char *text)
{
    while (*text != '\0') {
        draw_large_char(base, row, col, *text);
        col += 16;
        text++;
    }
}

/*
 * Function: draw_button
 * Purpose:  Draws a rectangular menu button.
 * Input:    UINT8 *base - screen memory
 *           int row - vertical position of the button
 *           int text_col - horizontal position of the label
 *           char *text - pointer to the string inside the button
 */
static void draw_button(UINT8 *base, int row,
                        int text_col, char *text)
{
    plot_rectangle((UINT32 *)base, row, BUTTON_X,
                   BUTTON_HEIGHT, BUTTON_WIDTH);

    plot_string(base, row + 16, text_col, text);
}

/*
 * Function: draw_stars
 * Purpose:  Draws decorative background stars
 * Input:    UINT8 *base - screen memory
 */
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

/*
 * Function: draw_menu
 * Purpose:  Draws the complete welcome screen.
 * Input:    UINT8 *base - screen memory
 */
static void draw_menu(UINT8 *base)
{
    clear_screen((UINT32 *)base);

    plot_rectangle((UINT32 *)base, 8, 8, 384, 624);

    draw_stars(base);

    draw_large_text(base, 72, 264, "SHOOTER");

    plot_string(base, 112, 256, "DEFEND YOUR SHIP");

    plot_16bit_bitmap((UINT16 *)base,
                      152, 312, menu_ship, 16);

    draw_button(base, PLAY_BUTTON_Y, 264,
            "1 - ONE PLAYER");

    draw_button(base, QUIT_BUTTON_Y, 288,
            "Q - QUIT");

    plot_string(base, 320, 212,
                "A: LEFT  D: RIGHT  S: STOP");

    plot_string(base, 340, 228,
                "SPACE: FIRE  P: PAUSE");

    plot_string(base, 368, 284, "COMP 2659");
}

/*
 * Function: save_background
 * Purpose:  Saves the background underneath the mouse pointer.
 * Input:    UINT8 *base - pointer to memory address
 *           CursorBackground *bg - Pointer to the structure
 *                                  with the saved background
 *           const MouseState *mouse - pointer to current mouse
 *                                     position
 */
static void save_background(UINT8 *base,
                            CursorBackground *bg,
                            const MouseState *mouse)
{
    int r, c;

    bg->row = mouse->y;
    bg->col = mouse->x / 8;

    for (r = 0; r < 16 && bg->row + r < 400; r++) {
        for (c = 0; c < 3 && bg->col + c < 80; c++) {
            bg->pixels[r][c] =
                base[(long)(bg->row + r) * 80
                     + bg->col + c];
        }
    }

    bg->valid = TRUE;
}

/*
 * Function: restore_background
 * Purpose:  Restores the background underneath the old pointer.
 * Input:    UINT8 *base - pointer to memory address
 *           CursorBackground *bg - Pointer to the structure
 *                                  with the saved background
 */
static void restore_background(UINT8 *base,
                               CursorBackground *bg)
{
    int r, c;

    if (!bg->valid)
        return;

    for (r = 0; r < 16 && bg->row + r < 400; r++) {
        for (c = 0; c < 3 && bg->col + c < 80; c++) {
            base[(long)(bg->row + r) * 80
                 + bg->col + c] = bg->pixels[r][c];
        }
    }

    bg->valid = FALSE;
}


/*
 * Function: draw_pointer
 * Purpose:  Draws the mouse pointer at its
 *           current screen position.
 * Input:    UINT8 *base - pointer to memory address
 *           const MouseState *mouse - pointer to current mouse
 */
static void draw_pointer(UINT8 *base,
                         const MouseState *mouse)
{
    plot_16bit_bitmap((UINT16 *)base,
                      mouse->y,
                      mouse->x,
                      mouse_pointer,
                      16);
}

/*
 * Function: inside_button
 * Purpose:  Determines whether the mouse
 *           is inside a menu button.
 * Input:    const MouseState *mouse - pointer to current mouse
 *           int button_y - 
 */
static BOOL inside_button(const MouseState *mouse,
                          int button_y)
{
    return mouse->x >= BUTTON_X &&
           mouse->x < BUTTON_X + BUTTON_WIDTH &&
           mouse->y >= button_y &&
           mouse->y < button_y + BUTTON_HEIGHT;
}

/*
 * Function: handle_click
 * Purpose:  Determines which menu option
 *           was selected by the mouse.
 * Returns:  int -1 for play, -1 for quit,
 *           or 0 for no selection.
 */
static int handle_click(const MouseState *mouse)
{
    if (inside_button(mouse, PLAY_BUTTON_Y))
        return 1;

    if (inside_button(mouse, QUIT_BUTTON_Y))
        return -1;

    return 0;
}

/*
 * Function: handle_menu_key
 * Purpose:  Handles optional keyboard
 *           shortcuts on the main menu.
 * Inputs:   Void
 * Returns:  1 for play, -1 for quit,
 *           or 0 for no selection.
 */
static int handle_menu_key(void)
{
    char key;

    if (!has_input())
        return 0;

    key = get_input();

    if (key == '1' || key == 13)
        return 1;

    if (key == 'q' || key == 'Q' || key == 27)
        return -1;

    return 0;
}

/*
 * Function: flip_menu
 * Purpose:  Schedules a menu page flip and
 *           clears the render request.
 * Inputs:   UINT8 *base - pointer to memory address
 */
static void flip_menu(UINT8 *base)
{
    long old_ssp;
    UINT16 old_sr;

    old_ssp = Super(0L);
    old_sr = disable_interrupts();

    set_video_base((UINT16 *)base);

    render_request = FALSE;

    restore_interrupts(old_sr);
    Super(old_ssp);
}

/*
 * Function: render_menu
 * Purpose:  Renders the menu and mouse pointer
 *           into the back framebuffer.
 * Inputs:   UINT8 *base - memory address
 *           const MouseState *mouse - current mouse
 *           CursorBackground *bg - pointer to 
 *                                  structure with the
 *                                  saved background
 */
static void render_menu(UINT8 *base,
                        const MouseState *mouse,
                        CursorBackground *bg)
{
    restore_background(base, bg);

    save_background(base, bg, mouse);

    draw_pointer(base, mouse);
}

/*
 * Waits for the next vertical blank interrupt.
 */
static void wait_for_vbl(void)
{
    while (!render_request)
        ;
}

/*
 * Initializes both menu framebuffers and
 * the mouse pointer background.
 */
static void init_menu(MenuState *state,
                      UINT8 *front, UINT8 *back)
{
    state->buffers[0] = front;
    state->buffers[1] = back;

    state->backgrounds[0].valid = FALSE;
    state->backgrounds[1].valid = FALSE;

    draw_menu(back);

    input_get_mouse(&state->mouse);
    state->previous_buttons = state->mouse.buttons;

    render_menu(back, &state->mouse,
                &state->backgrounds[1]);

    flip_menu(back);
    wait_for_vbl();

    draw_menu(front);

    state->back_index = 0;
}

/*
 * Processes mouse clicks and keyboard shortcuts.
 * Returns 1 for play, -1 for quit or 0 otherwise.
 */
static int process_menu_input(MenuState *state)
{
    int selection = 0;

    input_get_mouse(&state->mouse);

    if ((state->mouse.buttons & MOUSE_LEFT) &&
        !(state->previous_buttons & MOUSE_LEFT))
        selection = handle_click(&state->mouse);

    state->previous_buttons = state->mouse.buttons;

    if (selection == 0)
        selection = handle_menu_key();

    return selection;
}

/*
 * Updates the mouse pointer in the back buffer
 * and schedules the next page flip.
 */
static void update_menu_display(MenuState *state)
{
    int index = state->back_index;

    input_get_mouse(&state->mouse);

    render_menu(state->buffers[index],
                &state->mouse,
                &state->backgrounds[index]);

    flip_menu(state->buffers[index]);

    state->back_index = 1 - index;
}

/*
 * Function: show_menu
 * Purpose:  Displays and manages the
 *           mouse-driven main menu.
 * Returns:  BOOL -> TRUE - to start the game,
 *                -> FALSE -to quit.
 * Precondition: Custom VBL and IKBD
 *               handlers are installed.
 */
BOOL show_menu(UINT8 *front, UINT8 *back)
{
    MenuState state;
    int selection = 0;

    init_menu(&state, front, back);

    while (selection == 0) {

        selection = process_menu_input(&state);

        if (selection == 0 && render_request)
            update_menu_display(&state);
    }

    wait_for_vbl();

    return selection == 1;
}
