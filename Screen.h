#ifndef SCREEN_H_
#define SCREEN_H_

#include <stdint.h>
#include <stdbool.h>
#include <inc/hw_memmap.h>
#include <inc/hw_ints.h>
#include <inc/hw_ssi.h>
#include <inc/hw_types.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>
#include <driverlib/pin_map.h>
#include <driverlib/timer.h>
#include <driverlib/ssi.h>
#include <driverlib/udma.h>
#include "launchpad.h"
#include "VGA.h"

// This defines the normal resolution scaled version screen of 100x600
#define SCREEN_WIDTH    100
#define SCREEN_HEIGHT   600

// This defines the "Low Resolution Scaled" version screen of 100x60
#define SCREEN_WIDTH_LRS    100
#define SCREEN_HEIGHT_LRS   60

#define FRAME_BUFFER_WIDTH_BIT      8
#define FRAME_BUFFER_PIXEL_HEIGHT   V_VISIBLE_LINE
#define FRAME_BUFFER_SIZE           (FRAME_BUFFER_WIDTH_BIT * FRAME_BUFFER_PIXEL_HEIGHT)

volatile uint16_t frame_buffer[FRAME_BUFFER_SIZE];

/**
 * Drawing a pixels starts from the top left to the bottom right
 *
 * Drawing function arguments:
 * uint32_t x => x coordinate
 * uint32_t y => y coordinate
 * uint32_t value => (0 = pixel off), (any number greater than 0 = pixel on)
 *
 * uint32_t width => number of pixels to fill relative to the x coordinate
 * uint32_t height => number of pixels to fill relative to the y coordinate
 */

void SetPixel(uint32_t x, uint32_t y, uint32_t value);
void SetPixelChunk(uint32_t x, uint32_t y, uint32_t value);
void FillRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t value);

void ClearScreen();

#endif
