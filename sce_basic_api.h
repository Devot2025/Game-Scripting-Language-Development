#ifndef SCE_BASIC_API_H_
#define SCE_BASIC_API_H_

#include "transfer_test_functions.h"
#include <assert.h>
#define sce_si_strap static inline

#define SCE_COMPILER_POINTER_SIZE UINTPTR_MAX
#define SCE_X86_VIRTUAL_ENV_ UINT32_MAX
#define SCE_X64_VIRTUAL_ENV_ UINT64_MAX

#if SCE_COMPILER_POINTER_SIZE == SCE_X64_VIRTUAL_ENV_
#define SCE_SUPPORT_SIZE 127
#elif SCE_COMPILER_POINTER_SIZE == SCE_X86_VIRTUAL_ENV_
#define SCE_SUPPORT_SIZE 63
#endif

#endif 