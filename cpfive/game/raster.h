/*
 * File:        raster.h
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Holds all the function declarations for the raster library to use.
 */
#ifndef RASTER_H
#define RASTER_H
#include "types.h"
UINT16 *get_video_base(void);
void set_video_base(UINT16 *base);
void clear_screen(UINT32 *base);
void clear_region(UINT32 *base, int row, int col, UINT16 length, UINT16 width);
void plot_pixel(UINT8 *base, int row, int col);
void plot_horizontal_line(UINT32 *base, int row, int col, UINT16 length);
void plot_vertical_line(UINT32 *base, int row, int col, UINT16 length);
void plot_line(UINT32 *base, int start_row, int start_col, int end_row, int end_col);
void plot_rectangle(UINT32 *base, int row, int col, UINT16 length, UINT16 width);
void plot_square(UINT32 *base, int row, int col, UINT16 side);
void plot_triangle(UINT32 *base, int row, int col, UINT16 triangle_base, UINT16 height, UINT8 direction);
void plot_8bit_bitmap(UINT8 *base, int row, int col, const UINT8 *bitmap, UINT16 height);
void plot_16bit_bitmap(UINT16 *base, int row, int col, const UINT16 *bitmap, UINT16 height);
void plot_32bit_bitmap(UINT32 *base, int row, int col, const UINT32 *bitmap, UINT16 height);
void plot_character(UINT8 *base, int row, int col, char ch);
void plot_string(UINT8 *base, int row, int col, char *ch);
#endif
