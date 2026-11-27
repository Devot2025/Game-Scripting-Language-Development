#ifndef SCE_SYSTEM_PROCESS_H_
#define SCE_SYSTEM_PROCESS_H_
#include <stdio.h>
static char * sce_command_options[]={
    "",
};
#if defined(_WIN32) || defined(_WIN64)
#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) ||  defined(__FreeBSD__)
static char* convert_to_os_command[] = {
    "", ""
};
#else
#error "Unsupported operating system"
#endif

#endif