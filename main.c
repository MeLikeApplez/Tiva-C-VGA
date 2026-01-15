#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <inc/hw_memmap.h>
#include <inc/hw_timer.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>
#include <driverlib/pin_map.h>
#include <driverlib/timer.h>

#include "launchpad.h"

#include "VGA.h"
#include "Screen.h"
#include "Seg7.h"

void HiMessage() {
    ClearScreen();

    // Letter "H"
    FillRect(25, 20, 5, 25, 1);
    FillRect(30, 30, 5, 5, 1);
    FillRect(35, 20, 5, 25, 1);

    // Letter "i"
    FillRect(50, 20, 5, 5, 1);
    FillRect(50, 30, 5, 15, 1);
}

void ByeMessage() {
    ClearScreen();

    // Letter "B"
    FillRect(0, 0, 5, 50, 1);
    FillRect(5, 0, 20, 5, 1);
    FillRect(5, 20, 20, 5, 1);
    FillRect(5, 45, 20, 5, 1);
    FillRect(25, 5, 5, 15, 1);
    FillRect(25, 25, 5, 20, 1);

    // Letter "Y"
    FillRect(40, 0, 5, 20, 1);
    FillRect(60, 0, 5, 20, 1);
    FillRect(40, 20, 25, 5, 1);
    FillRect(50, 25, 5, 25, 1);

    // Letter "E"
    FillRect(75, 0, 5, 50, 1);
    FillRect(75, 0, 20, 5, 1);
    FillRect(75, 20, 20, 5, 1);
    FillRect(75, 45, 20, 5, 1);
}

Seg7Display seg7 = {{0, 0, 0, 0, 0, 0}, 0, 0, 0, true};

Event push_button_event;

bool timeMessageEnabled = false;
bool buttonOneToggle = false;
bool lastButtonOneToggle = false;

void TimeMessage();
void UpdateTime() {
    seg7.colon_on = !seg7.colon_on;

    if(!seg7.colon_on) {
        TimeMessage();

        return;
    }

    seg7.seconds++;

    if(seg7.seconds >= 60) {
        seg7.minutes++;
        seg7.seconds = 0;
    }

    if(seg7.minutes >= 60) {
        seg7.hours++;
        seg7.minutes = 0;
    }

    if(seg7.hours >= 60) {
        seg7.hours = 0;
    }

    TimeMessage();
}

void TimeMessage() {
    uint32_t x = 10;
    uint32_t y = 20;

    DisplaySeg7(&seg7, x, y);
}

void CheckPushButton(Event *event) {
    int input = PushButtonRead();

    switch (input) {
        case 1:
            if(buttonOneToggle) {
                HiMessage();
            } else {
                ByeMessage();
            }

            buttonOneToggle = !buttonOneToggle;

            break;
        case 2:
            ClearScreen();
            UpdateTime();

            break;
    }


}

/**
 * ===VGA Tutorial===
 * PD0 => HSYNC
 * PD2 => VSYNC
 * PA5 => RGB
 */
int main(void) {
    LaunchPadInit();

    /*
     * THIS PARAMETER ENABLE/DISABLE "LOW RESOLUTION SCALING"
     * true => resolution = 100x60
     * false => resolution = 100x600
     *
     * This affects the drawing functions listed below
     * - FillRect()
     */
    VGAInit(true);

    /**
     * Screen size has a weird resolution of ~100x600
     * It's like that because of the weird limitations of the
     * frequency speed when sending pixel data + bad programming
     *
     * Check the Screen.h file for drawing functions and comments
     */

    // -----------Draw here-----------

//    ByeMessage();
//    HiMessage();
//    TimeMessage();

    /* Corner Checking
    // Top Left
    FillRect(0, 0, 5, 1, 1);
    FillRect(0, 0, 1, 5, 1);

    // Top Right
    FillRect(95, 0, 5, 1, 1);
    FillRect(99, 0, 1, 5, 1);

    // Bottom Left
    FillRect(0, 59, 5, 1, 1);
    FillRect(0, 55, 1, 5, 1);

    // Bottom Right
    FillRect(95, 59, 5, 1, 1);
    FillRect(99, 55, 1, 5, 1);

    int i;
    for(i = 0; i < 25; i++) {
        FillRect(5, 5 + i * 2, 90, 1, 1);
    }
    */

    // -----------Draw here-----------

    // Example: Display "Hi" using FillRect (super easy to use)
    /*
    // Letter "H"
    FillRect(25, 20, 5, 25, 1);
    FillRect(30, 30, 5, 5, 1);
    FillRect(35, 20, 5, 25, 1);

    // Letter "i"
    FillRect(50, 20, 5, 5, 1);
    FillRect(50, 30, 5, 15, 1);
    */

    // Example: Display "Hi" using SetPixel (easy to use)
    /*
    int i, j;
    for(i = 25; i < 30; i++) {
        for(j = 0; j < 200; j++) {
            // Letter "H"
            SetPixel(i, 200 + j, 1);

            if(j >= 75 && j <= 125) {
                SetPixel(i + 5, 200 + j, 1);
            }

            SetPixel(i + 10, 200 + j, 1);

            // Letter "i"
            if(!(j >= 35 && j <= 75)) {
                SetPixel(i + 30, 200 + j, 1);
            }
        }
    }
    */

    // Example: Display "Hi" using SetPixelChunks (hard to use)
    /*
    int i;

    for(i = 0; i < 300; i++) {
        // Letter "H"
        if(i >= 125 && i <= 175) {
            SetPixelChunk(2, 200 + i, 0xFFFF);
        } else {
            SetPixelChunk(2, 200 + i, 0xF00F);
        }

        // Letter "i"
        if(i >= 0 && i <= 50) {
            SetPixelChunk(4, 200 + i, 0xF000);
        } else if(i >= 125) {
            SetPixelChunk(4, 200 + i, 0xF000);
        }
    }
    */

    EventInit(&push_button_event, CheckPushButton);
    PushButtonEventRegister(&push_button_event);

    while(true) {
        // Wait for interrupt events (include callback events)
        asm("   wfi");

        // Try executing events
        EventExecute();
    }
}
