/*
 * COMP 2659 - Fall 2026
 * File: raster.c
 * Purpose: Assembly-oriented C raster primitives for Atari ST high resolution.
 * Team/Author: Nehaal Irtija, Ranvir, Manjot
 *
 * Screen: 640 x 400, one bit per pixel, 80 bytes per scanline.
 * No TOS, standard library, multiplication, division or modulus calls.
 * Bitmaps are transparent (zero bits leave destination unchanged).
 *
 * References used:     [1]A. Zingl, “Bresenham,” Github.io. [Online]. 
 *                      https://zingl.github.io/bresenham.html
 *                      (accessed Oct. 23, 2026).
 *                      [2]TylerMSFT, “C Integer Constants,” MicrosoftLearn, Jan. 25, 2023.
 *                      https://learn.microsoft.com/en-us/cpp/c-language/c-integer-constants?view=msvc-170
 *                      (accessed Oct. 20, 2026).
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


/*
* Function: pixelAddress
* Purpose: Calculates the address of a pixel in the framebuffer.
* Input:   base - pointer to the start of the framebuffer; row - pixel row; col - pixel column.
* Output:  Returns a pointer to the byte containing the specified pixel.
*/
static UINT8 *pixelAddress(UINT8 *base, int row, int col)
{
    UINT32 offset;

    /*Calculating the beginning of the row that we need to access*/

    offset = (UINT32)row << 6;           /*Row * 64*/ 
    offset += ((UINT32)row << 4);        /*Adding row * 16, so offset = row * 80*/

   
    offset += (col >> 3);
    return base + offset;
}

/*
* Function: clipSpan
* Purpose: Clips a span of pixels to the boundaries of the framebuffer.
* Details: This function first calculates the end coordinate,
*          then checks if the start and end coordinates are within the framebuffer boundaries.
*          If start isn't, so it is negative, then start is set to 0, and for last, if it is
*          greater than the limit, then end is set to the limit. The function then stores the 
*          clipped coordinates in the pointers in the parameters and returns 1 for success, 
*          otherwise a 0, if it wasn't successful.
* Input:   long start - starting coordinate of the range
*          UINT16 count - number of pixels in the range
*          int limit - maximum pixel position (640 or 400).
* Output:  int *first - stores the clipping start position
*          int *last - stores the clipping end position
* Returns: 1 if any pixels remain after clipping, 0 otherwise.
*/
static int clipSpan(long start, UINT16 count, int limit,
                     int *first, int *last)
{
    long end = start + count;           /* Stores the calculated ending coordinate of the original range */

    if (start < 0)
    {
        start = 0;                      
    }
    if (end > limit) 
    {
        end = limit;                    
    }
    if (start >= end) 
    {
        return 0;                       /* If the start is out of bounds, return 0 to indicate it */
                                        /* is outside the framebuffer and nothing should be drawn.*/
    }
    *first = (int)start; 
    *last = (int)end;   
    return 1;           
}

/*
* Function: byteMask
* Purpose: Creates a byte mask for a range of bits within a byte.
* Details: This function starts with 0xFFU mask and copies that into two variables. 
*          It then performs right shifts to remove unwanted leading bits in the first 
*          mask. And then performs left shifts the second mask to remove any unwanted 
*          trailing bits. Lastly It then combines the two masks together and returns 
*          that to the function that called it.
* Input:   int first - First pixel position inside the byte (0-7), inclusive
*          int last - Last pixel position inside the byte (1-8), exclusive
* Returns: Function returns a 8-bit mask 
*/
static UINT8 byteMask(int first, int last)
{
    UINT8 beforeFirst;   /* Mask to remove leading bits */
    UINT8 afterLast;     /* Mask to remove trailing bits */

    beforeFirst = 0xFFU >> first;      /* Hexidecimal reference [2] used for 0xFFU */
    afterLast = 0xFFU << (8 - last);   /* Hexidecimal reference [2] used for 0xFFU */

    return beforeFirst & afterLast;  
}

