#ifndef SCE_MODULE_CALL_H_
#define SCE_MODULE_CALL_H_
#include "sce_run_vm_helper.h"
#include "sce_search_symbols.h"
#include "sce_built_in_functions.h"
#include "sce_ctx_setter_symbols.h"
#include "sce_dynamic_link.h"
#include "sce_ctx_vm_error.h"
#include "sce_ctx_os_thread.h"
static void operator_call_sce_label(Sce_Run_VM_Context * vm_context, Sce_Binary_Instruction ** sce_inst){
}
static void call_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	abort();
	Sce_Binary_Machine_Instructions* sce_inst_ = *sce_inst;
	Sce_Built_In_Label* built_in_label = search_built_in_label_name(&acs_ctx_to_root(*vm_context).built_in_table, sce_inst_->scope2);

	if (built_in_label) {
		//built_in_label->label_address(sce_inst_->ope1, vm_context->svrs_.svr, vm_context->c_heap.h_table_ + vm_context->c_heap.size_ - 1, &vm_context->vm_error_status);

		return;
	}
	if (&acs_ctx_to_root(*vm_context) == vm_context->now_vm_symbol_) goto GLOBAL_SKIP_BUILT;
	built_in_label = search_built_in_label_name(&vm_context->now_vm_symbol_->built_in_table, sce_inst_->scope2);
