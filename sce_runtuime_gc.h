#ifndef SCE_RUNTIME_GC_H_
#define SCE_RUNTIME_GC_H_

#include "sce_ctx_heap.h"
#include "sce_system_file.h"
#include "sce_array_list.h"
#include "sce_stack_alloc.h"

sce_si_strap void delete_sce_run_virtual_memory(Sce_Virtual_Memory* mem) { s_free(mem);}
void is_object_memory(Sce_Virtual_Memory * v_memory);
void check_face_member_object_memory(Sce_Run_Value_Type type_, void * memory_);
bool delete_sce_object_memory(Sce_Label_Context_Heap_Table * memory_, Sce_Context_Heap_Table ** next_);
void delete_sce_context_heap_memory(Sce_Run_VM_Context* vm_context);
void delete_approximate_sce_context_heap_memory(Sce_Run_VM_Context* vm_context);
void check_memory_face_member_object_memory(Sce_Virtual_Memory * v_memory);
void delete_sce_context_heap_memory_basic(Sce_Context_Heap_Table * heap_, Sce_Context_Heap_Table ** next_);


#endif 