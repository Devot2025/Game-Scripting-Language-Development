#include "sce_os_thread.h"
#include "sce_thread.h"
#ifdef _MSC_VER
#ifdef SCE_COMPILER_ATOMIC
#include <stdatomic.h>
typedef atomic_bool sce_atomic_bool;
#define sce_atomic_init(p, v) atomic_init((p), (v))
#define sce_atomic_load(p) atomic_load((p))
#define sce_atomic_store(p, v) atomic_store((p), (v))
#else
typedef volatile LONG sce_atomic_bool;
#define sce_atomic_init(p, v) \
        (*(p) = ((v) ? 1 : 0))

#define sce_atomic_load(p) \
        (InterlockedCompareExchange((p), 0, 0) != 0)

#define sce_atomic_store(p, v) \
        InterlockedExchange((p), (v) ? 1 : 0)
#endif
#else
#include <stdatomic.h>
typedef atomic_bool sce_atomic_bool;
#define sce_atomic_init(p, v) atomic_init((p), (v))
#define sce_atomic_load(p) atomic_load((p))
#define sce_atomic_store(p, v) atomic_store((p), (v))
#endif

typedef struct Sce_VM_Context_Thread{
    Sce_Thread_Lists th_;
    sce_thread_lock_t lock_;
    sce_thread_lock_t gc_lock_;
    sce_atomic_bool gc_res_;
    sce_thread_cond_t cond_;
    size_t wait_count;
    size_t thread_count;
    sce_thread_lock_t lock_fld_;
}Sce_VM_Context_Thread;
