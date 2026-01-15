#include "RGB.h"
#include "VGA.h"

void SSIInit() {
    SSIDisable(SSI0_BASE);
    SSIDisable(SSI1_BASE);
    SSIDisable(SSI2_BASE);

    SSIClockSourceSet(SSI0_BASE, SSI_CLOCK_SYSTEM);
    SSIClockSourceSet(SSI1_BASE, SSI_CLOCK_SYSTEM);
    SSIClockSourceSet(SSI2_BASE, SSI_CLOCK_SYSTEM);

    SSIConfigSetExpClk(
        SSI0_BASE,
        SysCtlClockGet(),
        SSI_FRF_TI,
        SSI_MODE_MASTER,
        SSI_CONFIG_FREQUENCY,
        SSI_CONFIG_BITS
    );

    SSIConfigSetExpClk(
        SSI1_BASE,
        SysCtlClockGet(),
        SSI_FRF_TI,
        SSI_MODE_MASTER,
        SSI_CONFIG_FREQUENCY,
        SSI_CONFIG_BITS
    );

    SSIConfigSetExpClk(
        SSI2_BASE,
        SysCtlClockGet(),
        SSI_FRF_TI,
        SSI_MODE_MASTER,
        SSI_CONFIG_FREQUENCY,
        SSI_CONFIG_BITS
    );

    SSIEnable(SSI0_BASE);
    SSIEnable(SSI1_BASE);
    SSIEnable(SSI2_BASE);

    SSIDMAEnable(SSI0_BASE, SSI_DMA_TX);
    SSIDMAEnable(SSI1_BASE, SSI_DMA_TX);
    SSIDMAEnable(SSI2_BASE, SSI_DMA_TX);
}

void uDMAInit() {
    // Configure Timers 1A, 1B, 2A as 16-bit PWM
    TimerConfigure(TIMER1_BASE, TIMER_CFG_SPLIT_PAIR | TIMER_CFG_A_PERIODIC | TIMER_CFG_B_PERIODIC);
    TimerConfigure(TIMER2_BASE, TIMER_CFG_SPLIT_PAIR | TIMER_CFG_A_PERIODIC);

    // 1056 px clks per line
    TimerLoadSet(TIMER1_BASE, TIMER_A, H_WHOLE_LINE - 1);
    TimerLoadSet(TIMER1_BASE, TIMER_B, H_WHOLE_LINE - 1);
    TimerLoadSet(TIMER2_BASE, TIMER_A, H_WHOLE_LINE - 1);

    // Start RED
    TimerMatchSet(TIMER1_BASE, TIMER_A, (H_WHOLE_LINE - (H_SYNC_PULSE + H_BACK_PULSE)) - 1);

    // Start GREEN
    TimerMatchSet(TIMER1_BASE, TIMER_B, (H_WHOLE_LINE - (H_SYNC_PULSE + H_BACK_PULSE)) - 1);

    // Start BLUE
    TimerMatchSet(TIMER2_BASE, TIMER_A, (H_WHOLE_LINE - (H_SYNC_PULSE + H_BACK_PULSE)) - 1);

    TimerDMAEventSet(TIMER1_BASE, TIMER_DMA_CAPMATCH_A | TIMER_DMA_CAPMATCH_B);
    TimerDMAEventSet(TIMER2_BASE, TIMER_DMA_CAPMATCH_A);

    TimerIntDisable(TIMER1_BASE, TIMER_TIMA_TIMEOUT | TIMER_TIMB_TIMEOUT);
    TimerIntDisable(TIMER2_BASE, TIMER_TIMA_TIMEOUT);

    TimerIntEnable(TIMER1_BASE, TIMER_TIMA_MATCH | TIMER_TIMB_MATCH);
    TimerIntEnable(TIMER2_BASE, TIMER_TIMA_MATCH);

    uDMAEnable();
    uDMAControlBaseSet(&uDMAControlTable[0]);

    /**
     * This part is extremely important!
     * The Tiva C μDMA Channel Assignments uses "Ch #" and "Enc #"
     * to activate the specific peripheral
     *
     * Edit: Use Timers to sync up to the hsync
     */
    uDMAChannelAssign(RED_UDMA_CHANNEL_ENCODING);
    uDMAChannelAssign(GREEN_UDMA_CHANNEL_ENCODING);
    uDMAChannelAssign(BLUE_UDMA_CHANNEL_ENCODING);

    uDMAChannelAttributeDisable(RED_UDMA_CHANNEL,
        UDMA_ATTR_ALTSELECT | UDMA_ATTR_USEBURST | UDMA_ATTR_HIGH_PRIORITY | UDMA_ATTR_REQMASK
    );
    uDMAChannelAttributeDisable(GREEN_UDMA_CHANNEL,
        UDMA_ATTR_ALTSELECT | UDMA_ATTR_USEBURST | UDMA_ATTR_HIGH_PRIORITY | UDMA_ATTR_REQMASK
    );
    uDMAChannelAttributeDisable(BLUE_UDMA_CHANNEL,
        UDMA_ATTR_ALTSELECT | UDMA_ATTR_USEBURST | UDMA_ATTR_HIGH_PRIORITY | UDMA_ATTR_REQMASK
    );

    uDMAChannelControlSet(
        RED_UDMA_CHANNEL | UDMA_PRI_SELECT,
        UDMA_CONTROL_SIZE
    );

    uDMAChannelControlSet(
        GREEN_UDMA_CHANNEL | UDMA_PRI_SELECT,
        UDMA_CONTROL_SIZE
    );

    uDMAChannelControlSet(
        BLUE_UDMA_CHANNEL | UDMA_PRI_SELECT,
        UDMA_CONTROL_SIZE
    );
}


