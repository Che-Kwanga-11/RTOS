// Shell and String functions
// Che Kwanga

//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

//-----------------------------------------------------------------------------
// Device includes, defines, and assembler directives
//-----------------------------------------------------------------------------
#include "math.h"
#include "shell.h"
#include <stdint.h>
#include "tm4c123gh6pm.h"

// REQUIRED: Add header files here for your strings functions, ...

//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------

// REQUIRED: add processing for the shell commands through the UART here

void hex2Str(char* hexString, uint32_t hex)
{
	uint32_t u = 0, y = 0, a = 0;
	for (u = 8; u > 0; u--)
	{
		y = pow(16, (u - 1));
		a = (hex / y) % 16;
		if (a < 10)
		{
			hexString[u-1] = a + 48;
		}
		else
		{
			hexString[u-1] = a + 55;
		}		
	}
}

void shell(void)
{
}

void strCopy(char *copy, char *source)
{

    while(*source)
    {
        *copy = *source;
        copy++;
        source++;
    }

    *copy = '\0';

}
