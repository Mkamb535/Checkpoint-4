/*
 * COMP 2659 - Fall 2026
 * File: raster.c
 * Purpose: Assembly-oriented C raster primitives for Atari ST high resolution.
 * Team/Author: Nehaal Irtija, Ranvir, Manjot
 *
 * Screen: 640 x 400, one bit per pixel, 80 bytes per scanline.
 * No TOS, standard library, multiplication, division or modulus calls.
 * Bitmaps are transparent (zero bits leave destination unchanged).
 */
#include "raster.h"
#include "font.h"
#include <osbind.h>
#include "isr.h"
#include "bool.h"

extern UINT32 read_video_base(void);
extern void write_video_base(UINT32 address);

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400
#define ROW_BYTES 80


/* Convert a valid row/column into a framebuffer byte address. */
static UINT8 *pixel_address(UINT8 *base, int row, int col)
{
    UINT32 offset;
    offset = (UINT32)row << 6;
    offset = offset + ((UINT32)row << 4);
    offset = offset + (col >> 3);
    return base + offset;
}

/* Clip [start, start+count) to [0, limit). Return 0 if empty. */
static int clip_span(long start, UINT16 count, int limit,
                     int *first, int *last)
{
    long end;
    end = start + count;
    if (start < 0) start = 0;
    if (end > limit) end = limit;
    if (start >= end) return 0;
    *first = (int)start;
    *last = (int)end;
    return 1;
}

/* Return mask for pixel positions [first,last) within one byte. */
static UINT8 byte_mask(int first, int last)
{
    UINT8 left_mask;
    UINT8 right_mask;
    left_mask = (UINT8)(0xFFU >> first);
    right_mask = (UINT8)(0xFFU << (8 - last));
    return (UINT8)(left_mask & right_mask);
}

/* Apply a byte mask, setting pixels if draw is nonzero, clearing otherwise. */
static void apply_mask(UINT8 *address, UINT8 mask, int draw)
{
    if (draw != 0)
        *address = (UINT8)(*address | mask);
    else
        *address = (UINT8)(*address & (UINT8)~mask);
}

/* Draw or clear a clipped horizontal span, one framebuffer byte at a time. */
static void draw_span(UINT8 *base, int row, int left, int right, int draw)
{
    int byte_number, last_byte, first_bit, last_bit;
    UINT8 *address;
    UINT8 mask;
    byte_number = left >> 3;
    last_byte = (right - 1) >> 3;
    address = pixel_address(base, row, left);
    while (byte_number <= last_byte)
    {
        first_bit = 0;
        if (byte_number == (left >> 3)) first_bit = left & 7;
        last_bit = 8;
        if (byte_number == last_byte) last_bit = ((right - 1) & 7) + 1;
        mask = byte_mask(first_bit, last_bit);
        apply_mask(address, mask, draw);
        address = address + 1;
        byte_number = byte_number + 1;
    }
}

/* Change one clipped pixel; generic-line helper only. */
static void change_pixel(UINT8 *base, long row, long col)
{
    UINT8 *address;
    UINT8 mask;
    if (row < 0 || row >= SCREEN_HEIGHT) return;
    if (col < 0 || col >= SCREEN_WIDTH) return;
    address = pixel_address(base, (int)row, (int)col);
    mask = (UINT8)(0x80U >> ((int)col & 7));
    *address = (UINT8)(*address | mask);
}

/* Clear all 32000 framebuffer bytes using 8000 longword writes. */
void clear_screen(UINT32 *base)
{
    UINT32 *address;
    int remaining;
    address = base;
    remaining = 8000;
    while (remaining > 0)
    {
        *address = 0;
        address = address + 1;
        remaining = remaining - 1;
    }
}

/*
 * Clears a clipped rectangle.
 * Calculates byte boundaries and masks once per rectangle.
 */
void clear_region(UINT32 *base, int row, int col,
                  UINT16 length, UINT16 width)
{
    int top, bottom, left, right;
    int first_byte, last_byte, i;
    UINT8 first_mask, last_mask;
    UINT8 *address;

    if (!clip_span(row, length, SCREEN_HEIGHT, &top, &bottom))
        return;

    if (!clip_span(col, width, SCREEN_WIDTH, &left, &right))
        return;

    first_byte = left >> 3;
    last_byte = (right - 1) >> 3;

    first_mask = (UINT8)(0xFFU >> (left & 7));
    last_mask = (UINT8)(0xFFU << (7 - ((right - 1) & 7)));

    address = pixel_address((UINT8 *)base, top, left);

    while (top < bottom)
    {
        if (first_byte == last_byte)
            address[0] &= (UINT8)~(first_mask & last_mask);
        else {
            address[0] &= (UINT8)~first_mask;

            for (i = 1; i < last_byte - first_byte; i++)
                address[i] = 0;

            address[last_byte - first_byte] &= (UINT8)~last_mask;
        }

        address += ROW_BYTES;
        top++;
    }
}

