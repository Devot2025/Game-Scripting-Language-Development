#ifndef SCE_SPEED_ALLOC_H_
#define SCE_SPEED_ALLOC_H_
#include "c_header_helper.hint"
#include "sce_os_dl.hint"
#include "stddef.h"
#define SCE_SPEED_ALLOC_LEAK 0
#define SCE_SPEED_ALLOC_NO_LEAK 1
#ifndef SCE_BLOCK_USE_MAP_SIZE
#define SCE_BLOCK_USE_MAP_SIZE 20
#endif
#define SCE_ALLOCATION_VERSION 1
_EXTERN_C_BEGIN_
sce_dl_strap void * sce_speed_alloc(size_t type_);
sce_dl_strap void * sce_speed_align_alloc(size_t type_, size_t align_);
sce_dl_strap int sce_speed_free(void * block_);
#define sce_speed_type_alloc(type__) (type__ *)sce_speed_alloc(sizeof(type__))
#define sce_speed_type_free(block__) sce_speed_free(block__)
int sce_speed_alloc_leak();
_EXTERN_C_END_
#endif