/*
* Function: applyMask
* Purpose: Applies a byte mask to a specific memory address.
* Details: Function first checks if the pixels are set or not,
*          if they need to be set, it sets them otherwise clears them.
* Input:   UINT8 *address - Pointer to the byte to modify
*          UINT8 mask - The mask to apply
*          int draw - If nonzero, set the bits; if zero, clear the bits
*
* Notes: Used type casting to ensure that the mask is treated as an 8-bit unsigned integer while applying it. 
*        To prevent any unintended sign extension or overflow issues from not happening.
*/
static void applyMask(UINT8 *address, UINT8 mask, int draw)
{

    if (draw != 0)
        *address = (UINT8)(*address | mask);
    else
        *address = (UINT8)(*address & (UINT8)~mask);
}

/*
* Function: drawRow
* Purpose: Draws a row of pixels on the framebuffer, applying a mask to each byte in the row.
* Details: The function first finds the address of the first byte using pixelAddress.
*          It then calculates the starting and ending byte of the row. 
*          The function then loops through each byte, calculating the first and last bit positions.
*          It creates a mask for the bits and applies it using applyMask. The function
*          continues until all bytes in the row have been processed.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int row - The row in which to draw the mask
*          int left - Starting column of the row
*          int right - Ending column of the row
*          int draw - 1 -> draw, 0 -> clear
* Output:  Modifies the framebuffer directly by setting or clearing bits in the specified range.
*/
static void drawRow(UINT8 *base, int row, int left, int right, int draw)
{
    UINT8 *address = pixelAddress(base, row, left); /* Address of the first byte */
    UINT8 mask;                                     /* Used to store the mask */
    int byteNumber = left >> 3;                     /* Current byte number in the row */
    int lastByte = (right - 1) >> 3;                /* Ending byte number */
    int firstBit, lastBit;                          /* Starting and ending bit inside the byte */

    while (byteNumber <= lastByte)
    {         
        firstBit = 0;                       
        if (byteNumber == (left >> 3))      /* Checking if this is the first byte in the row or not */
        {
            firstBit = left & 7;            
        }
        lastBit = 8;                       
        if (byteNumber == lastByte)         /* Check if this is the last byte in the row or not */
        {
            lastBit = ((right - 1) & 7) + 1; 
        }
        mask = byteMask(firstBit, lastBit);  
        applyMask(address, mask, draw);      
        address++;                           
        byteNumber++;                        
    }
}

/*
* Function: changePixel
* Purpose: Sets a single pixel after checking if it is inside the screen or not.
* Details: This function first checks if the pixel is inside the screen or not, if not, 
*          it returns without doing anything. If it is inside the screen, it then calculates the
*          address of the byte containing the pixel using pixelAddress. It then creates a mask for the specific
*          pixel and then applies the mask to the byte at the calculated address.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          long row - The row in which the pixel is
*          long col - The column of the pixel to modify
* 
* Notes:   Used type casting to ensure that the mask is treated as an 8-bit unsigned integer while applying it,
*          to prevent any unintended sign extension or overflow issues from happening.
*/
static void changePixel(UINT8 *base, long row, long col)
{
    UINT8 *address; /* Pointer to the address of the byte containing the pixel */
    UINT8 mask;
    if (row < 0 || row >= SCREEN_HEIGHT)
    {
        return; 
    } 
    if (col < 0 || col >= SCREEN_WIDTH)
    {
        return; 
    } 
    address = pixelAddress(base, (int)row, (int)col); 

    mask = (UINT8)(0x80U >> ((int)col & 7)); /* Create the mask, hexadecimal reference [2] used to create the mask */
    *address = (UINT8)(*address | mask); 
}

/*
* Function: clear_screen
* Purpose: Clears the entire screen by clearing all the pixels.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*/
void clear_screen(UINT32 *base)
{
    UINT32 *address = base; /* Pointer to the current address in the framebuffer*/
    int remaining = 8000;   /* Total number of longwords in screen memory (640 * 400 / 32 = 8000)*/
   
    while (remaining > 0)
    {
        *address = 0;
        address++;
        remaining--;
    }
}

