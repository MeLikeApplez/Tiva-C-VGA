#ifndef VGA_H_
#define VGA_H_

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

// Reference: http://www.tinyvga.com/vga-timing/800x600@60Hz
// General Timing
#define SYSTEM_CLOCK (SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN)
#define REFRESH_RATE_HZ 60
#define PIXEL_FREQ_HZ 40000000

// Resolution
#define H_VISIBLE_LINE 800
#define V_VISIBLE_LINE 600

// Horizontal Timing
#define H_FRONT_PORCH 40
#define H_SYNC_PULSE 128
#define H_BACK_PULSE 88
#define H_WHOLE_LINE (H_VISIBLE_LINE + H_FRONT_PORCH + H_SYNC_PULSE + H_BACK_PULSE)

// Vertical Timing
#define V_FRONT_PORCH 1
#define V_SYNC_PULSE 4
#define V_BACK_PULSE 23
#define V_WHOLE_LINE (V_VISIBLE_LINE + V_FRONT_PORCH + V_SYNC_PULSE + V_BACK_PULSE)

volatile uint32_t h_line;
volatile bool h_visible;
volatile uint32_t v_line;
volatile bool v_visible;

/**
 * Sync GPIO Pins
 * --------------
 * PD0 => HSYNC
 * PD2 => VSYNC
 *
 * RGB GPIO Pins
 * -------------
 * PD6 => R0
 * PC7 => R1
 * PC6 => G0
 * PC5 => G1
 * PC4 => B0
 * PB3 => B1
 */

/**
 * GPIO ports, labeled A, B, C, D, E, F
 * Port    Pins
 * ---------------
 * GPIOA   PA0–PA7
 * GPIOB   PB0–PB7
 * GPIOC   PC0–PC7
 * GPIOD   PD0–PD7
 * GPIOE   PE0–PE5
 * GPIOF   PF0–PF4
 *
 * @            => GPIO Pin Label
 * #            => GPIO Pin Number
 * Peripheral   => SYSCTL_PERIPH_GPIO@
 * Base         => GPIO_PORT@_BASE
 *
 * Example:
 * Pin Label    => B
 * Pin Number   => GPIO_PIN_7
 * Peripheral   => SYSCTL_PERIPH_GPIOB
 * Base         => GPIO_PORTB_BASE
 */

bool VGA_USE_LOW_RESOLUTION_SCALING;

void VGAInit(bool useLowResolutionScaling);

#endif
