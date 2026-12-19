#ifndef EXT_ALLOC_DEF_H_
#define EXT_ALLOC_DEF_H_
#include <stddef.h>

#ifndef BASIC_BACK_OS_DL_HINT_
#define BASIC_BACK_OS_DL_HINT_
#if defined(_WIN32) || defined(_WIN64)
#define bb_dl_import __declspec(dllimport)
#define bb_dl_export __declspec(dllexport)
#ifndef BASIC_C_SL_EXPORT
#if BASIC_C_DL_EXPORT
#define bb_dl_strap bb_dl_export
#else
#define bb_dl_strap bb_dl_import
#endif
#else
#define bb_dl_strap
#endif
#else
#define bb_dl_strap

#endif
#endif

bb_dl_strap void * bbmalloc__(size_t s_);
bb_dl_strap void * bbcalloc__(size_t n, size_t s_);
bb_dl_strap void * bbrealloc__(void * b_, size_t s_);
bb_dl_strap void bbfree__(void* b_);
#endif //EXT_ALLOC_DEF_H_