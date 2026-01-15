#ifndef RGB_H_
#define RGB_H_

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
#include "Screen.h"

uint8_t uDMAControlTable[1024] __attribute__ ((aligned (1024)));

#define SSI_CONFIG_BITS         16
#define UDMA_TRANSFER_BITS      8
#define UDMA_CONTROL_SIZE       (UDMA_SIZE_16 | UDMA_SRC_INC_16 | UDMA_DST_INC_NONE | UDMA_ARB_8)
//#define UDMA_CONTROL_SIZE       (UDMA_SIZE_8 | UDMA_SRC_INC_8 | UDMA_DST_INC_NONE | UDMA_ARB_4)
// frequency = (SSI_BITS * PIXEL_FREQUENCY) / (PIXEL_SPAN)
//#define SSI_CONFIG_FREQUENCY    ((UDMA_TRANSFER_BITS * PIXEL_FREQ_HZ) / H_VISIBLE_LINE)
#define SSI_CONFIG_FREQUENCY    5000000

#define SSI_RED_VOID_PTR    (void*)(SSI0_BASE + SSI_O_DR)
#define SSI_GREEN_VOID_PTR  (void*)(SSI1_BASE + SSI_O_DR)
#define SSI_BLUE_VOID_PTR   (void*)(SSI2_BASE + SSI_O_DR)

// Look at the Tiva C datasheet for the correct channels
#define RED_UDMA_CHANNEL_ENCODING    UDMA_CH20_TIMER1A
#define GREEN_UDMA_CHANNEL_ENCODING  UDMA_CH21_TIMER1B
#define BLUE_UDMA_CHANNEL_ENCODING   UDMA_CH14_TIMER2A
#define RED_UDMA_CHANNEL    20
#define GREEN_UDMA_CHANNEL  21
#define BLUE_UDMA_CHANNEL   14

void uDMASendDataToSSI();
void RGBInit();

#endif