GLOBAL_SKIP_BUILT:
	if (built_in_label) {
		//built_in_label->label_address(sce_inst_->ope1, vm_context->svrs_.svr,  vm_context->c_heap.h_table_ + vm_context->c_heap.size_ - 1, &vm_context->vm_error_status);
		return;
	}
	Sce_Binary_Machine_Instructions* label_;
	ctx_error_t res_;
	//label_ = search_label_name(&vm_context->root_symbol.label_table_, sce_inst_->scope2, &res_);
	if (!label_) {
		access_vm_ctx_for_throw(
		ctx_function_defined_failed,
			*vm_context,
			sce_inst_->scope2
		);
		return;
	}
	else {
		
		uint32_t func_args_num_ = sce_inst_->ope1;

		acs_ctx_to_ctx_status(*vm_context).label_context_->label_address_ = sce_inst_;
		
		Sce_Binary_Machine_Instructions* vm_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, label_);
		Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(vm_context->c_heap.h_table_, vm_context->c_heap.size_);
		if(!h_){
			access_vm_ctx_for_throw(
		ctx_memory_allocation_failed,
			*vm_context);
			return;
		}
		vm_context->c_heap.h_table_ = h_;
		vm_context->c_heap.size_++;

		*sce_inst = vm_;
		uint32_t require_args = vm_->ope1;
		if (func_args_num_ != require_args) {
			access_vm_ctx_for_throw(
			ctx_function_argc_failed,
			*vm_context,
			vm_->scope2, require_args, func_args_num_);
			return;
		}
		
		vm_context->sce_stack_.stack_point_ = vm_context->sce_stack_.stack_size_;
		acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;
		return;
	}
	//label_ = search_label_name(&vm_context->now_vm_symbol_->label_table_, sce_inst_->scope2, &res_);
	if (!label_) {
		//ctx_function_defined_failed(vm_context->vm_error_status, sce_inst_->scope2);
		return;
	}
	uint32_t func_args_num_ = sce_inst_->ope1;

	acs_ctx_to_ctx_status(*vm_context).label_context_->label_address_ = sce_inst_ + 1;
	Sce_Binary_Machine_Instructions* vm_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, label_);
	Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(vm_context->c_heap.h_table_, vm_context->c_heap.size_);
	if(!h_){
		//ctx_memory_allocation_failed(vm_context->vm_error_status);
		return;
	}
	vm_context->c_heap.h_table_ = h_;
	vm_context->c_heap.size_++;

	*sce_inst = vm_;
	uint32_t require_args = vm_->ope1;
	if (func_args_num_ != require_args) {
		//ctx_function_argc_failed(vm_context->vm_error_status, vm_->scope2, require_args, func_args_num_);

		return;

	}
	vm_context->sce_stack_.stack_point_ = vm_context->sce_stack_.stack_size_;
	acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;
}
static Sce_Virtual_Memory * access_sce_event_member(Sce_VM_Symbol_Table * event_table, const uint8_t * name_){
	Sce_VM_Object_Table * obj_ = event_table->obj_table_;
	while(obj_){
		if(simple_strcmp(obj_->obj_name_, name_)) return &obj_->svm;
		obj_ = obj_->next_;
	}
	return NULL;
}
static sce_built_in_func_api access_sce_event_built_in_label_member(Sce_VM_Symbol_Table * event_table, const uint8_t * name_){
	Sce_Built_In_Label_Table * lt_ = &event_table->built_in_table;
	size_t i = 0;
	while(i < lt_->size_){
		if(simple_strcmp(lt_->label_[i].label_name, name_)) return lt_->label_[i].label_address;
		++i;
	}
	return NULL;
}
static Sce_VM_Overload_Label * access_sce_event_label_member(Sce_VM_Symbol_Table * event_table, const uint8_t * name_){
	Sce_VM_Label_Table * obj_ = &event_table->label_table_;
	size_t i = 0;
	while(i < obj_->size_){
		Sce_Binary_Machine_Instructions * ld = (*(obj_->label_ + i)).label_address_;
		if(simple_strcmp(ld->scope2, name_)) return obj_->label_ + i;
		if(!(*(obj_->label_ + i)).count_) break;
		i += (*(obj_->label_ + i)).count_;
	}
		
	return NULL;
}
static bool access_sce_member_name_label(Sce_VM_Symbol_Table * st, const uint8_t * name_, Sce_Virtual_Register * dst){
	Sce_VM_Overload_Label * label_ = access_sce_event_label_member(st, name_);
	if(!label_) {
		sce_built_in_func_api built_label_ = access_sce_event_built_in_label_member(st, name_);
		if(!built_label_) return false;
		//printf(">>%p\n", built_label_);
		dst->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		access_svr_blvalue(*dst) = built_label_;
		return true;
	}
	dst->sce_run_value.value_type = E_Sce_Run_Function_Value;
	access_svr_lvalue(*dst) = label_;
	//access_vm_ctx_svr(*vm_context, sce_inst->ope1).sce_run_value.lvalue = label_;
	//access_vm_ctx_svr(*vm_context, sce_inst->ope1).sce_run_value.value_type = E_Sce_Run_Function_Value;
	return true;
}
/*
static void access_sce_member_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst, Sce_Virtual_Register * svr) {
	Sce_Virtual_Register * reg_ = &vm_context->svrs_.svr[sce_inst->ope1];
	
	switch (svr->sce_run_value.value_type) {
	case E_Sce_Run_Vector3_Value:
	Sce_Const_Member_Access * value_ = get_sce_vector3_member(access_svr_v3value(*reg_), sce_inst->scope2);
	if(!value_){
		ctx_memory_allocation_failed(vm_context->vm_error_status);
		return;
	}
	access_svr_cmvalue(access_vm_ctx_svr(*vm_context, sce_inst->ope1)) = value_;
	access_vm_ctx_svr(*vm_context, sce_inst->ope1).sce_run_value.value_type = E_Sce_Run_Const_Member_Value;
	break;
	case E_Sce_Run_Name:
		Sce_Virtual_Memory * mem = access_sce_event_member(access_svr_nvalue(*svr), sce_inst->scope2);
		if(!mem) {
			ctx_memory_allocation_failed(vm_context->vm_error_status);
			return;
		}
		access_svr_mvalue(access_vm_ctx_svr(*vm_context, sce_inst->ope1))= mem;
		access_vm_ctx_svr(*vm_context, sce_inst->ope1).sce_run_value.value_type = E_Sce_Run_Mem_Value;
		break;
	case E_Sce_Run_Obj_Value:
		assert(false);
		break;
		default:
			//ctx_type_obj_failed(vm_context->vm_error_status, run_value_type_str[svr->sce_run_value.value_type]);
		return;
	}
	return;
}
*/
static void access_sce_member(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	/*DST*/
	Sce_Virtual_Register * reg_ = get_svr(vm_context, sce_inst->ope1);
	if(!reg_){
		access_vm_ctx_for_throw(
			ctx_invalid_register_failed,
			*vm_context,
			sce_inst->ope1);
		return;
	}
	/*RESOLVE*/
	Sce_Virtual_Register * mem_ = sce_resolve_register_type(reg_);

	switch (access_svr_value_type(*mem_)){
		
	case E_Sce_Run_Vector3_Value:
		Sce_Const_Member_Access * value_ = get_sce_vector3_member(access_svr_v3value(*mem_), sce_inst->scope2);
		if(!value_){
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*vm_context);
			return;
		}
		access_svr_cmvalue(*reg_) = value_;
		access_svr_value_type(*reg_)= E_Sce_Run_Const_Member_Value;
		break;
	case E_Sce_Run_Name:
		Sce_Virtual_Memory * mem = access_sce_event_member(access_svr_nvalue(*mem_), sce_inst->scope2);
		if(!mem) {
			access_vm_ctx_for_throw(
			ctx_define_object_failed,
			*vm_context,
			sce_inst->scope2
			);
			return;
		}
		access_svr_mvalue(*reg_)= mem;
		access_svr_value_type(*reg_) = E_Sce_Run_Mem_Value;
	break;
	case E_Sce_Run_Obj_Value:
		assert(false);
		exit(1);
		break;
	case E_Sce_Run_Dynamic_Link_Value:
		sce_built_in_func_api bl_ = load_sce_dl_func(access_svr_dlvalue(*mem_), sce_inst->scope2);
		if(!bl_){
			access_vm_ctx_for_throw(
			ctx_define_object_failed,
			*vm_context,
			sce_inst->scope2
			);
			return;
		}
		access_svr_blvalue(*reg_) = bl_;
		access_svr_value_type(*reg_) = E_Sce_Run_Built_In_Function_Value;
		break;
	default:
		access_vm_ctx_for_throw(
			ctx_type_obj_failed,
			*vm_context,
			run_value_type_str[access_svr_value_type(*mem_)]
		);
	}
}
/*
static void access_sce_label_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst, Sce_Virtual_Register * svr) {
	Sce_Virtual_Register * dst_ = get_svr(vm_context, sce_inst->ope1);
	switch (svr->sce_run_value.value_type) {
	case E_Sce_Run_Byte_Value:{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&byte_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
			ctx_instance_obj_modules_failed(vm_context->vm_error_status, E_Sce_Run_Byte_Value, sce_inst->scope2);}
		else{
			access_svr_blvalue(access_vm_ctx_svr(*vm_context, sce_inst->ope1)) = built_label->label_address;
			vm_context->svrs_.svr[sce_inst->ope1].sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	case E_Sce_Run_Vector3_Value:
		assert(false);
	break;
	case E_Sce_Run_Name:
		if(!access_sce_member_name_label(access_svr_nvalue(*svr), sce_inst->scope2, dst_)) {
			ctx_memory_allocation_failed(vm_context->vm_error_status);
		}
	break;
	case E_Sce_Run_Obj_Value:
		assert(false);
		break;
	
	case E_Sce_Run_Array_Value:{

		Sce_Built_In_Label* built_label = search_built_in_label_name(&array_class_built_in_table, sce_inst->scope2);
		if (!built_label) {ctx_instance_obj_modules_failed(vm_context->vm_error_status, E_Sce_Run_Array_Value, sce_inst->scope2);}
		else {
			access_svr_blvalue(*dst_) = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_String_Value:
	{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&str_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
			ctx_instance_obj_modules_failed(vm_context->vm_error_status, E_Sce_Run_String_Value, sce_inst->scope2);
		}
		else {
			access_svr_blvalue(*dst_) = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	default:
		ctx_instance_obj_modules_failed(vm_context->vm_error_status, svr->sce_run_value.value_type, sce_inst->scope2);
	}
}
*/
static void restoration_check_event_ctx(Sce_Run_VM_Context * vm_context, Sce_Binary_Machine_Instructions ** inst_){	
	Sce_VM_Label_Table_Context * ctx_label_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_;
	vm_context->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_->stack_point;
	acs_ctx_to_ctx_status(*vm_context).label_context_->next_ = NULL;
	s_free(acs_ctx_to_ctx_status(*vm_context).label_context_);
	acs_ctx_to_ctx_status(*vm_context).label_context_ = ctx_label_;
	Sce_Binary_Machine_Instructions* inst = ctx_label_->label_address_;
	uint32_t i_ = 0;
	if(inst->ope1 < inst->ope2) i_++;
	size_t sub_size_ = inst->ope1 + i_ + 1;
	smart_memcpy_p(svrs_access_begin(vm_context->svrs_.svr), vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_ - sub_size_, Sce_Virtual_Memory, inst->ope1);
	if(i_){
		
		Sce_Virtual_Register * svr_ = get_svr(vm_context, inst->ope2);
		smart_memcpy_p(svr_, vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_ - i_ - 1, Sce_Virtual_Memory, i_);
	}
	Sce_Virtual_Memory vm_;
	smart_memcpy_p(&vm_, vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_ - 1, Sce_Virtual_Memory, 1);
	assert(vm_.sce_run_value.value_type == E_Sce_Run_Name);
	vm_context->now_vm_symbol_ = access_svr_nvalue(vm_);

	if (vm_context->sce_stack_.stack_size_ - sub_size_) {
		Sce_Virtual_Memory* stacks_ = smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sub_size_);
		if (!stacks_) {
			
			access_vm_ctx_for_throw(
			stack_memory_allocation_failed,
			*vm_context
			);

			return;

		}
		vm_context->sce_stack_.stack_mem_ = stacks_;
	}
	else s_free(vm_context->sce_stack_.stack_mem_);
	vm_context->sce_stack_.stack_size_  -= sub_size_;
	*inst_ = inst;
}

