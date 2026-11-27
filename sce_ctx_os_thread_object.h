#ifndef SCE_CTX_OS_THREAD_OBJECT_H_
#define SCE_CTX_OS_THREAD_OBJECT_H_
#include "sce_os_thread.h"
#include "stdatomic.h"

#ifndef SCE_OS_THREAD_THREAD_MAX
#define SCE_OS_THREAD_THREAD_MAX 5
#endif

typedef struct Sce_VM_Context_Thread{
	struct Sce_VM_OS_Thread *os_thread_;
    sce_thread_lock_t lock_;
    sce_thread_lock_t gc_lock_;
    atomic_bool gc_res_;
    sce_thread_cond_t cond_;
    size_t wait_count;
    size_t thread_count;
    sce_thread_lock_t lock_fld_;
}Sce_VM_Context_Thread;

#endif //SCE_CTX_OS_THREAD_OBJECT_H_