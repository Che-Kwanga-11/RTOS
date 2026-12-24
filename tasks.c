// Tasks
// J Losh

//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

//-----------------------------------------------------------------------------
// Device includes, defines, and assembler directives
//-----------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"
#include "gpio.h"
#include "wait.h"
#include "kernel.h"
#include "tasks.h"

// LEDs
#define BLUE_LED   PORTF,2 // on-board blue LED
#define RED_LED    PORTE,0 // off-board red LED
#define ORANGE_LED PORTA,2 // off-board orange LED
#define YELLOW_LED PORTA,3 // off-board yellow LED
#define GREEN_LED  PORTA,4 // off-board green LED

#define BLUE_LED_BITMAP          (*((volatile uint32_t *)(0x42000000 + (0x400253FC-0x40000000)*32 + 2*4)))
#define RED_LED_BITMAP           (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 0*4)))
#define ORANGE_LED_BITMAP        (*((volatile uint32_t *)(0x42000000 + (0x400043FC-0x40000000)*32 + 2*4)))
#define YELLOW_LED_BITMAP        (*((volatile uint32_t *)(0x42000000 + (0x400043FC-0x40000000)*32 + 3*4)))
#define GREEN_LED_BITMAP         (*((volatile uint32_t *)(0x42000000 + (0x400043FC-0x40000000)*32 + 4*4)))

// Buttons
#define B0_MASK PORTA,5
#define B1_MASK PORTE,1
#define B2_MASK PORTE,2
#define B3_MASK PORTE,3
#define B4_MASK PORTE,4
#define B5_MASK PORTE,5

#define B0                       (*((volatile uint32_t *)(0x42000000 + (0x400043FC-0x40000000)*32 + 5*4)))
#define B1                       (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 1*4)))
#define B2                       (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 2*4)))
#define B3                       (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 3*4)))
#define B4                       (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 4*4)))
#define B5                       (*((volatile uint32_t *)(0x42000000 + (0x400243FC-0x40000000)*32 + 5*4)))
//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------

// Initialize Hardware
void initHw(void)
{
    // Setup LEDs and pushbuttons
    SYSCTL_RCC_R = SYSCTL_RCC_XTAL_16MHZ | SYSCTL_RCC_OSCSRC_MAIN | SYSCTL_RCC_USESYSDIV | (4 << SYSCTL_RCC_SYSDIV_S);
    _delay_cycles(3);

    SYSCTL_RCGCTIMER_R = SYSCTL_RCGCTIMER_R0;
    _delay_cycles(6);

    // Enable push button clocks and external LEDs
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R0 | SYSCTL_RCGCGPIO_R4 | SYSCTL_RCGCGPIO_R5;
    _delay_cycles(3);

    // Configure onboard blue LED
    GPIO_PORTF_DIR_R |= 0x06;
    GPIO_PORTF_CR_R |= 0x01;
    GPIO_PORTF_DEN_R |= 0x1F;

    // Configure external LEDs
    selectPinPushPullOutput(RED_LED);       // RED LED
    selectPinPushPullOutput(ORANGE_LED);     // ORANGE LED
    selectPinPushPullOutput(YELLOW_LED);     // YELLOW LED
    selectPinPushPullOutput(GREEN_LED);      // GREEN LED

    // Configure push buttons
    enablePinPullup(B0_MASK);
    enablePinPullup(B1_MASK);
    enablePinPullup(B2_MASK);
    enablePinPullup(B3_MASK);
    enablePinPullup(B4_MASK);
    enablePinPullup(B5_MASK);

    selectPinDigitalInput(B0_MASK);
    selectPinDigitalInput(B1_MASK);
    selectPinDigitalInput(B2_MASK);
    selectPinDigitalInput(B3_MASK);
    selectPinDigitalInput(B4_MASK);
    selectPinDigitalInput(B5_MASK);

    TIMER0_CTL_R &= ~TIMER_CTL_TAEN;                                        // turn off timer
    TIMER0_CFG_R = TIMER_CFG_32_BIT_TIMER;                                  // configure as 32-bit timer (A+B)
    TIMER0_TAMR_R = TIMER_TAMR_TAMR_PERIOD | TIMER_TAMR_TACDIR;             // count up Periodic timer

    // Power-up flash
    setPinValue(GREEN_LED, 1);
    waitMicrosecond(250000);
    setPinValue(GREEN_LED, 0);
    waitMicrosecond(250000);

    setPinValue(BLUE_LED, 1);
    waitMicrosecond(250000);
    setPinValue(BLUE_LED, 0);
    waitMicrosecond(250000);

    setPinValue(RED_LED, 1);
    waitMicrosecond(250000);
    setPinValue(RED_LED, 0);
    waitMicrosecond(250000);

    setPinValue(YELLOW_LED, 1);
    waitMicrosecond(250000);
    setPinValue(YELLOW_LED, 0);
    waitMicrosecond(250000);

    setPinValue(ORANGE_LED, 1);
    waitMicrosecond(250000);
    setPinValue(ORANGE_LED, 0);
    waitMicrosecond(250000);


    NVIC_EN0_R |= NVIC_EN0_INT_M;
    NVIC_SYS_HND_CTRL_R |= NVIC_SYS_HND_CTRL_PNDSV| NVIC_SYS_HND_CTRL_SVCA;
}

