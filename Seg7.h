#ifndef SEG7_H_
#define SEG7_H_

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

#include "Screen.h"

typedef struct {
    uint8_t digit[6];
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    bool colon_on;
} Seg7Display;

void DrawDigit(uint32_t x, uint32_t y, uint8_t digit);
void DrawColon(uint32_t x, uint32_t y, uint8_t value);

void DisplaySeg7(Seg7Display *seg7, uint32_t x, uint32_t y);

#endif
