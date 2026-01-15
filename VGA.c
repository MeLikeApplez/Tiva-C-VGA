#include "RGB.h"
#include "VGA.h"

inline void HSyncISR() {
    TimerIntClear(WTIMER2_BASE, TIMER_TIMB_MATCH | TIMER_TIMB_TIMEOUT);

    if(h_visible) {
        h_line++;

        uDMASendDataToSSI(h_line);
    }

    h_visible = !h_visible;
}


void VSyncISR() {
    TimerIntClear(WTIMER3_BASE, TIMER_TIMB_MATCH | TIMER_TIMB_TIMEOUT);

    // Doing this allows for the hsync to correctly line up and synchronize
    // Once it goes past the visible area, overflow it so it goes back to zero
    if(v_visible) {
        h_line = -28;
    }

    v_visible = !v_visible;
}

void HSyncInit(uint32_t duration, uint32_t sync_pulse, uint32_t visible_line) {
    /**
     * HSYNC => (PD0 / White Wire)
     */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_WTIMER2);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    GPIOPinConfigure(GPIO_PD0_WT2CCP0);
    GPIOPinTypeTimer(GPIO_PORTD_BASE, GPIO_PIN_0);

    // TIMER_A => PWM(TIMER_CFG_A_PWM)
    // TIMER_B => ISR(TIMER_CFG_B_PERIODIC)
    TimerConfigure(WTIMER2_BASE, TIMER_CFG_SPLIT_PAIR | TIMER_CFG_A_PWM | TIMER_CFG_B_PERIODIC);

//    printf("\nFull Duration: %d\nHSYNC Pulse Duration: %d\n", duration, sync_pulse);

    TimerLoadSet(WTIMER2_BASE, TIMER_A, duration - 1);
    TimerMatchSet(WTIMER2_BASE, TIMER_A, sync_pulse - 1);

    TimerLoadSet(WTIMER2_BASE, TIMER_B, duration - 1);
    TimerMatchSet(WTIMER2_BASE, TIMER_B, (duration - visible_line) - 1);

    // Active Low Output => (..., ..., true)
    // Active High Output => (..., ..., false)
    TimerControlLevel(WTIMER2_BASE, TIMER_A, false);

    // Enabling TIMER_B Interrupts
    TimerIntEnable(WTIMER2_BASE, TIMER_TIMB_MATCH | TIMER_TIMB_TIMEOUT);
    TimerIntRegister(WTIMER2_BASE, TIMER_B, HSyncISR);
}

void VSyncInit(uint32_t duration, uint32_t sync_pulse, uint32_t visible_line) {
    /**
     * VSYNC => (PD2 / Yellow Wire)
     */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_WTIMER3);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    GPIOPinConfigure(GPIO_PD2_WT3CCP0);
    GPIOPinTypeTimer(GPIO_PORTD_BASE, GPIO_PIN_2);

    // TIMER_A => PWM(TIMER_CFG_A_PWM)
    // TIMER_B => ISR(TIMER_CFG_B_PERIODIC)
    TimerConfigure(WTIMER3_BASE, TIMER_CFG_SPLIT_PAIR | TIMER_CFG_A_PWM | TIMER_CFG_B_PERIODIC);

//    printf("\nFull Duration: %d\nVSYNC Pulse Duration: %d\n", duration, sync_pulse);

    TimerLoadSet(WTIMER3_BASE, TIMER_A, duration - 1);
    TimerMatchSet(WTIMER3_BASE, TIMER_A, sync_pulse - 1);

    TimerLoadSet(WTIMER3_BASE, TIMER_B, duration - 1);
    TimerMatchSet(WTIMER3_BASE, TIMER_B, (duration - visible_line) - 1);

    // Active Low Output => (..., ..., true)
    // Active High Output => (..., ..., false)
    TimerControlLevel(WTIMER3_BASE, TIMER_A, false);

    // Enabling TIMER_B Interrupts
    TimerIntEnable(WTIMER3_BASE, TIMER_TIMB_MATCH | TIMER_TIMB_TIMEOUT);
    TimerIntRegister(WTIMER3_BASE, TIMER_B, VSyncISR);
}

void VGAInit(bool useLowResolutionScaling) {
    VGA_USE_LOW_RESOLUTION_SCALING = useLowResolutionScaling;

    /**
     * Set system clock to 40 MHz
     * SYSCTL_SYSDIV_2_5    => 80 MHz
     * SYSCTL_SYSDIV_4      => 50 MHz
     * SYSCTL_SYSDIV_5      => 40 MHz
     * SYSCTL_SYSDIV_10     => 20 MHz
     */
    SysCtlClockSet(SYSTEM_CLOCK);
    // Set PWM clock to current system clock speed
    SysCtlPWMClockSet(SYSCTL_PWMDIV_1);

    // Init global variables
    h_line = 0;
    v_line = 0;
    h_visible = false;
    v_visible = false;

    /**
     * Reference: 40 MHz
     * ------------------------
     * HSync Sync Pulse:    128 Ticks
     * HSync Visible Line:  800 Ticks
     * HSync Whole Line:    1,056 Ticks
     *
     * VSync Sync Pulse:    4 Ticks
     * VSync Visible Line:  600 Ticks
     * VSync Whole Line:    628 Ticks
     */

    RGBInit();

    HSyncInit(
        H_WHOLE_LINE,
        H_SYNC_PULSE,
        H_VISIBLE_LINE
    );

    VSyncInit(
        H_WHOLE_LINE * V_WHOLE_LINE,
        H_WHOLE_LINE * (V_WHOLE_LINE - V_SYNC_PULSE),
        H_WHOLE_LINE * V_VISIBLE_LINE
    );

    /**
     * Enable timers at the same time here.
     * For some reason, the system gets interrupted/delayed which doesn't sync up-
     * the hsync and vsync together.
     */

    TimerEnable(WTIMER2_BASE, TIMER_BOTH);
    TimerEnable(WTIMER3_BASE, TIMER_BOTH);

    TimerEnable(TIMER1_BASE, TIMER_BOTH);
    TimerEnable(TIMER2_BASE, TIMER_A);

    // Syncronize the timers together
    TimerSynchronize(WTIMER2_BASE, 0);
    TimerSynchronize(WTIMER2_BASE, WTIMER_2A_SYNC | WTIMER_2B_SYNC | WTIMER_3A_SYNC | WTIMER_3B_SYNC | TIMER_1A_SYNC | TIMER_1B_SYNC | TIMER_2A_SYNC);
}



