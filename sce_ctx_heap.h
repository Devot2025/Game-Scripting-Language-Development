#ifndef SCE_CTX_HEAP_H_
#define SCE_CTX_HEAP_H_
#include "sce_stack_object.h"
#include "sce_run_vm_helper.h"
#include "sce_system_file.h"
#include "sce_function_value.h"
#include "sce_bytes.h"
#include "sce_vector.h"
void delete_sce_run_heap(Sce_Context_Heap* mem);
void delete_sce_run_label_heap_table(Sce_Label_Context_Heap_Table* mem); // -> DESTROY.C
bool delete_sce_object_memory(Sce_Label_Context_Heap_Table * memory_, Sce_Context_Heap_Table ** next_);
Sce_Context_Heap_Table * new_sce_context_heap_table(Sce_Context_Heap_Table * heap_table, size_t size_);
bool set_new_heap_memory_table(Sce_Label_Context_Heap_Table ** now_, size_t *size_, void * memory_, Sce_Run_Value_Type type_);
ctx_error_t new_sce_string_heap(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, U8_String_Buffers * u8_str_);

#endif
