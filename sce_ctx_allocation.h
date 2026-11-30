#ifndef SCE_CTX_ALLOCATION_H_
#define SCE_CTX_ALLOCATION_H_
#include "sce_run_vm_helper.h"
static Sce_VM_Object_Table * alloc_sce_vm_object_symbol(uint8_t* name_, Sce_VM_Object_Table* obj_table, Sce_Virtual_Memory *virtual_mem) {
	Sce_VM_Object_Table* new_ = smart_malloc(Sce_VM_Object_Table, 1);
	if (!new_) return obj_table;
	
	new_->obj_name_ = name_;
	new_->svm = *virtual_mem;
	
	
	new_->next_ = NULL;
	new_->next_ = obj_table;
	return new_;
}

static void alloc_sce_vm_object_symbol_local(Sce_VM_Label_Table_Context * sce_context, Sce_Binary_Machine_Instructions* sce_inst, Sce_Virtual_Memory* virtual_mem) {
	//sce_context->obj_table_ = alloc_sce_vm_object_symbol(sce_inst->scope2, sce_context->obj_table_, virtual_mem);
}

static void alloc_sce_vm_object_ctx_symbol(Sce_VM_Symbol_Table * sce_st, Sce_Binary_Machine_Instructions* sce_inst, Sce_Virtual_Memory* virtual_mem) {
	sce_st->obj_table_ = alloc_sce_vm_object_symbol(sce_inst->scope2, sce_st->obj_table_, virtual_mem);
}
static void ralloc_sce_vm_context_local(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	/**
	 * FUNC(1,1,1,1);
	 * 
	*/
	Sce_Virtual_Register* svr =
		get_svr(sce_vm_context, sce_inst->ope1);
		
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope2);
	svr = sce_resolve_register_type(svr1);
}
static void rralloc_sce_vm_context_local(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 = NULL;
	if(!acs_ctx_to_ctx_status(*sce_vm_context).label_context_->next_) {
		svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	}
	else{
		uint32_t stack_cache_ = sce_vm_context->sce_stack_.stack_point_;
		sce_vm_context->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*sce_vm_context).label_context_->next_->stack_point_;
		svr2 = get_svr(sce_vm_context, sce_inst->ope2);
		sce_vm_context->sce_stack_.stack_point_ = stack_cache_;
	}
	svr2 = sce_resolve_register_type(svr2);
	
	*svr1 = *svr2;
}

static void alloc_sce_vm_context_memory(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Memory mem_ = { .sce_run_value.bv_.vvalue = 0, .sce_run_value.value_type = E_Sce_Run_Virtual_Value };
	alloc_sce_vm_object_ctx_symbol(sce_vm_context->now_vm_symbol_, sce_inst, &mem_);
}
#endif