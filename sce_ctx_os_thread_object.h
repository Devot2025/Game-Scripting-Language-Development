#ifndef SCE_CTX_OS_THREAD_OBJECT_H_
#define SCE_CTX_OS_THREAD_OBJECT_H_
#include "sce_os_thread.h"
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

#ifndef SCE_OS_THREAD_THREAD_MAX
#define SCE_OS_THREAD_THREAD_MAX 5
#endif










#endif //SCE_CTX_OS_THREAD_OBJECT_H_