/*
* Function: clear_region
* Purpose: Clears a rectangular region of the screen by setting all pixels to off.
* Details: This function first clips the specified rectangle to ensure it is within the screen boundaries.
*          It then calculates the starting and ending byte positions for each row in the rectangle.
*          It then calculates the first and last bytes in each row of the rectangle, and creates masks 
*          to clear the bits between the positions. After that the function has calculates the starting 
*          address of the region to be cleared, it loops through each row of that region. 
*          If the region fits is a single byte, it applies a combined mask to clear the bits. Otherwise,
*          it clears the selected bits in the first and last bytes of the row and sets all complete bytes 
*          in between to zero. After that it increments to the next row, until the whole region has been cleared.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int row - The starting row of the region
*          int col - The starting column of the region
*          UINT16 length - Height of the rectangle
*          UINT16 width - Width of the rectangle
*/
void clear_region(UINT32 *base, int row, int col,
                  UINT16 length, UINT16 width)
{
    int top, bottom, left, right;
    int first_byte, last_byte, i;
    UINT8 first_mask, last_mask;
    UINT8 *address;

    if (!clipSpan(row, length, SCREEN_HEIGHT, &top, &bottom))
        return;

    if (!clipSpan(col, width, SCREEN_WIDTH, &left, &right))
        return;

    first_byte = left >> 3;
    last_byte = (right - 1) >> 3;

    first_mask = (UINT8)(0xFFU >> (left & 7));
    last_mask = (UINT8)(0xFFU << (7 - ((right - 1) & 7)));

    address = pixelAddress((UINT8 *)base, top, left);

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

/*
* Function: plot_pixel
* Purpose: Sets a single pixel on the screen.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int row - The row of the pixel to modify
*          int col - The column of the pixel to modify
*/
void plot_pixel(UINT8 *base, int row, int col)
{
    changePixel(base, row, col);
}

/* 
* Function: plot_horizontal_line
* Purpose: Sets a horizontal line of pixels on the screen.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int row - The row which the line needs to be drawn in
*          int col - The starting column of the line
*          UINT16 length - The length of the line in pixels
* Returns: void -> This function does not return any value,
*          it modifies the framebuffer directly.
*/
void plot_horizontal_line(UINT32 *base, int row, int col,
                          UINT16 length)
{
    int left, right; /* Variables to store the clipped left and right column positions */
    if (row < 0 || row >= SCREEN_HEIGHT)
    {
        return;
    }
    if (!clipSpan(col, length, SCREEN_WIDTH, &left, &right))
    {
        return;
    }
    drawRow((UINT8 *)base, row, left, right, 1);
}

/*
* Function: plot_vertical_line
* Purpose: Sets a vertical line of pixels on the screen.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int row - The starting row of the line
*          int col - The column of the line to be drawn in
*          UINT16 length - The length of the line in pixels
* Returns: void -> This function does not return any value,
*          it modifies the framebuffer directly.
*/
void plot_vertical_line(UINT32 *base, int row, int col,
                        UINT16 length)
{
    int top, bottom; /* Variables to store the clipped top and bottom row positions */
    UINT8 *address;
    UINT8 mask;
    if (col < 0 || col >= SCREEN_WIDTH)
    {
        return;
    }
    if (!clipSpan(row, length, SCREEN_HEIGHT, &top, &bottom))
    {
        return;
    }

    address = pixelAddress((UINT8 *)base, top, col);
    mask = 0x80U >> (col & 7); /* Create the mask, hexadecimal reference [1] used to create the mask*/ 
    while (top < bottom)
    {
        *address = (UINT8)(*address | mask); 
        address += ROW_BYTES;
        top++;
    }
}

/* Bresenham Line Stuff, reference [1] used for this section .
*
* Struct: LineState
* Purpose: Holds the state of a line being drawn using Bresenham's algorithm.
* long x, y - Current pixel coordinates (x --> column, y --> row)
* long target_x, target_y - Target pixel coordinates
* long dx - Absolute horizontal distance between the start and end points
* long dy - Absolute vertical distance between the start and end points
* long step_x, step_y - Step sizes for x and y coordinates
* long error - Error term for Bresenham's algorithm
 */
typedef struct
{
    long x, y, target_x, target_y;
    long dx, dy, step_x, step_y, error;
} LineState;

/*
* Function: initializeLine
* Purpose: Initializes the LineState structure for Bresenham's line drawing algorithm.
* Input:   LineState *line - Pointer to the LineState structure to initialize
*          int r0 - Starting row of the line
*          int c0 - Starting column of the line
*          int r1 - Ending row of the line
*          int c1 - Ending column of the line
* Details: The function intializes the LineState structure with the starting and ending coordinates of the line,
*          that are provided in the parameters. It then calculates the horizontal and vertical distances (dx, dy)
*          between the start and end points. Initially, the step sizes for x and y are set to 1, but if either distance 
*          is negative, the distance is made positive and the corresponding step size it set to -1. And then it
*          calculates the initial error term for Bresenham's algorithm, which is used to determine when to step in
*          the y direction while drawing the line.
* Returns: void -> This function does not return any value,
*          it initializes the LineState structure through the pointer provided in the parameters.
* Note:    Reference [1] used for this section 
*/
static void initializeLine(LineState *line, int r0, int c0, int r1, int c1)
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

/*
* Function: advanceLine
* Purpose: Calculates the next pixel position in Bresenham's line drawing algorithm.
* Input:   LineState *line - Pointer to the LineState structure containing the line's information.
* Details: The function calculates the twice of the error term for Bresenham's algorithm. It then compares
*          if the twice error is greater than the negative vertical distance (dy) to determine if the horizontal
*          coordinate should change. If horizontal movement is needed, the function subtracts the vertical distance 
*          from the error term and updates the horizontal coordinate by step_x. The function also compares twice error
*          with the horizontal distance to determine if vertical movement is needed. If it is needed, the horizontal
*          distance is added with the error and the vertical coordinate is updated by step_y.
* Returns: void -> This function does not return any value,
*          it updates the LineState structure through the pointer provided in the parameters.
* Note:    Reference [1] used for this section 
*/
static void advanceLine(LineState *line)
{
    long twice_error = line->error + line->error; /*Calculates and holds the twice of the error term for Bresenham's algorithm*/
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

/*
* Function: plot_line
* Purpose: Sets a line of pixels on the screen.
* Details: This function initializes a LineState structure with the starting and ending coordinates of the line.
*          It then enters a loop where it sets the pixel at the current coordinates using changePixel.
*          The loop continues until the current coordinates reach the target coordinates, advancing the line using
*          advanceLine in each iteration.
* Input:   UINT8 *base - Pointer to the start of the framebuffer
*          int start_row - The starting vertical coordinate (row) of the line
*          int start_col - The starting horizontal coordinate (column) of the line
*          int end_row - The ending vertical coordinate (row) of the line
*          int end_col - The ending horizontal coordinate (column) of the line
*/
void plot_line(UINT32 *base, int start_row, int start_col,
               int end_row, int end_col)
{
    LineState line;
    initializeLine(&line, start_row, start_col, end_row, end_col);
    while (1)
    {
        changePixel((UINT8 *)base, line.y, line.x);
        if (line.x == line.target_x && line.y == line.target_y)
        {
            break;
        }
        advanceLine(&line);
    }
}

/*
* Function: plot_rectangle
* Purpose: Draws a rectangle outline on the screen.
* Details: This function first checks if the length or width of the rectangle is valid, if
*          either is zero, it returns without doing anything. It then calculates the bottom and right coordinates
*          of the rectangle based on the starting row and column, and the specified length and width. It then uses plot_line
*          to draw the four sides of the rectangle by connecting the appropriate corners.
* Input:   UINT32 *base - Pointer to the start of the framebuffer
*          int row - The starting vertical coordinate (row) of the rectangle
*          int col - The starting horizontal coordinate (column) of the rectangle
*          UINT16 length - The height (number of rows) of the rectangle
*          UINT16 width - The width (number of columns) of the rectangle
*/
void plot_rectangle(UINT32 *base, int row, int col,
                    UINT16 length, UINT16 width)
{
    long bottom, right;
    if (length == 0 || width == 0)
    {
        return;
    }
    bottom = (long)row + length - 1;
    right = (long)col + width - 1;
    plot_line(base, row, col, row, (int)right);
    plot_line(base, (int)bottom, col, (int)bottom, (int)right);
    plot_line(base, row, col, (int)bottom, col);
    plot_line(base, row, (int)right, (int)bottom, (int)right);
}

/*
* Function: plot_square
* Purpose: Draws a square outline on the screen.
* Details: This function simply calls plot_rectangle with the same value for length and width,
*          drawing a square.
* Input:   UINT32 *base - Pointer to the start of the framebuffer
*          int row - The starting vertical coordinate (row) of the square
*          int col - The starting horizontal coordinate (column) of the square
*          UINT16 side - The length of the sides of the square
*/
void plot_square(UINT32 *base, int row, int col, UINT16 side)
{
    plot_rectangle(base, row, col, side, side);
}

/*
* Function: plot_triangle
* Purpose: Draws a right angle triangle outline on the screen.
* Details: The function first checks if the base or height of the triangle is valid, 
*          if either is zero, or if the direction is invalid, it returns without doing anything.
*          It then calculates the coordinates of the other vertex of the triangle based on the specified direction.
*          Direction is represented as an integer where 0 = grows bottom-right, 1 = grows bottom-left, 
*          2 = top-right, 3 = top-left. It then uses plot_line to draw the three sides of the triangle 
*          by connecting the right angle vertex to the other two vertices 
*          and connecting the other two vertices together.
* Input:   UINT32 *base - Pointer to the start of the framebuffer
*          int row - The row of the right angle vertex of the triangle
*          int col - The column of the right angle vertex of the triangle
*          UINT16 triangle_base - The length of the base of the triangle
*          UINT16 height - The height of the triangle
*          UINT8 direction - The direction of the triangle 
*
* Note:    Used the expression: direction & 1 to determine if the direction is odd or even,
*          which helps to avoid using modulo operator.
*                                          direction & 1       Horizontal direction
*          Direction 0 --> 00 (binary) -->      0   -->             Right
*          Direction 1 --> 01 (binary) -->      1   -->             Left
*          Direction 2 --> 10 (binary) -->      0   -->             Right
*          Direction 3 --> 11 (binary) -->      1   -->             Left
*/
void plot_triangle(UINT32 *base, int row, int col,
                   UINT16 triangle_base, UINT16 height, UINT8 direction)
{
    long other_row, other_col; /* Store the coordinates of the other endpoints of the triangle. */
    if (triangle_base == 0 || height == 0 || direction > 3)
    {
        return;
    }
    other_row = row;
    other_col = col;
    if (direction < 2)
    {
        other_row = other_row + height - 1; /* Extends downwards for direction 0 and 1 (bottom-right and bottom-left) */
    }
    else
    {
        other_row = other_row - height + 1; /* Extends upwards for direction 2 and 3 (top-right and top-left) */
    }
    if ((direction & 1) != 0)
    {
        other_col = other_col - triangle_base + 1; /* Extends leftwards for direction 1 and 3 (bottom-left and top-left) */
    }
    else
    {
        other_col = other_col + triangle_base - 1; /* Extends rightwards for direction 0 and 2 (bottom-right and top-right) */
    }
    plot_line(base, row, col, row, (int)other_col);
    plot_line(base, row, col, (int)other_row, col);
    plot_line(base, row, (int)other_col, (int)other_row, col);
}

/*
 * Function: bitmap_row
 * Purpose: Draws a single row of a bitmap onto the framebuffer, applying a mask to each byte in the row.
 * Details: The function first checks if the row is within the boundaries, if it is not, it returns without 
 *          doing anything. If it is within the boundaries, it calculates the left and right column positions
 *          of the bitmap row, clipping them to the screen width if necessary. Once that is done, the function then aligns the
 *          starting column to the nearest preceding byte boundary using left & ~7. It then calculates the 
 *          corresponding framebuffer address for the starting byte of the bitmap row using pixel_address. The
 *          function then enters a loop that continues until the current column position reaches the right boundary.
 *          Inside the loop, it calculates the number of bits to shift the bitmap bits for alignment.
 *          If the shift is negative, it right shifts the bitmap bits to align them with the framebuffer byte.
 *          If the shift is positive, it left shifts the bitmap bits to align them with the framebuffer byte.
 *          It then ORs the aligned bitmap bits into the framebuffer byte at the current address. After processing
 *          the current byte, it increments the address to point to the next byte in the framebuffer
 *          and increments the current column position by 8 to move to the next byte. The loop continues until
 *          all bytes in the bitmap row have been processed.
 * Input:   UINT8 *base - Pointer to the start of the framebuffer
 *          long row - The row in which to draw the bitmap row
 *          long col - The starting column of the bitmap row
 *          UINT32 bits - The bitmap bits to draw, left-aligned
 *          int width - The width of the bitmap row in pixels
 *
 *
 * Note:    Used type casting to ensure that the bitmap bits are treated as an 8-bit unsigned integer while applying it,
 *          to prevent any unintended sign extension or overflow issues from happening.
 *          - OR one clipped bitmap row into framebuffer bytes.
 *          - Processes entire bytes instead of individual pixels.
 *          - Bitmap bits must be left aligned.
 */
static void bitmap_row(UINT8 *base, long row, long col,
                       UINT32 bits, int width)
{
    long left, right;      /* Variables to store the clipped left and right column positions */
    int x, shift;          /* shift --> The number of bits to shift the bitmap bits for alignment */
    UINT8 value, *address; /* value --> The byte value to be ORed into the framebuffer; address --> Pointer to the current byte in the framebuffer */
    if (row < 0 || row >= SCREEN_HEIGHT) { return; }
    left = col;
    right = col + width;
    if (left < 0){ left = 0; }
    if (right > SCREEN_WIDTH){ right = SCREEN_WIDTH; }
    if (left >= right){ return; }
    x = (int)left & ~7;
    address = pixelAddress(base, (int)row, x);
    while (x < right)
    {
        shift = (int)((long)x - col);
        if (shift < 0)
        {
            value = (UINT8)((bits >> 24) >> (-shift));
        }
        else
        {
            value = (UINT8)((bits << shift) >> 24);
        }
        *address = (UINT8)(*address | value);
        address++;
        x += 8;
    }
}

/*
 * Function: bitmap_rows
 * Purpose: Determines which rows of the bitmap are visible on the screen
 * Details: The function first initializes the first and last row indices to 0 and the
 *          height of the bitmap, respectively. It then checks if the row is within the screen
 *          boundaries. If the row is negative, it sets the first index to the absolute value of the row,
 *          skipping the rows that are above the screen. If the bitmap extends below the screen, it 
 *          adjusts the last index to ensure that it does not exceed the screen height. Finally, it
 *          returns 1 if any rows of the bitmap are visible on the screen (first < last), or 0 if the
 *          entire bitmap is outside the screen boundaries.
 * Input:   int row - The starting row of the bitmap
 *          UINT16 height - The height of the bitmap
 * Output:  long *first - Pointer to store the first visible row index of the bitmap
 *          long *last - Pointer to store the last visible row index of the bitmap
 * Returns: 1 if any rows of the bitmap are visible on the screen, 0 otherwise.
 */
static int bitmap_rows(int row, UINT16 height, long *first, long *last)
{
    *first = 0;
    *last = height;
    if (row < 0)
    {
        *first = -(long)row;
    }
    if ((long)row + *last > SCREEN_HEIGHT)
    {
        *last = SCREEN_HEIGHT - (long)row;
    }
    return *first < *last;
}

/*
 * Function: plot_8bit_bitmap
 * Purpose: Draws an eight pixel wide bitmap with a variable height to the screen.
 * Details: The function calls bitmap_rows to determine which bitmap rows are visible, 
 *          if the bitmap is outside the boundaries, then the function returns without 
 *          doing anything. It then initializes the row counter (currentRows) to the first
 *          visible bitmap row and enters a loop that processes each remaining visible row.
 *          During each iteration, it converts the current eight bit bitmap value into a 32 bit 
 *          value and shifts it left by 24 positions to align the bitmap data with the most
 *          significant bits. Then with the calculated information, the function calls
 *          bitmap_row to draw the bitmap row to the screen.
 * Input:   UINT8 *base - pointer to the beginning of the framebuffer
 *          int row - starting row of the bitmap
 *          int col - starting column of the bitmap
 *          const UINT8 *bitmap - pointer to the bitmap data
 *          UINT16 height - height of the bitmap
 */
void plot_8bit_bitmap(UINT8 *base, int row, int col,
                      const UINT8 *bitmap, UINT16 height)
{
    long currentRows, first, last; 
    if (!bitmap_rows(row, height, &first, &last))
    {
        return;
    } 
    currentRows = first;
    while (currentRows < last)
    {
        bitmap_row(base, (long)row + currentRows, col, (UINT32)bitmap[currentRows] << 24, 8);
        currentRows++;
    }
}

/*
 * Function: plot_16bit_bitmap
 * Purpose: Draws a sixteen pixel wide bitmap with a variable height to the screen.
 * Details: The function calls bitmap_rows to determine which bitmap rows are visible, 
 *          if the bitmap is outside the boundaries, then the function returns without 
 *          doing anything. It then initializes the row counter (currentRows) to the first
 *          visible bitmap row and enters a loop that processes each remaining visible row.
 *          During each iteration, it converts the current sixteen bit bitmap value into a 32 bit 
 *          value and shifts it left by 16 positions to align the bitmap data with the upper 
 *          sixteen bits. The framebuffer is typecasted with UINT8 because bitmap_row processes
 *          memory a byte at a time. Then with the calculated information, the function calls
 *          bitmap_row to draw the bitmap row to the screen and then advances to the next row.
 * Input:   UINT16 *base - pointer to the beginning of the framebuffer
 *          int row - starting row of the bitmap
 *          int col - starting column of the bitmap
 *          const UINT16 *bitmap - pointer to the bitmap data
 *          UINT16 height - height of the bitmap
 */
void plot_16bit_bitmap(UINT16 *base, int row, int col,
                       const UINT16 *bitmap, UINT16 height)
{
    long currentRows, first, last;
    if (!bitmap_rows(row, height, &first, &last))
    {
        return;
    } 
    currentRows = first;
    while (currentRows < last)
    {
        bitmap_row((UINT8 *)base, (long)row + currentRows, col,
                   (UINT32)bitmap[currentRows] << 16, 16);
        currentRows++;
    }
}

/*
 * Function: plot_32bit_bitmap
 * Purpose: Draws a 32 pixel wide bitmap with a variable height to the screen.
 * Details: The function calls bitmap_rows to determine which bitmap rows are visible, 
 *          if the bitmap is outside the boundaries, then the function returns without 
 *          doing anything. It then initializes the row counter (currentRows) to the first
 *          visible bitmap row and enters a loop that processes each remaining visible row.
 *          Unlike the previous 8 bit, and 16 bit functions, this one doesn't require any 
 *          shifting since it already occupies all 32 bits. The function casts the framebuffer 
 *          pointer to a UINT8 pointer, like the previous 16 bit function and passes the current bitmap 
 *          row directly to bitmap_row() along with the calculated screen coordinates and width of 32
 *          pixels. This loop continues until all visible bitmap rows have been rendered.
 * Input:   UINT32 *base - pointer to the beginning of the framebuffer
 *          int row - starting row of the bitmap
 *          int col - starting column of the bitmap
 *          const UINT32 *bitmap - pointer to the bitmap data
 *          UINT16 height - height of the bitmap
 */
void plot_32bit_bitmap(UINT32 *base, int row, int col,
                       const UINT32 *bitmap, UINT16 height)
{
    long currentRows, first, last;
    if (!bitmap_rows(row, height, &first, &last))
    {
        return;
    } 
    currentRows = first;
    while (currentRows < last)
    {
        bitmap_row((UINT8 *)base, (long)row + currentRows, col, bitmap[currentRows], 32);
        currentRows++;
    }
}

/*
 * Function: plot_character
 * Purpose: Draws an individual character using the bitmap font.
 * Details: The function first converts the character into an unsigned eight bit value to use 
 *          for validation and font lookup. It then uses IS_PRINTABLE to determine if the 
 *          character is supported by the font table, if not the function returns without 
 *          doing anything. If the character is valid it then uses GLYPH_START to locate the
 *          character's bitmap data in the font table, and then it calls plot_8bit_bitmap 
 *          with the framebuffer pointer, to print the character to the screen.
 * Input:   UINT8 *base - pointer to the beginning of the framebuffer
 *          int row - starting row of the character
 *          int col - starting column of the character
 *          char ch - Character that is needed to be displayed
 */
void plot_character(UINT8 *base, int row, int col, char ch)
{
    UINT8 character;    /* Stores the character as an unsigned byte for validation and font lookup */
    const UINT8 *glyph; /* Points to the bitmap data representing the character in the font table */
    character = (UINT8)ch;
    if (!IS_PRINTABLE(character))
    {
        return;
    } 
    glyph = GLYPH_START(character);
    plot_8bit_bitmap(base, row, col, glyph, FONT_HEIGHT);
}

/*
 * Function: plot_string
 * Purpose: Draws a null terminated string to the screen.
 * Details: The function first checks if the string pointer is null, if so then
 *          it returns without doing anything. Otherwise, it initializes currentCol 
 *          with the col, from the parameters, and then enters a loop which runs until it
 *          either encounters the null terminator or the SCREEN_WIDTH. In each iteration,
 *          the function retrieves a character from the string, and converts it into an
 *          unsigned 8 bit value, checks if the character is valid and at least part of the
 *          width is within the screen. If so then it calls plot_character to draw the 
 *          character to the screen. After that the function iterates to the next character
 *          in the string, and does so until it encounters the null terminator.
 * Input:   UINT8 *base - pointer to the beginning of the framebuffer
 *          int row - starting row of the character
 *          int col - starting column of the character
 *          char *ch - pointer to the string 
 */
void plot_string(UINT8 *base, int row, int col, char *ch)
{
    long currentCol; /* column where the current character is going to be drawn */
    UINT8 character; /* current character to be drawn to the screen. */
    if (ch == 0)
    {
        return;
    } 
    currentCol = col;
    while (*ch != '\0' && currentCol < SCREEN_WIDTH)
    {
        character = (UINT8)*ch;
        if (IS_PRINTABLE(character) && currentCol > -8)
        {
            plot_character(base, row, (int)currentCol, (char)character);
        }
        currentCol = currentCol + 8;
        ch++;
    }
}

/*
 * Function: get_video_base
 * Purpose:  Retrieves the current video base address.
 * Inputs:   Void
 * Returns:  UINT16 - Pointer to the current framebuffer.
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
 * Function: set_video_base
 * Purpose:  Schedules a change of framebuffer.
 * Input:    A 256-byte aligned framebuffer address.
 * Output:   Void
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
