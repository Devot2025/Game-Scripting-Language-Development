#ifndef SCE_OS_NAME_H_
#define SCE_OS_NAME_H_
#if defined(_WIN64) 
static const char  sce_compiler_os_strings[] = "WIN64";
#elif defined(_WIN32)
static const char sce_compiler_os_strings[] = "WIN32";
#elif defined(__linux__)
static const char sce_compiler_os_strings[] = "LINUX";
#elif defined(__APPLE__)
static const char sce_compiler_os_strings[] = "APPLE";
#elif  defined(__FreeBSD__)
static const char sce_compiler_os_strings[] = "FREEBSD";
#elif defined(__unix__)
static const char sce_compiler_os_strings[] = "UNIX";
#else
static const char sce_compiler_os_strings[] = "UNKOWN";
#endif
#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN_CROSS_COMPILER
#ifndef WIN_CROSS_COMPILER
#include <Windows.h>
#else
#include <windows.h>
#endif
#else
#include <windows.h>
#endif
#include <winternl.h>

typedef struct os_name_t{
    const char * str;
}os_name_t;
static int setting_windows_os_name(void){
    RTL_OSVERSIONINFOW info = {0};
    info.dwOSVersionInfoSize = sizeof(info);

    //if (RtlGetVersion(&info) == 0) {
       // t->str = "Windows";
        //return 1;
    //}
    return 0;
}

#define get_sce_ctx_os_name_inf(os___) setting_windows_os_name() == 1
#define access_sce_os_ctx_os_name(os___) (os___).str
#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) ||  defined(__FreeBSD__)
#include "sys/utsname.h"
typedef struct utsname os_name_t;
#define get_sce_ctx_os_name_inf(os___) uname(&os___) == 0
#define access_sce_os_ctx_os_name(os___) (os___).sysname 
#else
#error "Unsupported operating system"
#endif

typedef struct Sce_OS_Name{
    const char * os_str;
    const char * ctx_os_kernel_str;
    const char * ctx_os_str;
}Sce_OS_Name;

static Sce_OS_Name get_sce_os_string_name(void){
    os_name_t get_os_ = {0};
    if(get_sce_ctx_os_name_inf(get_os_)){
        Sce_OS_Name res_ = {0};
        res_.ctx_os_kernel_str = access_sce_os_ctx_os_name(get_os_);
        res_.os_str = sce_compiler_os_strings;
        return res_;
    }
    return (Sce_OS_Name){0};
}

#endif