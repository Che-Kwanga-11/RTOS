// Memory manager functions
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
#include "tm4c123gh6pm.h"
#include "mm.h"
#include "math.h"
#include "asm.h"

// Constants
#define ACCESS_NONE (0x0<<24)                // No Access, Privileged or unprivileged
#define ACCESS_PRW (0x1<<24)                 // Privileged read and write only
#define ACCESS_PRW_UR (0x2<<24)              // Privileged read and write, Unprivileged read only
#define ACCESS_PRW_URW (0x3<<24)             // Privileged read and write, Unprivileged read and write
#define ACCESS_RESERVED (0x4<<24)            // Unpredictable behaviour
#define ACCESS_PR (0x5<<24)                  // Privileged read only
#define ACCESS_PR_UR (0x6<<24)               // Privileged read, Unprivileged read or 0x7
#define BLOCK_SIZE_BYTES 512
#define BLOCK_SIZE_HEX 0x200
#define FLASH_BASE_ADDRESS 0x00000000
#define FOUR_K_HEX 0x1000
#define EIGHT_K_HEX 0x2000
#define HEAP_START_512 0x20001000
#define HEAP_END_512 0x20002000
#define HEAP_START_1024 0x20002000
#define HEAP_END_1024 0x20006000
#define MPU_4K_HEX  (0x11<<1)
#define MPU_8K_HEX  (0x12<<1)
#define MPU_16K_HEX (0x13<<1)
#define MPU_32K_HEX (0x14<<1)
#define MPU_ONE_MB_HEX (19<1)
#define MPU_TWO_FIVE_SIX_KB_HEX (0x17<<1)
#define NULL 0
#define PERIPHERAL_BASE_ADDRESS 0x40000000
#define SRAM_BASE_ADDRESS 0x20000000

//*****************************************************************************
// Structures and Global
//*****************************************************************************
//USER_DATA data;

struct heap_block {
  uint8_t size;
  uint8_t pid;
  struct heap_block *next;
};
#define META_SIZE sizeof(struct heap_block)

struct heap_block *first_block_512 = NULL;
struct heap_block *last_block_512 = NULL;
struct heap_block *first_block_1024 = NULL;
struct heap_block *last_block_1024 = NULL;
// Bits 0-7 MSP Stack,  8-23 Task512,  24-55 Task1024, 56-63 PSP Stack 
uint64_t freeMask   = 0x00FFFFFFFFFFFF00ULL;
uint16_t srdBitMask_512 = 0xFFFF;  // only monitor the 512 region
uint16_t srdBitMask_1024 = 0xFFFF; // only monitor the 512 region
//-----------------------------------------------------------------------------
// Subroutines
//-----------------------------------------------------------------------------
void* mallocHeap512(uint32_t size_in_bytes){
    uint8_t blocksNeeded  = size_in_bytes/BLOCK_SIZE_BYTES;
    uint8_t checkStart    = 8;
    uint8_t checkEnd      = 24;
    uint8_t blockPosition = checkStart;
    uint64_t regionCheck  = 0x0;

    uint8_t tempBlockVal = blocksNeeded;
    if(tempBlockVal > 0){
        uint8_t i = 0;
        while(tempBlockVal > 0){
            regionCheck |= regionCheck | (1<<i);
            tempBlockVal--;
            i++;
        }
    }else{
        return NULL;
    }

    uint64_t region = 0x0ULL;
    for( ;blockPosition < checkEnd; blockPosition++){
        region = regionCheck << blockPosition;
        if(region == (freeMask & region)){
            freeMask = freeMask & ~(region);
            if(first_block_512 == NULL){
                first_block_512 = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                first_block_512->size = blocksNeeded;
                first_block_512->next = NULL;
                first_block_512->pid  = 0;
                last_block_512  = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                last_block_512->size = blocksNeeded;
                last_block_512->next = NULL;
                last_block_512->pid  = 0;
            }else{
                last_block_512->next = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                last_block_512 = last_block_512->next;
                last_block_512->next = NULL;
                last_block_512->size = blocksNeeded;
                last_block_512->pid  = 0;
            }
            srdBitMask_512 &= ((freeMask & 0xFFFF00)>>8); 
            return (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition) + META_SIZE);
        }
        blockPosition++;
    }

    return NULL;
}

