/*
 * File:                test_ras.c
 * Course:              COMP 2659 - Computing Machinery II
 * Instructor:          Steve Kalmar
 * Team/Authors:        Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:             Tests the raster and font library functions by drawing various shapes, lines, bitmaps, and characters to the screen.
 *                      It also tests clipping of these things against the screen boundaries.
 *
 */
#include <osbind.h>    
#include "raster.h"    
#include "font.h"     


#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400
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

    /* Testing horizontal and vertical lines */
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

    /* Automatic character data test */
    character_result = testCharacterData((UINT8 *)base);

    clear_screen(base);

    plot_string((UINT8 *)base, 50, 100,
                "AUTOMATIC FONT TEST");

    /* Character data test result display */
    if (character_result)
    {
        plot_string((UINT8 *)base, 80, 100,
                    "CHARACTER DATA: PASS");
    }
    else
    {
        plot_string((UINT8 *)base, 80, 100,
                    "CHARACTER DATA: FAIL");
    }

    wait_for_key(base);


    /*---------------- FONT TESTS ------------------*/

    /* Testing individual characters */
    testCharacters((UINT8 *)base);

    /* Testing strings */
    testStrings((UINT8 *)base);

    /* Testing all printable ASCII characters */
    testAllCharacters((UINT8 *)base);

    /* Testing all eight possible bit alignments */
    testFontAlignment((UINT8 *)base);

    /* Testing direct glyph rendering */
    testGlyphs((UINT8 *)base);

    /* Testing invalid and control characters */
    testControlCharacters((UINT8 *)base);

    /* Testing font transparency */
    testFontTransparency((UINT8 *)base);

    /* Testing font boundary clipping */
    testFontClipping((UINT8 *)base);


    /*------------- COMPLETION SCREEN --------------*/

    
    clear_screen(base);

    plot_string((UINT8 *)base, 160, 160,
                "ALL TESTS COMPLETED");

    /* Automatic font test result display */
    if (character_result)
    {
        plot_string((UINT8 *)base, 190, 160,
                    "AUTOMATIC FONT TEST PASSED");
    }
    else
    {
        plot_string((UINT8 *)base, 190, 160,
                    "AUTOMATIC FONT TEST FAILED");
    }

    plot_string((UINT8 *)base, 220, 160,
                "Press any key to exit");

    Cnecin();

    clear_screen(base);

    if (!character_result)
    {
        return 1;
    }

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
    
    plot_string((UINT8 *)base, 380, 10,
                "Press any key to continue");

    Cnecin();
}


