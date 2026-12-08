/*
 * COMP 2659 - Fall 2026
 * File: test_raster.c
 *
 * Purpose:
 * Tests the functionality of the raster and font libraries
 * by drawing directly onto the physical screen memory.
 *
 * The program assumes a 640 x 400 monochrome display.
 */

#include <osbind.h>    /* Provides Physbase() and Cnecin() */
#include "raster.h"    /* Provides raster drawing functions */
#include "font.h"      /* Provides font data and macros */


/* Screen dimensions in pixels */
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400

/* Number of bytes in one row of monochrome screen memory */
#define ROW_BYTES 80


/*----------------------------------------------------------
 * Bitmap data
 *----------------------------------------------------------*/

/*
 * An 8-bit wide and 8-pixel high smiley face.
 */
static const UINT8 bitmap8[] =
{
    0x3C,   
    0x42,   
    0xA5,   
    0x81,   
    0xA5,   
    0x99,   
    0x42,   
    0x3C    
};


/*
 * A 16-bit wide and 16-pixel high diamond.
 */
static const UINT16 bitmap16[] =
{
    0x0180,   
    0x03C0,  
    0x07E0,   
    0x0FF0,   
    0x1FF8,  
    0x3FFC,   
    0x7FFE,   
    0xFFFF,   
    0xFFFF,   
    0x7FFE,   
    0x3FFC,  
    0x1FF8,   
    0x0FF0,   
    0x07E0,   
    0x03C0,   
    0x0180    
};



/*
 * A 32-bit wide and 32-pixel high square bitmap.
 * The first and last rows form the horizontal borders.
 * The remaining rows form the vertical borders.
 */
static const UINT32 bitmap32[] =
{
    0xFFFFFFFFUL,   
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,  
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,  
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,   
    0x80000001UL,  
    0xFFFFFFFFUL    
};


/*----------------------------------------------------------
 * Function prototypes
 *----------------------------------------------------------*/

/* Pauses the program until the user presses a key */
static void wait_for_key(UINT32 *base);

/* Tests individual pixel rendering */
static void testPixels(UINT32 *base);
    
/* Tests horizontal and vertical lines */
static void testHorizontalVertical(UINT32 *base);

/* Tests general lines in different directions */
static void testLines(UINT32 *base);

/* Tests rectangle and square rendering */
static void testRectanglesSquares(UINT32 *base);

/* Tests triangles in all four directions */
static void testTriangles(UINT32 *base);

/* Tests 8-bit, 16-bit and 32-bit bitmaps */
static void testBitmaps(UINT32 *base);

/* Tests clearing specific screen regions */
static void testClearRegion(UINT32 *base);

/* Tests raster drawing outside screen boundaries */
static void testClipping(UINT32 *base);

/* Tests clearing the entire screen */
static void testClearScreen(UINT32 *base);

/* Automatically verifies character framebuffer data */
static int testCharacterData(UINT8 *base);

/* Tests individual character rendering */
static void testCharacters(UINT8 *base);

/* Tests string rendering */
static void testStrings(UINT8 *base);

/* Displays every printable ASCII character */
static void testAllCharacters(UINT8 *base);

/* Tests character and string bit alignment */
static void testFontAlignment(UINT8 *base);

/* Tests drawing glyphs directly from the font array */
static void testGlyphs(UINT8 *base);

/* Tests non-printable and control characters */
static void testControlCharacters(UINT8 *base);

/* Tests drawing text over existing pixels */
static void testFontTransparency(UINT8 *base);

/* Tests character and string boundary clipping */
static void testFontClipping(UINT8 *base);


/*----------------------------------------------------------
 * Function: main
 *
 * Purpose:
 * Controls the execution of all raster and font tests.
 *
 * Parameters:
 * None.
 *
 * Returns:
 * 0 if the automatic character test passes.
 * 1 if the automatic character test fails.
 *----------------------------------------------------------*/

