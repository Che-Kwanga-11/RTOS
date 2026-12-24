// Shell functions
// J Losh

//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

//-----------------------------------------------------------------------------
// Device includes, defines, and assembler directives
//-----------------------------------------------------------------------------
#include "asm.h"
#include "faults.h"
#include "shell.h"
#include <stdbool.h>
#include "tm4c123gh6pm.h"
#include "uart0.h"

//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------


// REQUIRED: code this function
void mpuFaultIsr(void)
{
    char pid[8] = "00";
    char hexString[9];
    putsUart0("\nMPU Fault in process ");
    putsUart0(pid);
    putsUart0("\n");

    putsUart0("PSP: ");
    hex2Str(hexString, __getPSP());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("MSP: ");
    hex2Str(hexString, __getMSP());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("PC: ");
    hex2Str(hexString, __getPC());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("LR: ");
    hex2Str(hexString,__getLR());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R0: ");
    hex2Str(hexString, __getR0());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R1: ");
    hex2Str(hexString, __getR1());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R2: ");
    hex2Str(hexString, __getR2());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R3: ");
    hex2Str(hexString, __getR3());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R12: ");
    hex2Str(hexString, __getR12());
    putsUart0(hexString);
    putsUart0("\n");

    //NVIC_INT_CTRL_R |= NVIC_INT_CTRL_PEND_SV;
    while(1){}
}

// REQUIRED: code this function
void hardFaultIsr(void)
{
    char pid[8] = "00";
    char hexString[9];
    putsUart0("\nHard Fault in process ");
    putsUart0(pid);
    putsUart0("\n");

    putsUart0("PSP: ");
    hex2Str(hexString, __getPSP());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("MSP: ");
    hex2Str(hexString, __getMSP());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("PC: ");
    hex2Str(hexString, __getPC());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("LR: ");
    hex2Str(hexString, __getLR());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R0: ");
    hex2Str(hexString, __getR0());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R1: ");
    hex2Str(hexString, __getR1());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R2: ");
    hex2Str(hexString, __getR2());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R3: ");
    hex2Str(hexString, __getR3());
    putsUart0(hexString);
    putsUart0("\n");

    putsUart0("R12: ");
    hex2Str(hexString, __getR12());
    putsUart0(hexString);
    putsUart0("\n");
    while(1){}
}

// REQUIRED: code this function
void busFaultIsr(void)
{
    char pid[8] = "00";
    putsUart0("\nBus Fault in process ");
    putsUart0(pid);
    putsUart0("\n");
    while(1){}
}

// REQUIRED: code this function
void usageFaultIsr(void)
{
    char pid[8] = "00";
    putsUart0("\nUsage Fault in process ");
    putsUart0(pid);
    putsUart0("\n");
    while(1){}
}

void pendSvISR(void)
{
    char pid[8] = "00";
    putsUart0("\nPendsv in process ");
    putsUart0(pid);
    putsUart0("\n"); 
    // TO DO: Check for MPU DERR or IERR bits
    while(1){}
}
