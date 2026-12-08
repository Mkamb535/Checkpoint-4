COMP 2659 - Raster library (assembly-oriented C version)

FILES
  types.h        Integer typedefs for Atari ST C
  font.h         Instructor-provided 8x8 font declarations/macros
  font.c         Instructor-provided 95 printable ASCII glyphs
  raster.h       Raster public function declarations
  raster.c       Assembly-oriented C raster implementation
  test_raster.c  Framebuffer and font tests

FONT
  Glyphs are 8 consecutive bytes per character, starting at ASCII space.
  Glyph address: font + ((character - ' ') << 3).
  No set_font_table() is needed. Unsupported characters draw nothing.

BUILD
  Compile and link raster.c, font.c, and test_raster.c with cc68x using
  your instructor's build instructions or Makefile.

  Optional host-side validation (not an Atari ST build):
    gcc -std=c89 -Wall -Wextra -pedantic raster.c font.c test_raster.c -o test_raster
    ./test_raster

NOTES
  All drawing routines clip writes to the 640x400 framebuffer.
  The code is C, intentionally written for easier Devpac 68000 translation.
  It is not a completed assembly implementation.
  Host-side GCC tests passed; cc68x/Devpac compatibility has not been tested.
  When replacing C routines with assembly, do not link duplicate definitions.