int main()
{
    
    UINT32 *base;

    /* Stores the result of the automatic character test */
    int character_result;

   
    base = (UINT32 *)Physbase();

    
    clear_screen(base);

    plot_string((UINT8 *)base, 100, 160,
                "COMP 2659 - FALL 2026");

    plot_string((UINT8 *)base, 130, 160,
                "RASTER AND FONT LIBRARY TEST");

    wait_for_key(base);


    /*---------------- RASTER PLOTTING FUNCTION TESTS ----------------*/

    /* Testing individual pixels */
    testPixels(base);

    /* Test horizontal and vertical lines */
    testHorizontalVertical(base);

    /* Testing general lines */
    testLines(base);

    /* Testing rectangles and squares */
    testRectanglesSquares(base);

    /* Testing triangles */
    testTriangles(base);

    /* Testing all three bitmap sizes */
    testBitmaps(base);

    /* Testing clearing rectangular regions */
    testClearRegion(base);

    /* Testing screen boundary clipping */
    testClipping(base);

    /* Testing clearing the entire screen */
    testClearScreen(base);


    /*----------------------- FONT TESTING -----------------------*/

    /* Run the automatic character data test */
    character_result = test_character_data((UINT8 *)base);

    /* Clear the screen before displaying the result */
    clear_screen(base);

    /* Display the automatic test heading */
    plot_string((UINT8 *)base, 50, 100,
                "AUTOMATIC FONT TEST");

    /* Check whether the character test returned 1 */
    if (character_result)
    {
        /* Display a successful test result */
        plot_string((UINT8 *)base, 80, 100,
                    "CHARACTER DATA: PASS");
    }
    else
    {
        /* Display an unsuccessful test result */
        plot_string((UINT8 *)base, 80, 100,
                    "CHARACTER DATA: FAIL");
    }

    /* Wait before starting the visual font tests */
    wait_for_key(base);


    /*---------------- FONT TESTS ------------------*/

    /* Test individual characters */
    testCharacters((UINT8 *)base);

    /* Test strings */
    testStrings((UINT8 *)base);

    /* Test all printable ASCII characters */
    testAllCharacters((UINT8 *)base);

    /* Test all eight possible bit alignments */
    testFontAlignment((UINT8 *)base);

    /* Test direct glyph rendering */
    testGlyphs((UINT8 *)base);

    /* Test invalid and control characters */
    testControlCharacters((UINT8 *)base);

    /* Test font transparency */
    testFontTransparency((UINT8 *)base);

    /* Test font boundary clipping */
    testFontClipping((UINT8 *)base);


    /*------------- COMPLETION SCREEN --------------*/

    /* Clear the screen */
    clear_screen(base);

    /* Inform the user that all tests have finished */
    plot_string((UINT8 *)base, 160, 160,
                "ALL TESTS COMPLETED");

    /* Check the automatic character test result */
    if (character_result)
    {
        /* Display the successful result */
        plot_string((UINT8 *)base, 190, 160,
                    "AUTOMATIC FONT TEST PASSED");
    }
    else
    {
        /* Display the unsuccessful result */
        plot_string((UINT8 *)base, 190, 160,
                    "AUTOMATIC FONT TEST FAILED");
    }

    /* Display instructions for exiting the program */
    plot_string((UINT8 *)base, 220, 160,
                "Press any key to exit");

    /* Wait for the user to press a key */
    Cnecin();

    /* Clear the screen before exiting */
    clear_screen(base);

    /* Check whether the automatic test failed */
    if (!character_result)
    {
        /* Return an unsuccessful exit status */
        return 1;
    }

    /* Return a successful exit status */
    return 0;
}


/*----------------------------------------------------------
 * Function: wait_for_key
 *
 * Purpose:
 * Displays a message and pauses execution until the user
 * presses a key. This allows the user to inspect each test.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void wait_for_key(UINT32 *base)
{
    /* Display instructions near the bottom of the screen */
    plot_string((UINT8 *)base, 380, 10,
                "Press any key to continue");

    /* Wait for keyboard input */
    Cnecin();
}