static bool access_sce_event_check(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst_) {
	Sce_Binary_Machine_Instructions* sce_inst = *sce_inst_;
	Sce_Virtual_Register * svr = get_svr(vm_context, sce_inst->ope2);
	if(!svr){
		access_vm_ctx_for_throw(
			ctx_invalid_register_failed,
			*vm_context,sce_inst->ope1
		);
		return true;
	}
	svr = sce_resolve_register_type(svr);
	if(!is_svr_type(svr, E_Sce_Run_Name)) {
		return true;
	}
	//sce_thread_idle_lock(vm_context->thread_->lock_sub_);
	//if(vm_context->thread_->lock_ctx_){
	//	if(vm_context->thread_->lock_ctx_ != vm_context){
	//		sce_thread_idle_lock(vm_context->thread_->lock_);
	//		vm_context->thread_->lock_ctx_ = vm_context;
	//	}
	//}
	//else{
	//	sce_thread_idle_lock(vm_context->thread_->lock_);
	//	vm_context->thread_->lock_ctx_ = vm_context;
	//}
	sce_thread_idle_lock(acs_ctx_to_thread(*vm_context).lock_fld_);
	Sce_Binary_Machine_Instructions* sce_name_init_inst = access_svr_nvalue(*svr)->init_label_;//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->init_label_;
	if(sce_name_init_inst){
		//if(!vm_context->thread_->sy_) vm_context->thread_->sy_ = svr->sce_run_value.nvalue;
		access_svr_nvalue(*svr)->init_label_ = NULL;
		sce_thread_idle_unlock(acs_ctx_to_thread(*vm_context).lock_fld_);
		uint32_t i_ = 0;
		if(sce_inst->ope1 < sce_inst->ope2) i_++;
		Sce_Virtual_Memory vm_;
		access_svr_nvalue(vm_) = vm_context->now_vm_symbol_;
		vm_.sce_run_value.value_type = E_Sce_Run_Name;
		vm_context->now_vm_symbol_ = access_svr_nvalue(*svr);
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue;
		acs_ctx_to_ctx_status(*vm_context).label_context_->label_address_ = sce_inst;
		Sce_Binary_Machine_Instructions * inst_ = set_new_init_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, sce_name_init_inst);
		*sce_inst_ = sce_name_init_inst;
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->init_label_ = NULL;
		
		//vm_context->now_vm_symbol_->global_field.next_ = acs_ctx_to_ctx_status(*vm_context).label_context_;
		//acs_ctx_to_ctx_status(*vm_context).label_context_ = &vm_context->now_vm_symbol_->global_field;
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->global_field.label_address_ = NULL;
		
		Sce_Virtual_Memory* stacks_ = smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1 + i_ + 1);
		if (!stacks_) {
			
			access_vm_ctx_for_throw(
			stack_memory_allocation_failed,
			*vm_context
			);
			return false;
		}
		vm_context->sce_stack_.stack_mem_ = stacks_;
		
		smart_memcpy_p(vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_, svrs_access_begin(vm_context->svrs_.svr), Sce_Virtual_Memory, sce_inst->ope1);
		if(i_)	{
			Sce_Virtual_Register * svr_ = get_svr(vm_context, sce_inst->ope2);
			smart_memcpy_p(vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_ + sce_inst->ope1, svr_, Sce_Virtual_Memory, i_);
		}
		smart_memcpy_p(vm_context->sce_stack_.stack_mem_ + vm_context->sce_stack_.stack_size_ + sce_inst->ope1 + i_, &vm_, Sce_Virtual_Memory, 1);
		vm_context->sce_stack_.stack_size_ = vm_context->sce_stack_.stack_size_ + sce_inst->ope1 + i_ + 1;

		vm_context->sce_stack_.stack_point_ = vm_context->sce_stack_.stack_size_;

		acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;
		acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ = vm_context->sce_stack_.stack_point_;
		return false;
	}
	sce_thread_idle_unlock(acs_ctx_to_thread(*vm_context).lock_fld_);
	return true;
}
static void access_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	
	Sce_Virtual_Register * dst_ = get_svr(vm_context, sce_inst->ope1);
	if(!dst_){
		access_vm_ctx_for_throw(
			ctx_invalid_register_failed,
			*vm_context,sce_inst->ope1
		);
	}
	Sce_Virtual_Memory * mem_ = sce_resolve_register_type(dst_);
	switch (mem_->sce_run_value.value_type){
	case E_Sce_Run_Name:
		if(!access_sce_member_name_label(access_svr_nvalue(*mem_), sce_inst->scope2, dst_)) {
			
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*vm_context
			);
		}
	break;
	case E_Sce_Run_Byte_Value:{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&byte_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Byte_Value, sce_inst->scope2
			);
		}
		else{
			access_svr_blvalue(*dst_) = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_Vector3_Value:{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&vector3_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Vector3_Value, sce_inst->scope2
			);
			}
		else{
			access_svr_blvalue(*dst_)  = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_Array_Value:{

		Sce_Built_In_Label* built_label = search_built_in_label_name(&array_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Array_Value, sce_inst->scope2
			);
			}
		else {

			access_svr_blvalue(*dst_)  = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_String_Value:{

		Sce_Built_In_Label* built_label = search_built_in_label_name(&str_class_built_in_table, sce_inst->scope2);
		if (!built_label) {
						access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_String_Value, sce_inst->scope2
			);
		}
		else {
			access_svr_blvalue(*dst_)  = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_Obj_Value:
		/**TODO:*/
		assert(false);
		exit(1);
		break;
	default:
				access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			access_svr_value_type(*dst_), sce_inst->scope2
			);
		break;
	}
}

