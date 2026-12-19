#ifndef SC_OS_PROCESS_H_
#define SC_OS_PROCESS_H_
#if defined(WIN64_) || defined(WIN32_)
#ifndef WIN_CROSS_COMPILER
#ifndef WIN_CROSS_COMPILER
#include <Windows.h>
#else
#include <windows.h>
#endif
#else
#include <windows.h>
#endif
#define os_memory_alloc_process()
#endif
#endif