void *mallocHeap(uint32_t size_in_bytes){
    uint8_t blocksNeeded_512  = size_in_bytes/BLOCK_SIZE_BYTES;

    if(blocksNeeded_512 == 1){
        if(mallocHeap512(512) != NULL){
            return mallocHeap512(1);
        }else{
            return NULL;
        }
    }

    uint8_t blocksNeeded  = size_in_bytes/BLOCK_SIZE_BYTES;
    uint8_t checkStart    = 24;
    uint8_t checkEnd      = 56;
    uint8_t blockPosition = checkStart;
    uint64_t regionCheck  = 0x0;

    uint8_t tempBlockVal = blocksNeeded;
    if(tempBlockVal > 0){
        uint8_t i = 0;
        while(tempBlockVal > 0){
            regionCheck |= regionCheck | (1<<i);
            tempBlockVal--;
            i++;
        }
    }else{
        return NULL;
    }

    uint64_t region = 0x0ULL;
    for( ;blockPosition < checkEnd; blockPosition++){
        region = regionCheck << blockPosition;
        if(region == (freeMask & region)){
            freeMask = freeMask & ~(region);
            if(first_block_1024 == NULL){
                first_block_1024 = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                first_block_1024->size = blocksNeeded;
                first_block_1024->next = NULL;
                first_block_1024->pid  = 0;
                last_block_1024  = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                last_block_1024->size = blocksNeeded;
                last_block_1024->next = NULL;
                last_block_1024->pid  = 0;
            }else{
                last_block_1024->next = (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition));
                last_block_1024 = last_block_1024->next;
                last_block_1024->next = NULL;
                last_block_1024->size = blocksNeeded;
                last_block_1024->pid  = 0;
            }

            uint16_t mask1024 = 0x0000;
            blockPosition = checkStart;
            uint8_t i = 0;
            for(i = 0; i < 16; i++){
                if(0x3 == ((~freeMask & (0x3<<blockPosition))>>blockPosition)){
                    mask1024 |= 1<<i;
                }
                blockPosition = blockPosition + 2;
            }

            srdBitMask_1024 = ~mask1024;
            return (void*) (SRAM_BASE_ADDRESS + (BLOCK_SIZE_HEX * blockPosition) + META_SIZE);
        }
        blockPosition++;
    }

    return NULL;
}

void freeHeap(void *address_from_malloc){
    // Return if NULL
    if(!address_from_malloc){
        return;
    }

    uint32_t actualAddress = *((uint32_t*)address_from_malloc) - META_SIZE;
    address_from_malloc = (void*) (actualAddress);
    struct heap_block *block = NULL;

    if(actualAddress <= 0x20002000){
        block = first_block_512;
    }else{
        block = first_block_1024;
    }

    uint8_t  blockSize = block->size;
    while(block != NULL){
        if(block == address_from_malloc){

            uint32_t blockAddress = *((uint32_t*)block);
            uint64_t region = 0x0;
            
            uint8_t bitsToShift = (blockAddress-SRAM_BASE_ADDRESS)/BLOCK_SIZE_HEX;

            uint8_t i = 0;
            while(blockSize>0){
                region |= region | (1<<i);
                blockSize--;
                i++;
            }

            freeMask |= region<<bitsToShift;
            // update srdBitMask_512
            srdBitMask_512 &= ((freeMask & 0xFFFF00)>>8);

            // update srdBitMask_1024
            uint16_t mask1024 = 0x0000;
            uint8_t blockPosition = 24;
            uint8_t j = 0;
            for(j = 0; j < 16; j++){
                if(0x3 == ((~freeMask & (0x3<<blockPosition))>>blockPosition)){
                    mask1024 |= 1<<j;
                }
                blockPosition = blockPosition + 2;
            }
            srdBitMask_1024 = ~mask1024;

            block = NULL;
        }else{
            block = block->next;
        }
    }
    return;
}

uint64_t createNoSramAccessMask(void){
    uint64_t srdAccessMask = 0x0;
    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0;

    // Region 6 - 4K - PSP stack
    NVIC_MPU_NUMBER_R |= 0x00000006;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    // Region 5 - 8K
    srdAccessMask |= (srdAccessMask<<8);
    NVIC_MPU_NUMBER_R |= 0x00000005;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    // Region 4 - 8K
    srdAccessMask |= (srdAccessMask<<8);
    NVIC_MPU_NUMBER_R |= 0x00000004;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    // Region 3 - 4K
    srdAccessMask |= (srdAccessMask<<8);
    NVIC_MPU_NUMBER_R |= 0x00000003;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    // Region 2 - 4K
    srdAccessMask |= (srdAccessMask<<8);
    NVIC_MPU_NUMBER_R |= 0x00000002;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    // Region 1 - 4K - MSP stack
    srdAccessMask |= (srdAccessMask<<8);
    NVIC_MPU_NUMBER_R |= 0x00000001;
    srdAccessMask |= (uint64_t) (NVIC_MPU_ATTR_R & NVIC_MPU_ATTR_SRD_M) >> 8;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0x5;
    return ~srdAccessMask;
}