uint8_t readPbs(void)
{
    uint8_t pbMask = 0;

    pbMask += (uint8_t) getPinValue(B5_MASK)^1;
    pbMask = pbMask << 1;
    pbMask += (uint8_t) getPinValue(B4_MASK)^1;
    pbMask = pbMask << 1;
    pbMask += (uint8_t) getPinValue(B3_MASK)^1;
    pbMask = pbMask << 1;
    pbMask += (uint8_t) getPinValue(B2_MASK)^1;
    pbMask = pbMask << 1;
    pbMask += (uint8_t) getPinValue(B1_MASK)^1;
    pbMask = pbMask << 1;
    pbMask += (uint8_t) getPinValue(B0_MASK)^1;

    return pbMask;
}

// one task must be ready at all times or the scheduler will fail
// the idle task is implemented for this purpose
void idle(void)
{
    while(true)
    {
        setPinValue(ORANGE_LED, 1);
        //waitMicrosecond(1000);
        setPinValue(ORANGE_LED, 0);
        yield();
    }
}

void flash4Hz(void)
{
    while(true)
    {
        setPinValue(GREEN_LED, !getPinValue(GREEN_LED));
        sleep(125);
    }
}

void oneshot(void)
{
    while(true)
    {
        wait(flashReq);
        setPinValue(YELLOW_LED, 1);
        sleep(1000);
        setPinValue(YELLOW_LED, 0);
    }
}

void partOfLengthyFn(void)
{
    // represent some lengthy operation
    //waitMicrosecond(990);
    // give another process a chance to run
    yield();
}

void lengthyFn(void)
{
    uint16_t i;
    while(true)
    {
        lock(resource);
        for (i = 0; i < 5000; i++)
        {
            partOfLengthyFn();
        }
        setPinValue(RED_LED, !getPinValue(RED_LED));
        unlock(resource);
    }
}

void readKeys(void)
{
    uint8_t buttons;
    while(true)
    {
        wait(keyReleased);
        buttons = 0;
        while (buttons == 0)
        {
            buttons = readPbs();
            yield();
        }
        post(keyPressed);
        if ((buttons & 1) != 0)
        {
            setPinValue(YELLOW_LED, !getPinValue(YELLOW_LED));
            setPinValue(RED_LED, 1);
        }
        if ((buttons & 2) != 0)
        {
            post(flashReq);
            setPinValue(RED_LED, 0);
        }
        if ((buttons & 4) != 0)
        {
            restartThread(flash4Hz);
        }
        if ((buttons & 8) != 0)
        {
            killThread(flash4Hz);
        }
        if ((buttons & 16) != 0)
        {
            setThreadPriority(lengthyFn, 4);
        }
        yield();
    }
}

void debounce(void)
{
    uint8_t count;
    while(true)
    {
        wait(keyPressed);
        count = 10;
        while (count != 0)
        {
            sleep(10);
            if (readPbs() == 0)
                count--;
            else
                count = 10;
        }
        post(keyReleased);
    }
}

void uncooperative(void)
{
    while(true)
    {
        while (readPbs() == 8)
        {
        }
        yield();
    }
}

void errant(void)
{
    uint32_t* p = (uint32_t*)0x20000000;
    while(true)
    {
        while (readPbs() == 32)
        {
            *p = 0;
        }
        yield();
    }
}

void important(void)
{
    while(true)
    {
        lock(resource);
        setPinValue(BLUE_LED, 1);
        sleep(1000);
        setPinValue(BLUE_LED, 0);
        unlock(resource);
    }
}
