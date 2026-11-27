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
static ctx_error_t access_array_list_members_function(Sce_Const_Member_Access ** new_cst_list_,Sce_Const_Member_Access * cst_list_, Sce_Virtual_Register * svrs, uint32_t status){
	Sce_List_Array * la_ = (Sce_List_Array*)cst_list_->value_;
    if(status == BUILT_IN_MEMBERS_SETTER_STATUS){
        if(!svrs){
            return BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
        }
		la_->mem_[cst_list_->i_] = *svrs;
    }
    else if(status == BUILT_IN_MEMBERS_GETTER_STATUS){
		*svrs = la_->mem_[cst_list_->i_];
    }
    else return BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
	sce_speed_free(cst_list_);
    return BUILT_IN_MEMBERS_PROCCESS_STATUS;
}

void sce_access_array(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) ;
void sce_array_size(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst);

void sce_built_in_prefix(sum)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(size)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(append)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(remove)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);

static Sce_Built_In_Label array_class_built_in_address[] = {
	{.label_address = sce_size, .label_name = "size"},
	{.label_address = sce_sum, .label_name = "sum"},
	{.label_address = sce_append, .label_name = "append"},
	{.label_address = sce_remove, .label_name = "remove"},
	
};

static Sce_Built_In_Label_Table array_class_built_in_table = {
	.label_ = array_class_built_in_address,
	.size_ = sizeof(array_class_built_in_address) / sizeof(Sce_Built_In_Label)
};

#endif 