void applySramAccessMask(uint64_t srdBitMask){
    uint32_t srdBits = 0;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0;

    // Region 1 - 4K - MSP stack
    NVIC_MPU_NUMBER_R |= 0x00000001;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    // Region 2 - 4K
    NVIC_MPU_NUMBER_R |= 0x00000002;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    // Region 3 - 4K
    NVIC_MPU_NUMBER_R |= 0x00000003;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    // Region 4 - 8K
    NVIC_MPU_NUMBER_R |= 0x00000004;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    // Region 5 - 8K
    NVIC_MPU_NUMBER_R |= 0x00000005;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    // Region 6 - 4K - PSP stack
    NVIC_MPU_NUMBER_R |= 0x00000006;
    srdBits = (uint32_t) (srdBitMask & 0xFF); 
    srdBits = srdBits<<8;
    NVIC_MPU_ATTR_R |= srdBits;
    srdBitMask = srdBitMask>>8;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0x5;
}

void setSramAccessWindow(uint32_t* baseAdd, uint32_t size_in_bytes){
    uint32_t nBytes=0;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0;

    nBytes = log2(size_in_bytes);

    // Region 7 - Flexible Region
    NVIC_MPU_NUMBER_R |= 0x00000007;
    NVIC_MPU_BASE_R |= *baseAdd;
    NVIC_MPU_ATTR_R |=  NVIC_MPU_ATTR_SIZE_M & (nBytes << 1) | ACCESS_PRW;
    NVIC_MPU_ATTR_R |=  NVIC_MPU_ATTR_ENABLE;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0x5;
}

void allowFlashAccess(){
    //_delay_cycles(5);
    NVIC_MPU_CTRL_R = 0;
    // Region 0 - Flash
    NVIC_MPU_NUMBER_R |= 0x00000000;
    NVIC_MPU_BASE_R |= FLASH_BASE_ADDRESS;
    NVIC_MPU_ATTR_R |= MPU_16K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_ENABLE ;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0x1;
}

void setupSramAccess(void){
    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0;

    // Region 2 - 4K - MSP stack
    NVIC_MPU_NUMBER_R |= 0x00000001;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS;
    NVIC_MPU_ATTR_R |= MPU_4K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_ENABLE;

    // Region 3 - 4K - 512 task region
    NVIC_MPU_NUMBER_R |= 0x00000002;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS + FOUR_K_HEX;
    NVIC_MPU_ATTR_R |= MPU_4K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_ENABLE;

    // Region 3 - 4K - 512 task region
    NVIC_MPU_NUMBER_R |= 0x00000003;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS + EIGHT_K_HEX;
    NVIC_MPU_ATTR_R |= MPU_4K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_ENABLE;

    // Region 4 - 8K - 1024 task region
    NVIC_MPU_NUMBER_R |= 0x00000004;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS + EIGHT_K_HEX + FOUR_K_HEX;
    NVIC_MPU_ATTR_R |= MPU_8K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_SRD_M | NVIC_MPU_ATTR_ENABLE;

    // Region 5 - 8K - 1024 task region
    NVIC_MPU_NUMBER_R |= 0x00000005;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS + 2*EIGHT_K_HEX + FOUR_K_HEX;
    NVIC_MPU_ATTR_R |= MPU_8K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PRW_URW | NVIC_MPU_ATTR_SRD_M | NVIC_MPU_ATTR_ENABLE;

    // Region 6 - 4K - PSP stack
    NVIC_MPU_NUMBER_R |= 0x00000006;
    NVIC_MPU_BASE_R |= SRAM_BASE_ADDRESS + 3*EIGHT_K_HEX + FOUR_K_HEX;
    NVIC_MPU_ATTR_R |= MPU_4K_HEX | NVIC_MPU_ATTR_XN | ACCESS_PR_UR | NVIC_MPU_ATTR_SRD_M | NVIC_MPU_ATTR_ENABLE;

    // TO DO: Fix SRD problem. 
    // Swap 4K and 8K, so you get 4K, 4K, 4K, 4K, 8K, 8K and you only need one subregion for the PSP(1024) at the end

    NVIC_SYS_HND_CTRL_R |= NVIC_SYS_HND_CTRL_MEM;

    _delay_cycles(5);
    NVIC_MPU_CTRL_R = 0x5;  
}

uint64_t buildSrdBitMask(){
    uint64_t srdBitMask = 0ULL; 
    srdBitMask |= (0xFFULL<<40); // PSP region
    srdBitMask |= (srdBitMask_1024 << 24); // 1024 region
    srdBitMask |= (srdBitMask_512 << 8); //512 region
    srdBitMask |= (0xFF<<0); // MSP

    return (uint64_t)srdBitMask;
}

// REQUIRED: add code to initialize the memory manager
void initMemoryManager(void)
{

}

// REQUIRED: add your custom MPU functions here (eg to return the srd bits)

// REQUIRED: initialize MPU here
void initMpu(void)
{
    // REQUIRED: call your MPU functions here
}

