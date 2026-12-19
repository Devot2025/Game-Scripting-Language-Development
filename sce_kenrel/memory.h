#ifndef MEMORY_H_
#define MEMORY_H_
#include "stddef.h"
#include "c_header_helper.hint"
_EXTERN_C_BEGIN_

typedef char cblock_t;
typedef unsigned char tblock_t;
/*memory.asm*/
extern void * memsetc(void * bf___ , size_t sz___);
extern void * memsetv(void * bf___ , size_t sz___);
extern void * memsetca(void * bf___ , size_t sz___);
/**
 * memswap
 * struct Test{
 * };
 * Test t;
 * Test u;
 * Test r;
 * r = t;
 * t = u;
 * u = r;
*/

extern int memswap(void * bf1___ , void * bf2___, size_t sz___);

/*SLOW*/
extern void* memcpya(void * dbf___ , void * sbf___, size_t sz___);

#define type_n_memsetc(b___, n___, ty___) memsetc(b___, sizeof(ty___) * n___)
#define type_memsetc(b___, ty___) memsetc(b___, sizeof(ty___))

_EXTERN_C_END_
#endif// MEMORY_H_