static void indirect_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	Sce_Binary_Machine_Instructions* sce_inst_ = *sce_inst;
	
	Sce_Virtual_Register* svr = get_svr(vm_context, sce_inst_->ope1);
	if(!svr){
		access_vm_ctx_for_throw(
			ctx_invalid_register_failed,
			*vm_context,sce_inst_->ope1
		);
	}
	if (is_svr_value_type(*svr, E_Sce_Run_Built_In_Function_Value)) {
		access_svr_blvalue(*svr)(sce_inst_->ope2, vm_context->svrs_.svr, vm_context->c_heap.h_table_ + vm_context->c_heap.size_ - 1, &acs_ctx_to_ctx_status(*vm_context));
		
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Function_Value)) {
		
		vm_context->c_heap.heap_sum_heap_ += vm_context->c_heap.h_table_[vm_context->c_heap.size_ - 1].size_;
		uint32_t func_args_num_ = sce_inst_->ope2;
		acs_ctx_to_ctx_status(*vm_context).label_context_->label_address_ = sce_inst_;
		Sce_Binary_Machine_Instructions * offset_ = resolve_sce_override_label(access_svr_lvalue(*svr), func_args_num_);
		if(!offset_){
			offset_ = access_svr_lvalue(*svr)->label_address_;
			
			access_vm_ctx_for_throw(
			ctx_function_argc_failed,
			*vm_context,
			 offset_->scope2, offset_->ope1, func_args_num_);
			return;
		}
		Sce_Binary_Machine_Instructions* vm_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, offset_);
		Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(vm_context->c_heap.h_table_, vm_context->c_heap.size_);

		if(!h_){
			
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*vm_context
			);
			return;
		}

		vm_context->c_heap.h_table_ = h_;
		vm_context->c_heap.size_++;
		*sce_inst = vm_;
		vm_context->sce_stack_.stack_point_ = vm_context->sce_stack_.stack_size_;
		acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;
		acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ = vm_context->sce_stack_.stack_point_;
		return;
	}
	else {
		
			access_vm_ctx_for_throw(
			ctx_type_callabel_failed,
			*vm_context,
			run_value_type_str[vm_context->svrs_.svr[sce_inst_->ope1].sce_run_value.value_type]);
	}
}

