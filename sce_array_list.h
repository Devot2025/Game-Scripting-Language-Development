#ifndef SCE_ARRAY_LIST_H_
#define SCE_ARRAY_LIST_H_
#include "sce_ctx_heap.h"
#include "sce_run_vm.h"
#include "sce_built_in_functions.h"
#include "sce_speed_alloc.h"
#define check_range_idx(array_, idx__) (array_).size_ > idx__
#define access_list_array_memory(array_, idx__) (array_).mem_[idx__]
typedef struct Sce_List_Array {
	Sce_Virtual_Memory* mem_;
	uint32_t size_;
	Sce_Object_Status obj_status;
}Sce_List_Array;
sce_si_strap void delete_sce_run_array(Sce_List_Array* value) {
	s_free(value->mem_);
}
sce_dl_strap bool sce_access_array_basic(Sce_Virtual_Register * svrr, Sce_Virtual_Register * svr1, Sce_Virtual_Register * svr2) ;
sce_dl_strap void sce_access_array(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) ;
sce_dl_strap void sce_array_size(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst);

void sce_built_in_prefix(sum)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_);
void sce_built_in_prefix(size)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_);
void sce_built_in_prefix(append)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_);
void sce_built_in_prefix(remove)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_);

sce_dl_strap extern Sce_Built_In_Label array_class_built_in_address[];
sce_dl_strap extern Sce_Built_In_Label_Table array_class_built_in_table;

#endif 