/*----------------------------------------------------------
 * Function: test_pixels
 *
 * Purpose:
 * Tests plotting individual pixels, consecutive pixels,
 * diagonal patterns and pixels at the screen boundaries.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testPixels(UINT32 *base)
{
    /* Loop counter */
    int i;

    /* Clear the screen before drawing */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 1: PIXELS");

    /* Plot a pixel at row 50, column 50 */
    plot_pixel((UINT8 *)base, 50, 50);

    /* Plot a pixel at row 50, column 60 */
    plot_pixel((UINT8 *)base, 50, 60);

    /* Plot a pixel at row 50, column 70 */
    plot_pixel((UINT8 *)base, 50, 70);

    /* Repeat 16 times to cross a byte boundary */
    for (i = 0; i < 16; i++)
    {
        /* Plot consecutive pixels along row 70 */
        plot_pixel((UINT8 *)base, 70, 40 + i);
    }

    /* Repeat 100 times to create a diagonal line */
    for (i = 0; i < 100; i++)
    {
        /* Increase both the row and column by one */
        plot_pixel((UINT8 *)base,
                   100 + i, 100 + i);
    }

    /* Plot a pixel in the top-left corner */
    plot_pixel((UINT8 *)base, 0, 0);

    /* Plot a pixel in the top-right corner */
    plot_pixel((UINT8 *)base, 0, 639);

    /* Plot a pixel in the bottom-left corner */
    plot_pixel((UINT8 *)base, 399, 0);

    /* Plot a pixel in the bottom-right corner */
    plot_pixel((UINT8 *)base, 399, 639);

    /* Pause so the user can inspect the pixels */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testHorizontalVertical
 *
 * Purpose:
 * Tests horizontal and vertical lines of different lengths,
 * unaligned starting positions, intersecting lines and
 * lines with lengths of zero or one.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testHorizontalVertical(UINT32 *base)
{
    /* Clear the previous test */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 2: HORIZONTAL AND VERTICAL");

    /* Draw a horizontal line 100 pixels long */
    plot_horizontal_line(base, 50, 50, 100);

    /* Draw a horizontal line 200 pixels long */
    plot_horizontal_line(base, 70, 50, 200);

    /* Draw a horizontal line 300 pixels long */
    plot_horizontal_line(base, 90, 50, 300);

    /* Draw a line starting at an unaligned column */
    plot_horizontal_line(base, 120, 53, 100);

    /* Draw another line at a different bit offset */
    plot_horizontal_line(base, 140, 57, 100);

    /* Draw a vertical line 50 pixels long */
    plot_vertical_line(base, 180, 50, 50);

    /* Draw a vertical line 100 pixels long */
    plot_vertical_line(base, 180, 100, 100);

    /* Draw a vertical line 150 pixels long */
    plot_vertical_line(base, 180, 150, 150);

    /* Draw the horizontal part of an intersection */
    plot_horizontal_line(base, 250, 250, 200);

    /* Draw the vertical part of an intersection */
    plot_vertical_line(base, 150, 350, 200);

    /* Test a horizontal line containing one pixel */
    plot_horizontal_line(base, 320, 500, 1);

    /* Test a vertical line containing one pixel */
    plot_vertical_line(base, 340, 500, 1);

    /* Test a zero-length horizontal line */
    plot_horizontal_line(base, 350, 500, 0);

    /* Test a zero-length vertical line */
    plot_vertical_line(base, 360, 500, 0);

    /* Wait for the user to inspect the lines */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testLines
 *
 * Purpose:
 * Tests the general line drawing function in all eight
 * octants, including horizontal and vertical lines.
 *
 * Also tests a line with identical starting and ending
 * coordinates.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testLines(UINT32 *base)
{
    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 3: GENERAL LINES");

    /* Draw a steep line upwards and to the left */
    plot_line(base, 200, 320, 50, 270);

    /* Draw a steep line upwards and to the right */
    plot_line(base, 200, 320, 50, 370);

    /* Draw a shallow line upwards and to the right */
    plot_line(base, 200, 320, 150, 550);

    /* Draw a shallow line downwards and to the right */
    plot_line(base, 200, 320, 250, 550);

    /* Draw a steep line downwards and to the right */
    plot_line(base, 200, 320, 350, 370);

    /* Draw a steep line downwards and to the left */
    plot_line(base, 200, 320, 350, 270);

    /* Draw a shallow line downwards and to the left */
    plot_line(base, 200, 320, 250, 90);

    /* Draw a shallow line upwards and to the left */
    plot_line(base, 200, 320, 150, 90);

    /* Draw a horizontal line towards the right */
    plot_line(base, 200, 320, 200, 550);

    /* Draw a horizontal line towards the left */
    plot_line(base, 200, 320, 200, 90);

    /* Draw a vertical line upwards */
    plot_line(base, 200, 320, 50, 320);

    /* Draw a vertical line downwards */
    plot_line(base, 200, 320, 350, 320);

    /* Test identical endpoints; should draw one pixel */
    plot_line(base, 50, 50, 50, 50);

    /* Pause for visual inspection */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testRectanglesSquares
 *
 * Purpose:
 * Tests rectangles and squares of different dimensions,
 * nested squares and shapes with dimensions of zero or one.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testRectanglesSquares(UINT32 *base)
{
    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 4: RECTANGLES AND SQUARES");

    /* Draw a rectangle with dimensions 60 and 120 */
    plot_rectangle(base, 50, 50, 60, 120);

    /* Draw a rectangle with dimensions 100 and 150 */
    plot_rectangle(base, 50, 220, 100, 150);

    /* Draw a rectangle with dimensions 120 and 80 */
    plot_rectangle(base, 50, 420, 120, 80);

    /* Draw a square with a side length of 40 pixels */
    plot_square(base, 200, 50, 40);

    /* Draw a square with a side length of 80 pixels */
    plot_square(base, 200, 150, 80);

    /* Draw a square with a side length of 120 pixels */
    plot_square(base, 200, 300, 120);

    /* Draw the outer square of a nested pattern */
    plot_square(base, 200, 480, 100);

    /* Draw the middle square */
    plot_square(base, 220, 500, 60);

    /* Draw the innermost square */
    plot_square(base, 240, 520, 20);

    /* Test a rectangle with a length of one */
    plot_rectangle(base, 340, 50, 1, 100);

    /* Test a rectangle with a width of one */
    plot_rectangle(base, 200, 450, 100, 1);

    /* Test a square containing only one pixel */
    plot_square(base, 340, 250, 1);

    /* Test a rectangle with a zero length */
    plot_rectangle(base, 350, 300, 0, 50);

    /* Test a rectangle with a zero width */
    plot_rectangle(base, 350, 300, 50, 0);

    /* Test a square with a zero side length */
    plot_square(base, 350, 400, 0);

    /* Pause for visual inspection */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testTriangles
 *
 * Purpose:
 * Tests right-angled triangles in all four supported
 * directions, invalid directions and zero dimensions.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testTriangles(UINT32 *base)
{
    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 5: TRIANGLES");

    /* Display the label for direction 0 */
    plot_string((UINT8 *)base, 40, 100,
                "Direction 0");

    /* Draw a triangle with its right angle at the top-left */
    plot_triangle(base, 60, 100, 120, 100, 0);

    /* Display the label for direction 1 */
    plot_string((UINT8 *)base, 40, 380,
                "Direction 1");

    /* Draw a triangle with its right angle at the top-right */
    plot_triangle(base, 60, 500, 120, 100, 1);

    /* Display the label for direction 2 */
    plot_string((UINT8 *)base, 340, 100,
                "Direction 2");

    /* Draw a triangle with its right angle at the bottom-left */
    plot_triangle(base, 320, 100, 120, 100, 2);

    /* Display the label for direction 3 */
    plot_string((UINT8 *)base, 340, 380,
                "Direction 3");

    /* Draw a triangle with its right angle at the bottom-right */
    plot_triangle(base, 320, 500, 120, 100, 3);

    /* Test an invalid direction; should draw nothing */
    plot_triangle(base, 180, 300, 50, 50, 4);

    /* Test a triangle with a zero base */
    plot_triangle(base, 180, 300, 0, 50, 0);

    /* Test a triangle with a zero height */
    plot_triangle(base, 180, 300, 50, 0, 0);

    /* Pause for visual inspection */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testBitmaps
 *
 * Purpose:
 * Tests 8-bit, 16-bit and 32-bit bitmap rendering at
 * all eight possible bit offsets.
 *
 * Also tests bitmap transparency and zero-height bitmaps.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testBitmaps(UINT32 *base)
{
    /* Stores the current bit offset */
    int offset;

    /* Stores the starting column of each bitmap */
    int col;

    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 6: BITMAPS");

    /* Display the label for 8-bit bitmaps */
    plot_string((UINT8 *)base, 40, 40,
                "8-bit bitmaps");

    /* Display the label for 16-bit bitmaps */
    plot_string((UINT8 *)base, 120, 40,
                "16-bit bitmaps");

    /* Display the label for 32-bit bitmaps */
    plot_string((UINT8 *)base, 200, 40,
                "32-bit bitmaps");

    /* Repeat once for every possible bit offset */
    for (offset = 0; offset < 8; offset++)
    {
        /*
         * Calculate the starting column.
         * Shifting left by 6 multiplies the offset by 64.
         * Adding offset tests a different bit alignment.
         */
        col = 40 + (offset << 6) + offset;

        /* Draw an 8-bit bitmap with a height of 8 */
        plot_8bit_bitmap((UINT8 *)base,
                         70, col, bitmap8, 8);

        /* Draw a 16-bit bitmap with a height of 16 */
        plot_16bit_bitmap((UINT16 *)base,
                          150, col, bitmap16, 16);

        /* Draw a 32-bit bitmap with a height of 10 */
        plot_32bit_bitmap(base,
                          230, col, bitmap32, 10);
    }

    /* Display the transparency test label */
    plot_string((UINT8 *)base, 280, 40,
                "Transparency test");

    /* Draw a horizontal line behind the bitmaps */
    plot_horizontal_line(base, 315, 40, 400);

    /* Draw an 8-bit bitmap over the line */
    plot_8bit_bitmap((UINT8 *)base,
                     312, 80, bitmap8, 8);

    /* Draw a 16-bit bitmap over the line */
    plot_16bit_bitmap((UINT16 *)base,
                      308, 180, bitmap16, 16);

    /* Draw a 32-bit bitmap over the line */
    plot_32bit_bitmap(base,
                      310, 300, bitmap32, 10);

    /* Test an 8-bit bitmap with zero height */
    plot_8bit_bitmap((UINT8 *)base,
                     350, 100, bitmap8, 0);

    /* Test a 16-bit bitmap with zero height */
    plot_16bit_bitmap((UINT16 *)base,
                      350, 200, bitmap16, 0);

    /* Test a 32-bit bitmap with zero height */
    plot_32bit_bitmap(base,
                      350, 300, bitmap32, 0);

    /* Pause for visual inspection */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testClearRegion
 *
 * Purpose:
 * Tests clearing specific rectangular areas of the screen,
 * including aligned and unaligned regions, single pixels
 * and regions with zero dimensions.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testClearRegion(UINT32 *base)
{
    /* Stores the current screen row */
    int row;

    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 7: CLEAR REGION");

    /* Repeat for rows 50 through 299 */
    for (row = 50; row < 300; row++)
    {
        /* Draw a horizontal line to create a filled region */
        plot_horizontal_line(base, row, 50, 540);
    }

    /* Display instructions before clearing the regions */
    plot_string((UINT8 *)base, 330, 10,
                "Press any key to clear regions");

    /* Wait so the user can see the filled rectangle */
    Cnecin();

    /* Clear the previous instruction from the screen */
    clear_region(base, 330, 10, 8, 400);

    /* Clear a rectangle starting at a byte-aligned column */
    clear_region(base, 80, 80, 60, 120);

    /* Clear a rectangle starting at an unaligned column */
    clear_region(base, 80, 253, 60, 107);

    /* Clear a larger rectangular region */
    clear_region(base, 180, 150, 80, 300);

    /* Clear a single pixel */
    clear_region(base, 60, 60, 1, 1);

    /* Test clearing a region with zero length */
    clear_region(base, 50, 50, 0, 100);

    /* Test clearing a region with zero width */
    clear_region(base, 50, 50, 100, 0);

    /* Wait so the user can inspect the cleared regions */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testClipping
 *
 * Purpose:
 * Tests whether raster functions correctly handle drawing
 * partially or completely outside the screen boundaries.
 *
 * Pixels outside the screen should not be written into
 * memory.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testClipping(UINT32 *base)
{
    /* Clear the screen */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 8: SCREEN CLIPPING");

    /* Draw a horizontal line crossing the left boundary */
    plot_horizontal_line(base, 60, -50, 100);

    /* Draw a horizontal line crossing the right boundary */
    plot_horizontal_line(base, 60, 590, 100);

    /* Draw a vertical line crossing the top boundary */
    plot_vertical_line(base, -50, 100, 100);

    /* Draw a vertical line crossing the bottom boundary */
    plot_vertical_line(base, 350, 100, 100);

    /* Draw a general line starting outside the screen */
    plot_line(base, -50, -50, 150, 150);

    /* Draw a general line ending outside the screen */
    plot_line(base, 250, 500, 450, 700);

    /* Draw a rectangle crossing the left boundary */
    plot_rectangle(base, 120, -30, 80, 100);

    /* Draw a rectangle crossing the right boundary */
    plot_rectangle(base, 120, 600, 80, 100);

    /* Draw a square crossing the bottom boundary */
    plot_square(base, 350, 200, 100);

    /* Draw a triangle crossing the right boundary */
    plot_triangle(base, 250, 610, 80, 80, 0);

    /* Draw an 8-bit bitmap crossing the left boundary */
    plot_8bit_bitmap((UINT8 *)base,
                     100, -4, bitmap8, 8);

    /* Draw a 16-bit bitmap crossing the right boundary */
    plot_16bit_bitmap((UINT16 *)base,
                      220, 632, bitmap16, 16);

    /* Draw a 32-bit bitmap crossing the bottom boundary */
    plot_32bit_bitmap(base,
                      395, 400, bitmap32, 10);

    /* Draw an 8-bit bitmap crossing the top boundary */
    plot_8bit_bitmap((UINT8 *)base,
                     -4, 400, bitmap8, 8);

    /* Attempt to draw a pixel above the screen */
    plot_pixel((UINT8 *)base, -1, 100);

    /* Attempt to draw a pixel below the screen */
    plot_pixel((UINT8 *)base, 400, 100);

    /* Attempt to draw a pixel left of the screen */
    plot_pixel((UINT8 *)base, 100, -1);

    /* Attempt to draw a pixel right of the screen */
    plot_pixel((UINT8 *)base, 100, 640);

    /* Attempt to draw a horizontal line below the screen */
    plot_horizontal_line(base, 400, 100, 50);

    /* Attempt to draw a vertical line right of the screen */
    plot_vertical_line(base, 100, 640, 50);

    /* Draw a line for testing clear_region clipping */
    plot_horizontal_line(base, 280, 0, 50);

    /* Clear a region that starts outside the left boundary */
    clear_region(base, 280, -10, 1, 30);

    /* Pause for visual inspection */
    wait_for_key(base);
}


/*----------------------------------------------------------
 * Function: testClearScreen
 *
 * Purpose:
 * Fills the entire framebuffer with pixels and then calls
 * clear_screen() to verify that the screen becomes blank.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testClearScreen(UINT32 *base)
{
    /* Stores the current screen row */
    int row;

    /* Clear the previous test */
    clear_screen(base);

    /* Display the test heading */
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 9: CLEAR SCREEN");

    /* Inform the user that the screen will be filled */
    plot_string((UINT8 *)base, 30, 10,
                "Press any key to fill the screen");

    /* Wait before filling the screen */
    Cnecin();

    /* Repeat once for every screen row */
    for (row = 0; row < SCREEN_HEIGHT; row++)
    {
        /* Draw a horizontal line across the entire row */
        plot_horizontal_line(base, row, 0, SCREEN_WIDTH);
    }

    /* Wait so the user can inspect the filled screen */
    Cnecin();

    /* Clear every pixel from the framebuffer */
    clear_screen(base);

    /* Wait so the user can inspect the blank screen */
    Cnecin();
}


/*----------------------------------------------------------
 * Function: testCharacterData
 *
 * Purpose:
 * Automatically verifies that plot_character() writes the
 * correct bitmap data into the framebuffer.
 *
 * The character A is drawn at row 0, column 0. Each row
 * of the resulting bitmap is compared with the expected
 * hexadecimal value from font.c.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * 1 if every byte matches the expected bitmap.
 * 0 if any byte does not match.
 *----------------------------------------------------------*/

static int testCharacterData(UINT8 *base)
{
    /* Expected bitmap data for the character A */
    static const UINT8 expected_a[8] =
    {
        0x00,   /* Row 0 */
        0x78,   /* Row 1 */
        0x84,   /* Row 2 */
        0x84,   /* Row 3 */
        0xFC,   /* Row 4 */
        0x84,   /* Row 5 */
        0x84,   /* Row 6 */
        0x00    /* Row 7 */
    };

    /* Pointer used to examine framebuffer bytes */
    UINT8 *address;

    /* Loop counter for the eight character rows */
    int i;

    /* Clear the screen to remove existing pixel data */
    clear_screen((UINT32 *)base);

    /* Draw A at the top-left corner of the screen */
    plot_character(base, 0, 0, 'A');

    /* Start examining memory at the framebuffer address */
    address = base;

    /* Repeat once for each row of the character */
    for (i = 0; i < FONT_HEIGHT; i++)
    {
        /* Compare the actual byte with the expected byte */
        if (*address != expected_a[i])
        {
            /* Return failure if the bytes do not match */
            return 0;
        }

        /*
         * Move to the same column in the next screen row.
         * Each monochrome screen row contains 80 bytes.
         */
        address = address + ROW_BYTES;
    }

    /* Return success if every byte matched */
    return 1;
}


/*----------------------------------------------------------
 * Function: testCharacters
 *
 * Purpose:
 * Tests rendering individual uppercase letters, lowercase
 * letters, numbers and special characters.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testCharacters(UINT8 *base)
{
    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 1: INDIVIDUAL CHARACTERS");

    /* Draw uppercase A */
    plot_character(base, 50, 50, 'A');

    /* Draw uppercase B */
    plot_character(base, 50, 70, 'B');

    /* Draw uppercase C */
    plot_character(base, 50, 90, 'C');

    /* Draw lowercase a */
    plot_character(base, 100, 50, 'a');

    /* Draw lowercase b */
    plot_character(base, 100, 70, 'b');

    /* Draw lowercase c */
    plot_character(base, 100, 90, 'c');

    /* Draw the number 1 */
    plot_character(base, 150, 50, '1');

    /* Draw the number 2 */
    plot_character(base, 150, 70, '2');

    /* Draw the number 3 */
    plot_character(base, 150, 90, '3');

    /* Draw an exclamation mark */
    plot_character(base, 200, 50, '!');

    /* Draw an at symbol */
    plot_character(base, 200, 70, '@');

    /* Draw a number sign */
    plot_character(base, 200, 90, '#');

    /* Draw a question mark */
    plot_character(base, 200, 110, '?');

    /* Draw the special face glyph stored as a backtick */
    plot_character(base, 250, 50, '`');

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testStrings
 *
 * Purpose:
 * Tests rendering strings containing letters, numbers,
 * special characters and spaces.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testStrings(UINT8 *base)
{
    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 2: STRINGS");

    /* Draw a basic string */
    plot_string(base, 50, 50,
                "Hello World!");

    /* Draw all uppercase letters */
    plot_string(base, 80, 50,
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ");

    /* Draw all lowercase letters */
    plot_string(base, 110, 50,
                "abcdefghijklmnopqrstuvwxyz");

    /* Draw all decimal digits */
    plot_string(base, 140, 50,
                "0123456789");

    /* Draw a string containing special characters */
    plot_string(base, 170, 50,
                "!@#$%^&*()-_=+[]{}");

    /* Draw a string containing letters and numbers */
    plot_string(base, 200, 50,
                "COMP 2659 - Fall 2026");

    /* Draw a sentence containing every alphabet letter */
    plot_string(base, 230, 50,
                "The quick brown fox jumps over the lazy dog.");

    /* Test single spaces between characters */
    plot_string(base, 260, 50,
                "A B C D E");

    /* Test multiple consecutive spaces */
    plot_string(base, 290, 50,
                "A    B    C");

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testAllCharacters
 *
 * Purpose:
 * Displays all 95 printable ASCII characters from the
 * space character (32) to the tilde character (126).
 *
 * Characters are arranged into rows of 24.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testAllCharacters(UINT8 *base)
{
    /* Stores the current ASCII character value */
    int i;

    /* Stores the current screen row */
    int row;

    /* Stores the current screen column */
    int col;

    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 3: ALL PRINTABLE ASCII");

    /* Set the starting row */
    row = 50;

    /* Set the starting column */
    col = 40;

    /* Loop through every printable ASCII character */
    for (i = 32; i <= 126; i++)
    {
        /* Convert the ASCII value to a character and draw it */
        plot_character(base, row, col, (char)i);

        /* Move 24 pixels to the right */
        col = col + 24;

        /* Check whether the current row is full */
        if (col >= 616)
        {
            /* Reset the column to the left side */
            col = 40;

            /* Move down 32 pixels to the next row */
            row = row + 32;
        }
    }

    /* Explain what is displayed */
    plot_string(base, 220, 40,
                "All 95 printable characters shown above.");

    /* Explain why the first character is invisible */
    plot_string(base, 250, 40,
                "The first character is a blank space.");

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testFontAlignment
 *
 * Purpose:
 * Tests character and string rendering at all eight
 * possible bit offsets within a framebuffer byte.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testFontAlignment(UINT8 *base)
{
    /* Stores the current bit offset */
    int i;

    /* Stores the row used for each test */
    int row;

    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 4: FONT ALIGNMENT");

    /* Display the column labels */
    plot_string(base, 30, 10,
                "Offset  Character  String");

    /* Loop through bit offsets 0 through 7 */
    for (i = 0; i < 8; i++)
    {
        /*
         * Calculate the row for the current test.
         * Shifting left by 5 multiplies i by 32.
         */
        row = 50 + (i << 5);

        /* Convert the offset into its printable digit */
        plot_character(base, row, 20,
                       (char)('0' + i));

        /* Draw A at the current bit offset */
        plot_character(base, row, 80 + i, 'A');

        /* Draw a string at the same bit offset */
        plot_string(base, row, 160 + i,
                    "Hello World!");
    }

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testGlyphs
 *
 * Purpose:
 * Compares characters drawn using plot_character() with
 * glyphs drawn directly from the font array using
 * plot_8bit_bitmap() and GLYPH_START().
 *
 * Both sets of characters should appear identical.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testGlyphs(UINT8 *base)
{
    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 5: DIRECT GLYPH RENDERING");

    /* Display the label for normal character rendering */
    plot_string(base, 40, 20,
                "Using plot_character:");

    /* Draw A using the character function */
    plot_character(base, 60, 40, 'A');

    /* Draw B using the character function */
    plot_character(base, 60, 60, 'B');

    /* Draw C using the character function */
    plot_character(base, 60, 80, 'C');

    /* Display the label for direct bitmap rendering */
    plot_string(base, 100, 20,
                "Using GLYPH_START:");

    /* Obtain the glyph address of A and draw its bitmap */
    plot_8bit_bitmap(base, 120, 40,
                     GLYPH_START('A'), FONT_HEIGHT);

    /* Obtain the glyph address of B and draw its bitmap */
    plot_8bit_bitmap(base, 120, 60,
                     GLYPH_START('B'), FONT_HEIGHT);

    /* Obtain the glyph address of C and draw its bitmap */
    plot_8bit_bitmap(base, 120, 80,
                     GLYPH_START('C'), FONT_HEIGHT);

    /* Explain the expected result */
    plot_string(base, 160, 20,
                "Both rows should look identical.");

    /* Display the special glyph label */
    plot_string(base, 200, 20,
                "Special face glyph:");

    /* Draw the face glyph directly from the font array */
    plot_8bit_bitmap(base, 220, 40,
                     GLYPH_START('`'), FONT_HEIGHT);

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testControlCharacters
 *
 * Purpose:
 * Tests whether non-printable characters, empty strings
 * and null string pointers are handled correctly.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testControlCharacters(UINT8 *base)
{
    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 6: CONTROL CHARACTERS");

    /* Explain the expected result */
    plot_string(base, 40, 20,
                "The rectangle should remain empty.");

    /* Draw a rectangle around the invalid character tests */
    plot_rectangle((UINT32 *)base,
                   80, 20, 100, 400);

    /* Attempt to draw the bell control character */
    plot_character(base, 100, 40, CHAR_BEL);

    /* Attempt to draw the horizontal tab character */
    plot_character(base, 100, 60, CHAR_TAB);

    /* Attempt to draw the line feed character */
    plot_character(base, 100, 80, CHAR_LF);

    /* Attempt to draw the vertical tab character */
    plot_character(base, 100, 100, CHAR_VT);

    /* Attempt to draw the form feed character */
    plot_character(base, 100, 120, CHAR_FF);

    /* Attempt to draw the carriage return character */
    plot_character(base, 100, 140, CHAR_CR);

    /* Attempt to draw the delete character */
    plot_character(base, 100, 160, CHAR_DEL);

    /* Attempt to draw the null character */
    plot_character(base, 120, 40, '\0');

    /* Attempt to draw a character outside printable ASCII */
    plot_character(base, 120, 60, (char)255);

    /* Draw a space, which should produce no visible pixels */
    plot_character(base, 120, 80, ' ');

    /* Test drawing an empty string */
    plot_string(base, 140, 40, "");

    /* Test passing a null pointer instead of a string */
    plot_string(base, 140, 60, (char *)0);

    /* Display the embedded tab test label */
    plot_string(base, 220, 20,
                "Embedded tab:");

    /* Test a tab between two printable characters */
    plot_string(base, 240, 20, "A\tB");

    /* Display the embedded newline test label */
    plot_string(base, 270, 20,
                "Embedded newline:");

    /* Test a newline between two printable characters */
    plot_string(base, 290, 20, "A\nB");

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testFontTransparency
 *
 * Purpose:
 * Tests whether character and string rendering preserves
 * existing pixels in the framebuffer.
 *
 * The background should remain visible because bitmap
 * rendering uses an OR operation rather than replacing
 * the existing pixel data.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testFontTransparency(UINT8 *base)
{
    /* Stores the current screen row */
    int row;

    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 7: FONT TRANSPARENCY");

    /* Draw a horizontal line behind the text */
    plot_horizontal_line((UINT32 *)base,
                         103, 20, 400);

    /* Draw text over the existing horizontal line */
    plot_string(base, 100, 40,
                "TRANSPARENT TEXT");

    /* Explain the expected result */
    plot_string(base, 130, 20,
                "The horizontal line should remain intact.");

    /* Loop through every second row from 180 to 218 */
    for (row = 180; row < 220; row = row + 2)
    {
        /* Draw a horizontal line to create a striped pattern */
        plot_horizontal_line((UINT32 *)base,
                             row, 20, 400);
    }

    /* Draw a string over the striped background */
    plot_string(base, 190, 40,
                "Hello World!");

    /* Test whether spaces preserve the background pixels */
    plot_string(base, 205, 40,
                "A     B");

    /* Explain the expected transparency behaviour */
    plot_string(base, 250, 20,
                "Existing pixels should not be erased.");

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}


/*----------------------------------------------------------
 * Function: testFontClipping
 *
 * Purpose:
 * Tests drawing characters and strings partially or
 * completely outside the screen boundaries.
 *
 * Only pixels within the screen should be displayed.
 *
 * Parameters:
 * base - Starting address of the framebuffer.
 *
 * Returns:
 * Nothing.
 *----------------------------------------------------------*/

static void testFontClipping(UINT8 *base)
{
    /* Clear the screen */
    clear_screen((UINT32 *)base);

    /* Display the test heading */
    plot_string(base, 10, 10,
                "FONT TEST 8: FONT CLIPPING");

    /* Draw a character crossing the left boundary */
    plot_character(base, 50, -4, 'A');

    /* Draw a character crossing the right boundary */
    plot_character(base, 50, 636, 'A');

    /* Draw a character crossing the top boundary */
    plot_character(base, -4, 320, 'A');

    /* Draw a character crossing the bottom boundary */
    plot_character(base, 396, 320, 'A');

    /* Draw a string starting outside the left boundary */
    plot_string(base, 100, -12,
                "LEFT EDGE");

    /* Draw a string extending beyond the right boundary */
    plot_string(base, 150, 600,
                "RIGHT EDGE");

    /* Draw a string partially above the screen */
    plot_string(base, -4, 100,
                "TOP EDGE");

    /* Draw a string partially below the screen */
    plot_string(base, 396, 100,
                "BOTTOM EDGE");

    /* Attempt to draw a character completely above the screen */
    plot_character(base, -20, 100, 'A');

    /* Attempt to draw a character completely below the screen */
    plot_character(base, 400, 100, 'A');

    /* Attempt to draw a character completely left of the screen */
    plot_character(base, 200, -8, 'A');

    /* Attempt to draw a character completely right of the screen */
    plot_character(base, 200, 640, 'A');

    /* Attempt to draw a string completely below the screen */
    plot_string(base, 400, 100,
                "OFFSCREEN");

    /* Attempt to draw a string completely right of the screen */
    plot_string(base, 200, 640,
                "OFFSCREEN");

    /* Pause for visual inspection */
    wait_for_key((UINT32 *)base);
}