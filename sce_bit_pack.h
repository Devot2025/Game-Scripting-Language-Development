#ifndef SCE_BIT_PACK_H_
#define SCE_BIT_PACK_H_
#include <stdio.h>
#include "sce_run.h"
typedef struct Sce_Bit_Pack{
    uint8_t* bit_pack;
    Sce_Virtual_Memory* mem;
    size_t cap;
    size_t size;
}Sce_Bit_Pack;
#define INITALIZED_BIT_PACK_SIZE 10
static void initalized_sce_bit_pack(Sce_Bit_Pack * bp, size_t size){
    bp->size = size;
    if(size < INITALIZED_BIT_PACK_SIZE) size = INITALIZED_BIT_PACK_SIZE;
    bp->cap = size;
    bp->bit_pack = smart_malloc(uint8_t, 1);
    if(bp->bit_pack) return;
    bp->mem = smart_malloc(Sce_Virtual_Memory, 1);
}

#endif //SCE_BIT_PACK_H_