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
#if defined(__clang__)

#define sce_env_attribute__(s___) __attribute__((s___))
#define sce_no_used_attribute sce_env_attribute__(unused)
#elif defined(__GNUC__)
#define sce_env_attribute__(s___) __attribute__((s___))
#define sce_no_used_attribute sce_env_attribute__(unused)
#else
#define sce_env_attribute__(s___)
#define sce_no_used_attribute
#endif


#define cast_cstr_to_sce_str(cstr___) ((uint8_t * )cstr___)
#define cast_to_sce_str_prefix (uint8_t * )
typedef uint32_t sc_size_t;

#endif 