/* Set a pixel, ignoring coordinates outside the framebuffer. */
void plot_pixel(UINT8 *base, int row, int col)
{
    change_pixel(base, row, col);
}

/* Plot a clipped horizontal line with byte masks. */
void plot_horizontal_line(UINT32 *base, int row, int col,
                          UINT16 length)
{
    int left, right;
    if (row < 0 || row >= SCREEN_HEIGHT) return;
    if (!clip_span(col, length, SCREEN_WIDTH, &left, &right)) return;
    draw_span((UINT8 *)base, row, left, right, 1);
}

/* Plot a clipped vertical line by advancing 80 bytes each iteration. */
void plot_vertical_line(UINT32 *base, int row, int col,
                        UINT16 length)
{
    int top, bottom;
    UINT8 *address;
    UINT8 mask;
    if (col < 0 || col >= SCREEN_WIDTH) return;
    if (!clip_span(row, length, SCREEN_HEIGHT, &top, &bottom)) return;
    address = pixel_address((UINT8 *)base, top, col);
    mask = (UINT8)(0x80U >> (col & 7));
    while (top < bottom)
    {
        *address = (UINT8)(*address | mask);
        address = address + ROW_BYTES;
        top = top + 1;
    }
}

/* Bresenham line state; long prevents 16-bit int overflow in differences. */
typedef struct
{
    long x, y, target_x, target_y;
    long dx, dy, step_x, step_y, error;
} LineState;

/* Set up Bresenham's signed step sizes and error. */
static void initialize_line(LineState *line, int r0, int c0, int r1, int c1)
{
    line->x = c0;
    line->y = r0;
    line->target_x = c1;
    line->target_y = r1;
    line->dx = (long)c1 - c0;
    line->dy = (long)r1 - r0;
    line->step_x = 1;
    line->step_y = 1;
    if (line->dx < 0) { line->dx = -line->dx; line->step_x = -1; }
    if (line->dy < 0) { line->dy = -line->dy; line->step_y = -1; }
    line->error = line->dx - line->dy;
}

/* Advance the line by one Bresenham step using integer operations. */
static void advance_line(LineState *line)
{
    long twice_error;
    twice_error = line->error + line->error;
    if (twice_error > -line->dy)
    {
        line->error = line->error - line->dy;
        line->x = line->x + line->step_x;
    }
    if (twice_error < line->dx)
    {
        line->error = line->error + line->dx;
        line->y = line->y + line->step_y;
    }
}

/* Draw any integer-endpoint line; offscreen pixels are ignored. */
void plot_line(UINT32 *base, int start_row, int start_col,
               int end_row, int end_col)
{
    LineState line;
    initialize_line(&line, start_row, start_col, end_row, end_col);
    while (1)
    {
        change_pixel((UINT8 *)base, line.y, line.x);
        if (line.x == line.target_x && line.y == line.target_y) break;
        advance_line(&line);
    }
}

/* Plot an outline rectangle; dimensions count pixels, not coordinates. */
void plot_rectangle(UINT32 *base, int row, int col,
                    UINT16 length, UINT16 width)
{
    long bottom, right;
    if (length == 0 || width == 0) return;
    bottom = (long)row + length - 1;
    right = (long)col + width - 1;
    plot_line(base, row, col, row, (int)right);
    plot_line(base, (int)bottom, col, (int)bottom, (int)right);
    plot_line(base, row, col, (int)bottom, col);
    plot_line(base, row, (int)right, (int)bottom, (int)right);
}

/* Plot an outline square. */
void plot_square(UINT32 *base, int row, int col, UINT16 side)
{
    plot_rectangle(base, row, col, side, side);
}

/* Plot right-triangle outline: 0 TL, 1 TR, 2 BL, 3 BR. */
void plot_triangle(UINT32 *base, int row, int col,
                   UINT16 triangle_base, UINT16 height, UINT8 direction)
{
    long other_row, other_col;
    if (triangle_base == 0 || height == 0 || direction > 3) return;
    other_row = row;
    other_col = col;
    if (direction < 2) other_row = other_row + height - 1;
    else other_row = other_row - height + 1;
    if ((direction & 1) != 0) other_col = other_col - triangle_base + 1;
    else other_col = other_col + triangle_base - 1;
    plot_line(base, row, col, row, (int)other_col);
    plot_line(base, row, col, (int)other_row, col);
    plot_line(base, row, (int)other_col, (int)other_row, col);
}

