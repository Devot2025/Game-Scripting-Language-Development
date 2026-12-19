#ifndef SCE_OS_ALLOC_H_
#define SCE_OS_ALLOC_H_
#define sce_start_address NULL
//#include <sce_run_vm.h>
#include "limits.h"
#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN_CROSS_COMPILER
    #include <Windows.h>
#else


#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#else
#if _WIN32_WINNT < 0x600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#endif

#ifndef WINVER
#define WINVER 0x0600
#if WINVER < 0x600
#undef WINVER
#define WINVER 0x0600
#endif
#endif
    #include <windows.h>
#endif

#define sce_alloc_type MEM_RESERVE | MEM_COMMIT
#define sce_os_alloc(size__) VirtualAlloc(sce_start_address, size__, sce_alloc_type, PAGE_READWRITE)
#define sce_os_free(block__, size__) VirtualFree(block__, 0, MEM_RELEASE)
#define is_os_alloc_memory_valid(ptr__) ((ptr__) == NULL)
#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) ||  defined(__FreeBSD__)
#include <sys/mman.h>
#define sce_alloc_type MAP_PRIVATE | MAP_ANONYMOUS
#define sce_os_alloc(size__) mmap(sce_start_address, size__, PROT_READ | PROT_WRITE, sce_alloc_type, -1, 0)
#define sce_os_free(block__, size__) munmap(block__, size__)

#define is_os_alloc_memory_valid(ptr__) ptr__ == MAP_FAILED
#else
#error "Unsupported operating system"
#define sce_os_alloc(size__) 
#define sce_os_free(block__, size__)
#endif
#if CHAR_BIT != 8
#warning "This allocator requires 8-bit bytes (CHAR_BIT == 8)."
#endif

#endif //SCE_OS_ALLOC_H_