uint16_t redBuffer[FRAME_BUFFER_WIDTH_BIT];
inline void uDMASendDataToSSI(uint32_t line) {
    const uint32_t offset = line * FRAME_BUFFER_WIDTH_BIT;

    int i;
    for(i = 0; i < FRAME_BUFFER_WIDTH_BIT; i++) {
        if(line > FRAME_BUFFER_PIXEL_HEIGHT) {
            continue;
        }

        redBuffer[i] = frame_buffer[i + offset];
    }

    uDMAChannelTransferSet(
        RED_UDMA_CHANNEL | UDMA_PRI_SELECT,
        UDMA_MODE_BASIC,
        redBuffer,
        SSI_RED_VOID_PTR,
        UDMA_TRANSFER_BITS
    );

    // I have no idea how to sync up RGB together
    // Put the RGB pins together for now

//    uDMAChannelTransferSet(
//        GREEN_UDMA_CHANNEL | UDMA_PRI_SELECT,
//        UDMA_MODE_BASIC,
//        redBuffer,
//        SSI_GREEN_VOID_PTR,
//        UDMA_TRANSFER_BITS
//    );
//
//    uDMAChannelTransferSet(
//        BLUE_UDMA_CHANNEL | UDMA_PRI_SELECT,
//        UDMA_MODE_BASIC,
//        redBuffer,
//        SSI_BLUE_VOID_PTR,
//        UDMA_TRANSFER_BITS
//    );

    uDMAChannelEnable(RED_UDMA_CHANNEL);
//    uDMAChannelEnable(GREEN_UDMA_CHANNEL);
//    uDMAChannelEnable(BLUE_UDMA_CHANNEL);
}


void RGBInit() {
    /*
    // Smiley face
    int i;
    int left_eye = 100 * 8;
    int right_eye = 100 * 8 + 6;
    int eye_height = 100;

    for(i = 0; i < eye_height; i++) {
        frame_buffer[(i * 8) + left_eye] = 0xFFFF;
        frame_buffer[(i * 8) + right_eye] = 0xFFFF;
    }

    int vline_start = 400 * 8;
    int vline_end = 500 * 8;

    for(i = vline_start; i < vline_end + 8; i++) {
        frame_buffer[i] = 0xFFFF;
    }
    */

    /**
     * RED      => PA5
     * GREEN    => PD3/PF1 (Preferred PD3)
     * BLUE     => PB7
     */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI1);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI2);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UDMA);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER1);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER2);

    // Wait for peripherals to be ready
    while(
        !SysCtlPeripheralReady(SYSCTL_PERIPH_SSI0) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_SSI1) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_SSI2) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_UDMA) ||

        !SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER1) ||
        !SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER2)
    );

    GPIOPinConfigure(GPIO_PA5_SSI0TX);
    GPIOPinTypeSSI(GPIO_PORTA_BASE, GPIO_PIN_5);
    GPIOPadConfigSet(GPIO_PORTA_BASE, GPIO_PIN_5, GPIO_STRENGTH_12MA, GPIO_PIN_TYPE_STD);

    GPIOPinConfigure(GPIO_PD3_SSI1TX);
    GPIOPinTypeSSI(GPIO_PORTD_BASE, GPIO_PIN_3);
    GPIOPadConfigSet(GPIO_PORTD_BASE, GPIO_PIN_3, GPIO_STRENGTH_12MA, GPIO_PIN_TYPE_STD);

    GPIOPinConfigure(GPIO_PB7_SSI2TX);
    GPIOPinTypeSSI(GPIO_PORTB_BASE, GPIO_PIN_7);
    GPIOPadConfigSet(GPIO_PORTB_BASE, GPIO_PIN_7, GPIO_STRENGTH_12MA, GPIO_PIN_TYPE_STD);

    SSIInit();
    uDMAInit();
}
