#ifndef SCE_OS_THREAD_H_
#define SCE_OS_THREAD_H_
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

#define sce_thread_lock_global_define { .once_ = INIT_ONCE_STATIC_INIT }
#define sce_thread_lock_initalized(lock___) InitializeCriticalSection(&lock___.lock_)
#define sce_thread_lock_once_initalized(lock___, func_) InitOnceExecuteOnce(&lock___.once_, func_,NULL, NULL)
#define sce_thread_lock_dynamic_initalized(lock___) InitializeCriticalSection(&(lock___).lock_);
#define sce_define_thread_once_func(name___, lock___)\
static BOOL CALLBACK name___(PINIT_ONCE once_, PVOID param_, PVOID *context_){\
    (void)once_;\
    (void)param_;\
    (void)context_;\
    sce_thread_lock_initalized(lock___);\
    return TRUE;\
}

#define sce_thread_lock_delete(lock___) DeleteCriticalSection(&lock___.lock_)
#define sce_thread_idle_lock(lock___) EnterCriticalSection(&lock___.lock_)
#define sce_thread_idle_unlock(lock___) LeaveCriticalSection(&lock___.lock_)
#define sce_thread_create(th___, func___, arg___) (th___ = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)func___, arg___, 0, NULL))
typedef CRITICAL_SECTION sce_os_thread_lock_t;
typedef CONDITION_VARIABLE sce_thread_cond_t;
typedef INIT_ONCE lock_once_t_;
typedef struct sce_thread_lock_t{
    sce_os_thread_lock_t lock_;
    lock_once_t_ once_;
}sce_thread_lock_t;
typedef HANDLE sce_os_thread_t;
typedef LPDWORD thread_ret_t;

#define sce_thread_join(th___, arg___) ((void)WaitForSingleObject(th___, INFINITE), GetExitCodeThread(th___, arg___))
#define sce_thread_wait(lock___, cond___) SleepConditionVariableCS(&cond___, &(lock___).lock_, INFINITE)
#define sce_cond_broadcast(cond___) WakeAllConditionVariable(&cond___)
#define sce_thread_cond_initalized(cond___) InitializeConditionVariable(&cond___);
#define sce_thread_cond_dynamic_initalized(cond___) InitializeConditionVariable(&cond___);

#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) ||  defined(__FreeBSD__)
#include "pthread.h"
typedef pthread_mutex_t sce_thread_lock_t;
typedef pthread_t sce_os_thread_t;
typedef pthread_cond_t sce_thread_cond_t;
typedef void * thread_ret_t;
#define sce_thread_lock_global_define PTHREAD_MUTEX_INITIALIZER
#define sce_thread_lock_initalized(lock___) lock___ = (sce_thread_lock_t){PTHREAD_MUTEX_INITIALIZER}
#define sce_thread_lock_dynamic_initalized(lock___) pthread_mutex_init(&(lock___), NULL);
#define sce_thread_cond_initalized(lock___) lock___ = PTHREAD_COND_INITIALIZER
#define sce_thread_cond_dynamic_initalized(cond___) pthread_cond_init(&(cond___), NULL);
#define sce_thread_lock_once_initalized(lock___, func___)((void)0)
#define sce_thread_lock_delete(lock___)  pthread_mutex_destroy(&(lock___))
#define sce_thread_cond_delete(cond___)  pthread_cond_destroy(&(cond___))
#define sce_define_thread_once_func(name_, lock___)
#define sce_thread_idle_lock(lock___) pthread_mutex_lock(&lock___)
#define sce_thread_idle_unlock(lock___) pthread_mutex_unlock(&lock___)
#define sce_thread_create(th___, func___, arg___) pthread_create(&th___, NULL, func___, arg___) != 0
#define sce_thread_join(th___, arg___) pthread_join(th___, &arg___);
#define sce_thread_wait(th___, cond___) pthread_cond_wait(&cond___, &th___)
#define sce_cond_broadcast(cond___) pthread_cond_broadcast(&cond___)
#else
#error "Unsupported operating system"
#endif
#endif
