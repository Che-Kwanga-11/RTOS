// RTOS assembly functions
// Che Kwanga

//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

#ifndef ASM_H_
#define ASM_H_

#include <stdint.h>
#include <stdbool.h>
//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------

extern uint32_t __getASP();
extern uint32_t __getControl();
extern uint32_t __getLR();
extern uint32_t __getMSP();
extern uint32_t __getPC();
extern uint32_t __getPSP();
extern uint32_t __getR0();
extern uint32_t __getR1();
extern uint32_t __getR2();
extern uint32_t __getR3();
extern uint32_t __getR12();
extern uint8_t  __getSVC();
extern void     __DSB();
extern void     __ISB();
extern void     __popR4_R11();
extern void     __pushR4_R11();
extern void     __setControl(uint8_t input);
extern void     __setPSP(uint32_t* sp);
extern void     __setStackPointer(void* sp);
extern void     __setUnrunContext(uint32_t pid);
extern void     __svc01();
extern void     __svc02();
extern void     __svc03();
extern void     __svc04();
extern void     __svc05();
extern void     __svc06();
extern void     __waitMicrosecond(uint32_t us);

#endif
