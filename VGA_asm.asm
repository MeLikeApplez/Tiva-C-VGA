; To include names declared in C
	.cdecls "VGA.h"
	.text

_SYSCTL_PERIPH_WTIMER3      .field  SYSCTL_PERIPH_WTIMER3
_SYSCTL_PERIPH_GPIOD        .field  SYSCTL_PERIPH_GPIOD

_GPIO_PD2_WT3CCP0           .field  GPIO_PD2_WT3CCP0
_GPIO_PORTD_BASE            .field  GPIO_PORTD_BASE
_GPIO_PIN_2                 .field  GPIO_PIN_2

_WTIMER3_BASE               .field  WTIMER3_BASE

_TIMER_CFG_SPLIT_PAIR       .field  TIMER_CFG_SPLIT_PAIR
_TIMER_CFG_A_PWM            .field  TIMER_CFG_A_PWM
_TIMER_CFG_B_PERIODIC       .field  TIMER_CFG_B_PERIODIC

_TIMER_A                    .field  TIMER_A
_TIMER_B                    .field  TIMER_B

_TIMER_TIMB_MATCH           .field  TIMER_TIMB_MATCH
_TIMER_TIMB_TIMEOUT         .field  TIMER_TIMB_TIMEOUT

							.global VSyncISR
_VSyncISR					.field  VSyncISR


        .global VSyncInit
        .asmfunc

VSyncInit

        PUSH    {r4, r5, r6, LR}

        MOV     r4, r0
        MOV     r5, r1
        MOV     r6, r2


        LDR     r0, _SYSCTL_PERIPH_WTIMER3
        BL      SysCtlPeripheralEnable


        LDR     r0, _SYSCTL_PERIPH_GPIOD
        BL      SysCtlPeripheralEnable

        LDR     r0, _GPIO_PD2_WT3CCP0
        BL      GPIOPinConfigure

        LDR     r0, _GPIO_PORTD_BASE
        LDR     r1, _GPIO_PIN_2
        BL      GPIOPinTypeTimer


        LDR     r0, _WTIMER3_BASE
        LDR     r2, _TIMER_CFG_SPLIT_PAIR
        LDR     r3, _TIMER_CFG_A_PWM
        ORR     r1, r2, r3
        LDR     r3, _TIMER_CFG_B_PERIODIC
        ORR     r1, r1, r3
        BL      TimerConfigure


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_A
        MOV     r2, r4
        SUBS    r2, r2, #1
        BL      TimerLoadSet


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_A
        MOV     r2, r5
        SUBS    r2, r2, #1
        BL      TimerMatchSet


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_B
        MOV     r2, r4
        SUBS    r2, r2, #1
        BL      TimerLoadSet


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_B
        MOV     r2, r4
        SUB     r2, r2, r6
        SUBS    r2, r2, #1
        BL      TimerMatchSet


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_A
        MOVS    r2, #0
        BL      TimerControlLevel


        LDR     r0, _WTIMER3_BASE
        LDR     r2, _TIMER_TIMB_MATCH
        LDR     r3, _TIMER_TIMB_TIMEOUT
        ORR     r1, r2, r3
        BL      TimerIntEnable


        LDR     r0, _WTIMER3_BASE
        LDR     r1, _TIMER_B
        LDR     r2, _VSyncISR
        BL      TimerIntRegister

        POP     {r4, r5, r6, PC}
        .endasmfunc