/*----------------------------------------------------------
 * Function: testPixels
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
    
    int i;    
    clear_screen(base);

    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 1: PIXELS");

    /* Plot a pixel at row 50, column 50 */
    plot_pixel((UINT8 *)base, 50, 50);

    /* Plot a pixel at row 50, column 60 */
    plot_pixel((UINT8 *)base, 50, 60);

    /* Plot a pixel at row 50, column 70 */
    plot_pixel((UINT8 *)base, 50, 70);

    /* Repeating 16 times to cross a byte boundary */
    for (i = 0; i < 16; i++)
    {
        plot_pixel((UINT8 *)base, 70, 40 + i);
    }

    /* Repeating 100 times to create a diagonal line */
    for (i = 0; i < 100; i++)
    {
      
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
    
    clear_screen(base);

    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 2: HORIZONTAL AND VERTICAL");

    /* Draws a horizontal line 100 pixels long */
    plot_horizontal_line(base, 50, 50, 100);

    /* Draws a horizontal line 200 pixels long */
    plot_horizontal_line(base, 70, 50, 200);

    /* Draws a horizontal line 300 pixels long */
    plot_horizontal_line(base, 90, 50, 300);

    /* Draws a line starting at an unaligned column */
    plot_horizontal_line(base, 120, 53, 100);

    /* Draws another line at a different bit offset */
    plot_horizontal_line(base, 140, 57, 100);

    /* Draws a vertical line 50 pixels long */
    plot_vertical_line(base, 180, 50, 50);

    /* Draws a vertical line 100 pixels long */
    plot_vertical_line(base, 180, 100, 100);

    /* Draws a vertical line 150 pixels long */
    plot_vertical_line(base, 180, 150, 150);

    /* Draws the horizontal part of an intersection */
    plot_horizontal_line(base, 250, 250, 200);

    /* Draws the vertical part of an intersection */
    plot_vertical_line(base, 150, 350, 200);

    /* Testing a horizontal line containing one pixel */
    plot_horizontal_line(base, 320, 500, 1);

    /* Testing a vertical line containing one pixel */
    plot_vertical_line(base, 340, 500, 1);

    /* Testing a horizontal line of 0 length*/
    plot_horizontal_line(base, 350, 500, 0);

    /* Test a vertical line of 0 length*/
    plot_vertical_line(base, 360, 500, 0);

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
    
    clear_screen(base);

    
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

    /* Test identical endpoints; expected result: should have only drawn one pixel */
    plot_line(base, 50, 50, 50, 50);

    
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
    
    clear_screen(base);

  
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 4: RECTANGLES AND SQUARES");

    /* Drawing a rectangle with dimensions 60 and 120 */
    plot_rectangle(base, 50, 50, 60, 120);

    /* Drawing a rectangle with dimensions 100 and 150 */
    plot_rectangle(base, 50, 220, 100, 150);

    /* Drawing a rectangle with dimensions 120 and 80 */
    plot_rectangle(base, 50, 420, 120, 80);

    /* Drawing a square with a side length of 40 pixels */
    plot_square(base, 200, 50, 40);

    /* Drawing a square with a side length of 80 pixels */
    plot_square(base, 200, 150, 80);

    /* Drawing a square with a side length of 120 pixels */
    plot_square(base, 200, 300, 120);

    /* Drawing the outer square of a nested pattern */
    plot_square(base, 200, 480, 100);

    /* Drawing the middle square */
    plot_square(base, 220, 500, 60);

    /* Drawing the innermost square */
    plot_square(base, 240, 520, 20);

    /* Testing a rectangle with a length of one */
    plot_rectangle(base, 340, 50, 1, 100);

    /* Testing a rectangle with a width of one */
    plot_rectangle(base, 200, 450, 100, 1);

    /* Testing a square containing only one pixel */
    plot_square(base, 340, 250, 1);

    /* Testing a rectangle with a zero length */
    plot_rectangle(base, 350, 300, 0, 50);

    /* Testing a rectangle with a zero width */
    plot_rectangle(base, 350, 350, 50, 0);

    /* Testing a square with a zero side length */
    plot_square(base, 350, 400, 0);

    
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
   
    clear_screen(base);

   
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 5: TRIANGLES");

    
    plot_string((UINT8 *)base, 40, 100,
                "Direction 0");

    /* Drawing a triangle with its right angle at the top-left */
    plot_triangle(base, 60, 100, 120, 100, 0);

  
    plot_string((UINT8 *)base, 40, 380,
                "Direction 1");

    /* Drawing a triangle with its right angle at the top-right */
    plot_triangle(base, 60, 500, 120, 100, 1);

   
    plot_string((UINT8 *)base, 340, 100,
                "Direction 2");

    /* Drawing a triangle with its right angle at the bottom-left */
    plot_triangle(base, 320, 100, 120, 100, 2);

    
    plot_string((UINT8 *)base, 340, 380,
                "Direction 3");

    /* Drawing a triangle with its right angle at the bottom-right */
    plot_triangle(base, 320, 500, 120, 100, 3);

    /* Testing an invalid direction; should draw nothing */
    plot_triangle(base, 180, 300, 50, 50, 4);

    /* Testing a triangle with a zero base */
    plot_triangle(base, 180, 300, 0, 50, 0);

    /* Testing a triangle with a zero height */
    plot_triangle(base, 180, 300, 50, 0, 0);

   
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
    
    int offset;
    int col;

   
    clear_screen(base);

    
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 6: BITMAPS");

    
    plot_string((UINT8 *)base, 40, 40,
                "8-bit bitmaps");

   
    plot_string((UINT8 *)base, 120, 40,
                "16-bit bitmaps");

    plot_string((UINT8 *)base, 200, 40,
                "32-bit bitmaps");

    
    for (offset = 0; offset < 8; offset++)
    {
        /*
         * Calculating the starting column.
         * Shifting left by 6 multiplies the offset by 64.
         * Adding offset tests a different bit alignment.
         */
        col = 40 + (offset << 6) + offset;

        /* Drawing an 8-bit bitmap with a height of 8 */
        plot_8bit_bitmap((UINT8 *)base,
                         70, col, bitmap8, 8);

        /* Drawing a 16-bit bitmap with a height of 16 */
        plot_16bit_bitmap((UINT16 *)base,
                          150, col, bitmap16, 16);

        /* Drawing a 32-bit bitmap with a height of 10 */
        plot_32bit_bitmap(base,
                          230, col, bitmap32, 32);
    }

    
    plot_string((UINT8 *)base, 280, 40,
                "Transparency test");

    /* Drawing a horizontal line behind the bitmaps */
    plot_horizontal_line(base, 315, 40, 400);

    /* Drawing an 8-bit bitmap over the line */
    plot_8bit_bitmap((UINT8 *)base,
                     312, 80, bitmap8, 8);

    /* Drawing a 16-bit bitmap over the line */
    plot_16bit_bitmap((UINT16 *)base,
                      308, 180, bitmap16, 16);

    /* Drawing a 32-bit bitmap over the line */
    plot_32bit_bitmap(base,
                      300, 300, bitmap32, 32);

    /* Testing an 8-bit bitmap with zero height */
    plot_8bit_bitmap((UINT8 *)base,
                     350, 100, bitmap8, 0);

    /* Testing a 16-bit bitmap with zero height */
    plot_16bit_bitmap((UINT16 *)base,
                      350, 200, bitmap16, 0);

    /* Testing a 32-bit bitmap with zero height */
    plot_32bit_bitmap(base,
                      350, 300, bitmap32, 0);

    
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
    
    int row;

  
    clear_screen(base);

   
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 7: CLEAR REGION");

    /* Making a filled rectangle on the screen */
    for (row = 50; row < 300; row++)
    {
        plot_horizontal_line(base, row, 50, 540);
    }

    plot_string((UINT8 *)base, 330, 10,
                "Press any key to clear regions");

   
    Cnecin();

    /* Clearing the previous instruction from the screen */
    clear_region(base, 330, 10, 8, 400);

    /* Clearing a rectangle starting at a byte-aligned column */
    clear_region(base, 80, 80, 60, 120);

    /* Clearing a rectangle starting at an unaligned column */
    clear_region(base, 80, 253, 60, 107);

    /* Clearing a larger rectangular region */
    clear_region(base, 180, 150, 80, 300);

    /* Clearing a single pixel */
    clear_region(base, 60, 60, 1, 1);

    /* Testing clearing a region with zero length */
    clear_region(base, 50, 50, 0, 100);

    /* Testing clearing a region with zero width */
    clear_region(base, 50, 50, 100, 0);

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
    
    clear_screen(base);

   
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 8: SCREEN CLIPPING");

    /* Drawing a horizontal line crossing the left boundary */
    plot_horizontal_line(base, 60, -50, 100);

    /* Drawing a horizontal line crossing the right boundary */
    plot_horizontal_line(base, 60, 590, 100);

    /* Drawing a vertical line crossing the top boundary */
    plot_vertical_line(base, -50, 100, 100);

    /* Drawing a vertical line crossing the bottom boundary */
    plot_vertical_line(base, 350, 100, 100);

    /* Drawing a general line starting outside the screen */
    plot_line(base, -50, -50, 150, 150);

    /* Drawing a general line ending outside the screen */
    plot_line(base, 250, 500, 450, 700);

    /* Drawing a rectangle crossing the left boundary */
    plot_rectangle(base, 120, -30, 80, 100);

    /* Drawing a rectangle crossing the right boundary */
    plot_rectangle(base, 120, 600, 80, 100);

    /* Drawing a square crossing the bottom boundary */
    plot_square(base, 350, 200, 100);

    /* Drawing a triangle crossing the right boundary */
    plot_triangle(base, 250, 610, 80, 80, 0);

    /* Drawing an 8-bit bitmap crossing the left boundary */
    plot_8bit_bitmap((UINT8 *)base,
                     100, -4, bitmap8, 8);

    /* Drawing a 16-bit bitmap crossing the right boundary */
    plot_16bit_bitmap((UINT16 *)base,
                      220, 632, bitmap16, 16);

    /* Drawing a 32-bit bitmap crossing the bottom boundary */
    plot_32bit_bitmap(base,
                      395, 400, bitmap32, 10);

    /* Drawing an 8-bit bitmap crossing the top boundary */
    plot_8bit_bitmap((UINT8 *)base,
                     -4, 400, bitmap8, 8);

    /* Attempting to draw a pixel above the screen */
    plot_pixel((UINT8 *)base, -1, 100);

    /* Attempting to draw a pixel below the screen */
    plot_pixel((UINT8 *)base, 400, 100);

    /* Attempting to draw a pixel left of the screen */
    plot_pixel((UINT8 *)base, 100, -1);

    /* Attempting to draw a pixel right of the screen */
    plot_pixel((UINT8 *)base, 100, 640);

    /* Attempting to draw a horizontal line below the screen */
    plot_horizontal_line(base, 400, 100, 50);

    /* Attempting to draw a vertical line right of the screen */
    plot_vertical_line(base, 100, 640, 50);

    /* Drawing a line for testing clear_region clipping */
    plot_horizontal_line(base, 280, 0, 50);

    /* Clear a region that starts outside the left boundary */
    clear_region(base, 280, -10, 1, 30);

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
    
    int row;

    clear_screen(base);

   
    plot_string((UINT8 *)base, 10, 10,
                "RASTER TEST 9: CLEAR SCREEN");

    
    plot_string((UINT8 *)base, 30, 10,
                "Press any key to fill the screen");

   
    Cnecin();

    /* Filling the screen */
    for (row = 0; row < SCREEN_HEIGHT; row++)
    {
        plot_horizontal_line(base, row, 0, SCREEN_WIDTH);
    }

    Cnecin();

    /* Clear the entire screen */
    clear_screen(base);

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

   
    int i;


    clear_screen((UINT32 *)base);

    /* Draw A at the top-left corner of the screen */
    plot_character(base, 0, 0, 'A');

    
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
         * Moving to the same column in the next screen row.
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
    
    clear_screen((UINT32 *)base);

    plot_string(base, 10, 10,
                "FONT TEST 1: INDIVIDUAL CHARACTERS");

    /* Drawing uppercase A */
    plot_character(base, 50, 50, 'A');

    /* Drawing uppercase B */
    plot_character(base, 50, 70, 'B');

    /* Drawing uppercase C */
    plot_character(base, 50, 90, 'C');

    /* Drawing lowercase a */
    plot_character(base, 100, 50, 'a');

    /* Drawing lowercase b */
    plot_character(base, 100, 70, 'b');

    /* Drawing lowercase c */
    plot_character(base, 100, 90, 'c');

    /* Drawing the number 1 */
    plot_character(base, 150, 50, '1');

    /* Drawing the number 2 */
    plot_character(base, 150, 70, '2');

    /* Drawing the number 3 */
    plot_character(base, 150, 90, '3');

    /* Drawing an exclamation mark */
    plot_character(base, 200, 50, '!');

    /* Drawing an at symbol */
    plot_character(base, 200, 70, '@');

    /* Drawing a number sign */
    plot_character(base, 200, 90, '#');

    /* Drawing a question mark */
    plot_character(base, 200, 110, '?');

    /* Drawing the special face glyph stored as a backtick */
    plot_character(base, 250, 50, '`');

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
   
    clear_screen((UINT32 *)base);

    
    plot_string(base, 10, 10,
                "FONT TEST 2: STRINGS");

    /* Drawing a basic string */
    plot_string(base, 50, 50,
                "Hello World!");

    /* Drawing all uppercase letters */
    plot_string(base, 80, 50,
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ");

    /* Drawing all lowercase letters */
    plot_string(base, 110, 50,
                "abcdefghijklmnopqrstuvwxyz");

    /* Drawing all decimal digits */
    plot_string(base, 140, 50,
                "0123456789");

    /* Drawing a string containing special characters */
    plot_string(base, 170, 50,
                "!@#$%^&*()-_=+[]{}");

    /* Drawing a string containing letters and numbers */
    plot_string(base, 200, 50,
                "COMP 2659 - Fall 2026");

    /* Drawing a sentence containing every alphabet letter */
    plot_string(base, 230, 50,
                "The quick brown fox jumps over the lazy dog.");

    /* Testing single spaces between characters */
    plot_string(base, 260, 50,
                "A B C D E");

    /* Testing multiple consecutive spaces */
    plot_string(base, 290, 50,
                "A    B    C");

   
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

    
    clear_screen((UINT32 *)base);

    
    plot_string(base, 10, 10,
                "FONT TEST 3: ALL PRINTABLE ASCII");

    
    row = 50;

   
    col = 40;

    /* Looping through every printable ASCII character */
    for (i = 32; i <= 126; i++)
    {
        /* Converting the ASCII value to a character and drawing it */
        plot_character(base, row, col, (char)i);

        /* Move 24 pixels to the right */
        col = col + 24;

        /* Checking to see if the row is full */
        if (col >= 616)
        {
            /* Reset the column to the left side */
            col = 40;

            /* Move down 32 pixels to the next row */
            row = row + 32;
        }
    }

    
    plot_string(base, 220, 40,
                "All 95 printable characters shown above.");

   
    plot_string(base, 250, 40,
                "The first character is a blank space.");

    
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

   
    clear_screen((UINT32 *)base);

   
    plot_string(base, 10, 10,
                "FONT TEST 4: FONT ALIGNMENT");

    plot_string(base, 30, 10, "Offset");
    plot_string(base, 30, 80, "Character");
    plot_string(base, 30, 160, "String");

    
    for (i = 0; i < 8; i++)
    {
        /*
         * Calculating the row for the current test.
         * Shifting left by 5 multiplies i by 32.
         */
        row = 50 + (i << 5);

        
        plot_character(base, row, 20,
                       (char)('0' + i));

        /* Drawing D at the current bit offset */
        plot_character(base, row, 80 + i, 'D');

        /* Draw a string at the same bit offset */
        plot_string(base, row, 160 + i,
                    "Hello World!");
    }

  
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
    
    clear_screen((UINT32 *)base);

  
    plot_string(base, 10, 10,
                "FONT TEST 5: DIRECT GLYPH RENDERING");

    
    plot_string(base, 40, 20,
                "Using plot_character:");

    /* Drawing A using the character function */
    plot_character(base, 60, 40, 'A');

    /* Drawing B using the character function */
    plot_character(base, 60, 60, 'B');

    /* Drawing C using the character function */
    plot_character(base, 60, 80, 'C');

   
    plot_string(base, 100, 20,
                "Using GLYPH_START:");

    /* Obtaining the glyph address of A and draw its bitmap */
    plot_8bit_bitmap(base, 120, 40,
                     GLYPH_START('A'), FONT_HEIGHT);

    /* Obtaining the glyph address of B and draw its bitmap */
    plot_8bit_bitmap(base, 120, 60,
                     GLYPH_START('B'), FONT_HEIGHT);

    /* Obtaining the glyph address of C and draw its bitmap */
    plot_8bit_bitmap(base, 120, 80,
                     GLYPH_START('C'), FONT_HEIGHT);

    
    plot_string(base, 160, 20,
                "Both rows should look identical.");

   
    plot_string(base, 200, 20,
                "Special face glyph:");

    /* Drawing the face glyph directly from the font array */
    plot_8bit_bitmap(base, 220, 40,
                     GLYPH_START('`'), FONT_HEIGHT);

   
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
   
    clear_screen((UINT32 *)base);

   
    plot_string(base, 10, 10,
                "FONT TEST 6: CONTROL CHARACTERS");

   
    plot_string(base, 40, 20,
                "The rectangle should remain empty.");

    /* Drawing a rectangle around the invalid character tests */
    plot_rectangle((UINT32 *)base,
                   80, 20, 100, 400);

    /* Attempting to draw the bell control character */
    plot_character(base, 100, 40, CHAR_BEL);

    /* Attempting to draw the horizontal tab character */
    plot_character(base, 100, 60, CHAR_TAB);

    /* Attempting to draw the line feed character */
    plot_character(base, 100, 80, CHAR_LF);

    /* Attempting to draw the vertical tab character */
    plot_character(base, 100, 100, CHAR_VT);

    /* Attempting to draw the form feed character */
    plot_character(base, 100, 120, CHAR_FF);

    /* Attempting to draw the carriage return character */
    plot_character(base, 100, 140, CHAR_CR);

    /* Attempting to draw the delete character */
    plot_character(base, 100, 160, CHAR_DEL);

    /* Attempting to draw the null character */
    plot_character(base, 120, 40, '\0');

    /* Attempting to draw a character outside printable ASCII */
    plot_character(base, 120, 60, (char)255);

    /* Drawing a space, which should produce no visible pixels */
    plot_character(base, 120, 80, ' ');

    /* Testing drawing an empty string */
    plot_string(base, 140, 40, "");

    /* Testing passing a null pointer instead of a string */
    plot_string(base, 140, 60, (char *)0);

    
    plot_string(base, 220, 20,
                "Embedded tab:");

    /* Testing a tab between two printable characters */
    plot_string(base, 240, 20, "A\tB");

    /* Displaying the embedded newline test label */
    plot_string(base, 270, 20,
                "Embedded newline:");

    /* Testing a newline between two printable characters */
    plot_string(base, 290, 20, "A\nB");

    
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

   
    clear_screen((UINT32 *)base);

    
    plot_string(base, 10, 10,
                "FONT TEST 7: FONT TRANSPARENCY");

    /* Drawing a horizontal line behind the text */
    plot_horizontal_line((UINT32 *)base,
                         103, 20, 400);

    /* Drawing text over the existing horizontal line */
    plot_string(base, 100, 40,
                "TRANSPARENT TEXT");

    
    plot_string(base, 130, 20,
                "The horizontal line should remain intact.");

   
    for (row = 180; row < 220; row = row + 2)
    {
        /* Drawing a horizontal line to create a striped pattern */
        plot_horizontal_line((UINT32 *)base,
                             row, 20, 400);
    }

    /* Drawing a string over the striped background */
    plot_string(base, 190, 40,
                "Hello World!");

    /* Testing whether spaces preserve the background pixels */
    plot_string(base, 205, 40,
                "A     B");

    
    plot_string(base, 250, 20,
                "Existing pixels should not be erased.");

   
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
   
    clear_screen((UINT32 *)base);

    
    plot_string(base, 10, 10,
                "FONT TEST 8: FONT CLIPPING");

    /* Drawing a character crossing the left boundary */
    plot_character(base, 50, -4, 'A');

    /* Drawing a character crossing the right boundary */
    plot_character(base, 50, 636, 'A');

    /* Drawing a character crossing the top boundary */
    plot_character(base, -4, 320, 'A');

    /* Drawing a character crossing the bottom boundary */
    plot_character(base, 396, 320, 'A');

    /* Drawing a string starting outside the left boundary */
    plot_string(base, 100, -12,
                "LEFT EDGE");

    /* Drawing a string extending beyond the right boundary */
    plot_string(base, 150, 600,
                "RIGHT EDGE");

    /* Drawing a string partially above the screen */
    plot_string(base, -4, 100,
                "TOP EDGE");

    /* Drawing a string partially below the screen */
    plot_string(base, 396, 100,
                "BOTTOM EDGE");

    /* Attempting to draw a character completely above the screen */
    plot_character(base, -20, 100, 'A');

    /* Attempting to draw a character completely below the screen */
    plot_character(base, 400, 100, 'A');

    /* Attempting to draw a character completely left of the screen */
    plot_character(base, 200, -8, 'A');

    /* Attempting to draw a character completely right of the screen */
    plot_character(base, 200, 640, 'A');

    /* Attempting to draw a string completely below the screen */
    plot_string(base, 400, 100,
                "OFFSCREEN");

    /* Attempting to draw a string completely right of the screen */
    plot_string(base, 200, 640,
                "OFFSCREEN");

    
    wait_for_key((UINT32 *)base);
}