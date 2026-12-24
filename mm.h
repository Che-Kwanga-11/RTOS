// Memory manager functions
// J Losh

//-----------------------------------------------------------------------------
// Hardware Target
//-----------------------------------------------------------------------------

// Target uC:       TM4C123GH6PM
// System Clock:    40 MHz

#ifndef MM_H_
#define MM_H_

//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------
extern uint64_t buildSrdBitMask(void);
extern uint64_t createNoSramAccessMask(void);
extern void allowFlashAccess(void);
extern void applySramAccessMask(uint64_t srdBitMask);
extern void freeHeap(void *address_from_malloc);
extern void initMemoryManager(void);
extern void initMpu(void);
extern void setSramAccessWindow(uint32_t* baseAdd, uint32_t size_in_bytes);
extern void setupSramAccess(void);
extern void * mallocHeap(uint32_t size_in_bytes);

#endif
