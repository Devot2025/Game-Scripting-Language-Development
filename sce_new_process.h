#ifndef SCE_NEW_PROCESS_H_
#define SCE_NEW_PROCESS_H_
#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN_CROSS_COMPILER
#include <Windows.h>
#else
#include <windows.h>
#endif

typedef PROCESS_INFORMATION sce_os_process_t;
typedef STARTUPINFOA sce_os_status_t;
typedef struct Sce_OS_Proccess{
    sce_os_process_t os_prs_;
    sce_os_status_t os_sts_;
}Sce_OS_Process;

#define os_create_process() Sce_OS_Proccess{0};    
#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) ||  defined(__FreeBSD__)
#include <unistd.h>
#include <sys/wait.h>
typedef pid_t Sce_OS_Proccess;

#define os_new_create_process() fork()
#define os_process_bind(bind___, argv___) execv(bind___, argv___)
static Sce_OS_Proccess os_create_process(const char * handle_, char * const * argv_){
    Sce_OS_Proccess pid_ = os_new_create_process();
    
}
#else
#error "Unsupported operating system"
#endif
#include "sce_run_vm_helper.h"
static void sce_os_create_process(){
    Sce_OS_Proccess os_prs_ = os_new_create_process();
    
}
#endif