/*
 * OR one clipped bitmap row into framebuffer bytes.
 * Processes entire bytes instead of individual pixels.
 * Bitmap bits must be left aligned.
 */
static void bitmap_row(UINT8 *base, long row, long col,
                       UINT32 bits, int width)
{
    long left, right;
    int x, shift;
    UINT8 value, *address;

    if (row < 0 || row >= SCREEN_HEIGHT) return;

    left = col;
    right = col + width;

    if (left < 0) left = 0;
    if (right > SCREEN_WIDTH) right = SCREEN_WIDTH;
    if (left >= right) return;

    x = (int)left & ~7;
    address = pixel_address(base, (int)row, x);

    while (x < right)
    {
        shift = (int)((long)x - col);

        if (shift < 0)
            value = (UINT8)((bits >> 24) >> (-shift));
        else
            value = (UINT8)((bits << shift) >> 24);

        *address = (UINT8)(*address | value);

        address++;
        x += 8;
    }
}

/* Clip bitmap height to the screen; return whether any rows remain. */
static int bitmap_rows(int row, UINT16 height, long *first, long *last)
{
    *first = 0;
    *last = height;
    if (row < 0) *first = -(long)row;
    if ((long)row + *last > SCREEN_HEIGHT)
        *last = SCREEN_HEIGHT - (long)row;
    return *first < *last;
}

/* Plot an 8-bit-wide transparent bitmap. */
void plot_8bit_bitmap(UINT8 *base, int row, int col,
                      const UINT8 *bitmap, UINT16 height)
{
    long r, first, last;
    if (!bitmap_rows(row, height, &first, &last)) return;
    r = first;
    while (r < last)
    {
        bitmap_row(base, (long)row + r, col, (UINT32)bitmap[r] << 24, 8);
        r = r + 1;
    }
}

/* Plot a 16-bit-wide transparent bitmap. */
void plot_16bit_bitmap(UINT16 *base, int row, int col,
                       const UINT16 *bitmap, UINT16 height)
{
    long r, first, last;
    if (!bitmap_rows(row, height, &first, &last)) return;
    r = first;
    while (r < last)
    {
        bitmap_row((UINT8 *)base, (long)row + r, col,
                   (UINT32)bitmap[r] << 16, 16);
        r = r + 1;
    }
}

/* Plot a 32-bit-wide transparent bitmap. */
void plot_32bit_bitmap(UINT32 *base, int row, int col,
                       const UINT32 *bitmap, UINT16 height)
{
    long r, first, last;
    if (!bitmap_rows(row, height, &first, &last)) return;
    r = first;
    while (r < last)
    {
        bitmap_row((UINT8 *)base, (long)row + r, col, bitmap[r], 32);
        r = r + 1;
    }
}

/* Draw one 8x8 glyph from the instructor's contiguous font table. */
void plot_character(UINT8 *base, int row, int col, char ch)
{
    UINT8 character;
    const UINT8 *glyph;
    character = (UINT8)ch;
    if (!IS_PRINTABLE(character)) return;
    glyph = GLYPH_START(character);
    plot_8bit_bitmap(base, row, col, glyph, FONT_HEIGHT);
}

/* Draw null-terminated text; advance eight columns per character. */
void plot_string(UINT8 *base, int row, int col, char *ch)
{
    long current_col;
    UINT8 character;
    if (ch == 0) return;
    current_col = col;
    while (*ch != '\0' && current_col < SCREEN_WIDTH)
    {
        character = (UINT8)*ch;
        if (IS_PRINTABLE(character) && current_col > -8)
            plot_character(base, row, (int)current_col, (char)character);
        current_col = current_col + 8;
        ch = ch + 1;
    }
}

/*
 * Purpose: Retrieves the current video base address.
 * Returns: Pointer to the current framebuffer.
 */
UINT16 *get_video_base(void)
{
    long old_ssp;
    UINT32 address;

    old_ssp = Super(0L);

    address = read_video_base();

    Super(old_ssp);

    return (UINT16 *)address;
}

/*
 * Purpose: Schedules a change of framebuffer.
 * Input: A 256-byte aligned framebuffer address.
 */
void set_video_base(UINT16 *base)
{
    long old_ssp;
    BOOL switched_mode;

    if (((UINT32)base & 0xFFUL) != 0)
        return;

    switched_mode = FALSE;

    if (!in_supervisor_mode()) {
        old_ssp = Super(0L);
        switched_mode = TRUE;
    }

    write_video_base((UINT32)base);

    if (switched_mode)
        Super(old_ssp);
}