static bool return_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	if(!acs_ctx_to_ctx_status(*vm_context).label_context_->next_) {
		delete_sce_label_context_basic(vm_context);
		return false;
	}
	*sce_inst = acs_ctx_to_ctx_status(*vm_context).label_context_->next_->label_address_;

	if((*sce_inst)->sce_bmr_code == E_SCE_BINARY_INST_INDIRECT_CALL__ || (*sce_inst)->sce_bmr_code == E_SCE_BINARY_INST_CALL__){
		vm_context->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_->stack_point;
		run_vm_context_symbol(vm_context);
	}
	else{
		vm_context->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_->stack_point;
		run_vm_context_symbol(vm_context);
		uint32_t ope1 = 0;
		if((*sce_inst)->ope1 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope1 - 1;
		if((*sce_inst)->ope2 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope2 - 1;
		if(ope1){
			stack_size_t load_size_ = ope1;
			acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ -= load_size_;
			vm_context->sce_stack_.stack_size_  -= load_size_;
			smart_memcpy_p(svrs_access_begin(vm_context->svrs_.svr), vm_context->sce_stack_.stack_mem_ + acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_, Sce_Virtual_Memory, load_size_);
			Sce_Virtual_Memory* stacks_ = smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_);
			if (!stacks_) {
			
			access_vm_ctx_for_throw(
			stack_memory_allocation_failed,
			*vm_context
			);
				return true;
			}
			vm_context->sce_stack_.stack_mem_ = stacks_;
		}

		Sce_Virtual_Register * svr1 = get_svr(vm_context, (*sce_inst)->ope1);
		*svr1 = access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN);
	}
	return true;

}

#endif