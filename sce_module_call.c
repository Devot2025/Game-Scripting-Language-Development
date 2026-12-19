#include "sce_module_call.h"
#include "sce_objects.h"
static void operator_call_sce_label(Sce_Run_VM_Context * vm_context sce_no_used_attribute, Sce_Binary_Instruction ** sce_inst sce_no_used_attribute){
}
void call_sce_label(Sce_Run_VM_Context* vm_context sce_no_used_attribute, Sce_Binary_Machine_Instructions** sce_inst sce_no_used_attribute) {
	abort();
}
static Sce_Virtual_Memory * access_sce_event_member(Sce_VM_Symbol_Table * event_table, const uint8_t * name_){
	Sce_VM_Object_Table * obj_ = event_table->obj_table_;
	while(obj_){
		if(u8simple_strcmp(obj_->obj_name_, name_)) return &obj_->svm;
		obj_ = obj_->next_;
	}
	return NULL;
}
static sce_built_in_func_api access_sce_event_built_in_label_member(Sce_VM_Symbol_Table * event_table, const uint8_t * name_){
	Sce_Built_In_Label_Table * lt_ = &event_table->built_in_table;
	size_t i = 0;
	while(i < lt_->size_){
		if(u8simple_strcmp(lt_->label_[i].label_name, name_)) return lt_->label_[i].label_address;
		++i;
	}
	return NULL;
}
Sce_VM_Overload_Label * access_sce_event_label_member(Sce_VM_Symbol_Table * event_table, Sce_Const_Byte * c_byte_, const uint8_t * name_){
	Sce_VM_Label_Table * obj_ = &event_table->label_table_;
	size_t i = 0;
	while(i < obj_->size_){
		Sce_Binary_Machine_Instructions * ld = (*(obj_->label_ + i)).label_address_;
		if(u8simple_strcmp(access_inst_symbol_type(c_byte_->c_bytes_, *ld), name_)) return obj_->label_ + i;
		if(!(*(obj_->label_ + i)).count_) break;
		i += (*(obj_->label_ + i)).count_;
	}
	return NULL;
}

static bool access_sce_member_name_label(Sce_VM_Symbol_Table * st, Sce_Const_Byte * cb_, const uint8_t * name_, Sce_Virtual_Register * dst){
	Sce_VM_Overload_Label * label_ = access_sce_event_label_member(st, cb_, name_);
	if(!label_) {
		sce_built_in_func_api built_label_ = access_sce_event_built_in_label_member(st, name_);
		if(!built_label_) return false;
		dst->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		access_svr_blvalue(*dst) = built_label_;
		return true;
	}
	dst->sce_run_value.value_type = E_Sce_Run_Function_Value;
	access_svr_lvalue(*dst) = label_;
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
void access_sce_member(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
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
		
	case E_Sce_Run_Vector3_Value:{

		float * value_ = get_sce_vector3_const_member(access_svr_v3value(*mem_), acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if(!value_){
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*vm_context);
			return;
		}
		access_svr_cfvalue(*reg_) = value_;
		access_svr_value_type(*reg_) = E_Sce_Run_Const_Float_Value;

	}
		break;
	case E_Sce_Run_Name:
	{
		Sce_Virtual_Memory * mem = access_sce_event_member(access_svr_nvalue(*mem_), acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if(!mem) {
			access_vm_ctx_for_throw(
			ctx_define_object_failed,
			*vm_context,
			acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
			return;
		}
		access_svr_mvalue(*reg_)= mem;
		access_svr_value_type(*reg_) = E_Sce_Run_Mem_Value;
	}
	break;
	case E_Sce_Run_Obj_Value:
		assert(false);
		exit(1);
		break;
	case E_Sce_Run_Dynamic_Link_Value:
		{
		sce_built_in_func_api bl_ = load_sce_dl_func(access_svr_dlvalue(*mem_), acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if(!bl_){
			access_vm_ctx_for_throw(
			ctx_define_object_failed,
			*vm_context,
			acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
			return;
		}
		access_svr_blvalue(*reg_) = bl_;
		access_svr_value_type(*reg_) = E_Sce_Run_Built_In_Function_Value;
	}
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
static void access_const_memory(Sce_Run_VM_Context * vm_context){
	
}
void restoration_check_event_ctx(Sce_Run_VM_Context * vm_context, Sce_Binary_Machine_Instructions ** inst_){	
	Sce_VM_Label_Table_Context * ctx_label_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_;
	vm_context->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_->stack_point;
	acs_ctx_to_ctx_status(*vm_context).label_context_->next_ = NULL;
	s_free(acs_ctx_to_ctx_status(*vm_context).label_context_);
	acs_ctx_to_ctx_status(*vm_context).label_context_ = ctx_label_;
	Sce_Binary_Machine_Instructions* inst = ctx_label_->label_address_;
	uint32_t i_ = 0;
	if(inst->ope1 < inst->ope2) i_++;
	uint32_t sub_size_ = inst->ope1 + i_ + 1;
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
		Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sub_size_);
		//112/3 convert -->smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sub_size_);
		if (!stacks_) {
			
			access_vm_ctx_for_throw(
			stack_memory_allocation_failed,
			*vm_context
			);

			return;

		}
		vm_context->sce_stack_.stack_mem_ = stacks_;
	}
	else sce_type_stack_point_free(vm_context->sce_stack_.stack_mem_);
	vm_context->sce_stack_.stack_size_  -= sub_size_;
	*inst_ = inst;

}

bool access_sce_event_check(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst_) {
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
	if(acs_ctx_to_thread(*vm_context)) assert(false);/*sce_thread_idle_lock(acs_ctx_to_thread(*vm_context).lock_fld_);*/
	Sce_Binary_Machine_Instructions* sce_name_init_inst = access_svr_nvalue(*svr)->init_label_;//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->init_label_;
	if(sce_name_init_inst){
		access_svr_nvalue(*svr)->init_label_ = NULL;
		if(acs_ctx_to_thread(*vm_context)) assert(false);/*sce_thread_idle_unlock(acs_ctx_to_thread(*vm_context).lock_fld_);*/
		uint32_t i_ = 0;
		if(sce_inst->ope1 < sce_inst->ope2) i_++;
		Sce_Virtual_Memory vm_;
		access_svr_nvalue(vm_) = vm_context->now_vm_symbol_;
		vm_.sce_run_value.value_type = E_Sce_Run_Name;
		vm_context->now_vm_symbol_ = access_svr_nvalue(*svr);
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue;
		acs_ctx_to_ctx_status(*vm_context).label_context_->label_address_ = sce_inst;
		//Sce_Binary_Machine_Instructions * inst_ = 
		(void)set_new_init_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, sce_name_init_inst);
		*sce_inst_ = sce_name_init_inst;
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->init_label_ = NULL;
		
		//vm_context->now_vm_symbol_->global_field.next_ = acs_ctx_to_ctx_status(*vm_context).label_context_;
		//acs_ctx_to_ctx_status(*vm_context).label_context_ = &vm_context->now_vm_symbol_->global_field;
		//access_vm_ctx_svr(*vm_context, sce_inst->ope2).sce_run_value.nvalue->global_field.label_address_ = NULL;
		
		Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1 + i_ + 1);
		//CONVERT---->smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1 + i_ + 1);
		ctx_error_t st_ = get_sp_return_address_process(stacks_);
		if(st_ == 0){
			/**RECOVER PROCESS*/
			access_vm_ctx_for_throw(
			stack_memory_allocation_failed,
			*vm_context
			);
			return false;
		}
		if (st_ == -1) {
			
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
	if(acs_ctx_to_thread(*vm_context)) assert(false);/*sce_thread_idle_unlock(acs_ctx_to_thread(*vm_context).lock_fld_);*/
	return true;
}
void access_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	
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
		if(!access_sce_member_name_label(access_svr_nvalue(*mem_), &access_run_vm_ctx_to_bytecode(*vm_context).bytes,acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst), dst_)) {
			
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*vm_context
			);
		}
	break;
	case E_Sce_Run_Byte_Value:{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&byte_class_built_in_table, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Byte_Value, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
		}
		else{
			access_svr_blvalue(*dst_) = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_Vector3_Value:{
		Sce_Built_In_Label* built_label = search_built_in_label_name(&vector3_class_built_in_table, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Vector3_Value, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
			}
		else{
			access_svr_blvalue(*dst_)  = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_Array_Value:{

		Sce_Built_In_Label* built_label = search_built_in_label_name(&array_class_built_in_table, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if (!built_label) {
			access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_Array_Value, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
			}
		else {
			access_svr_blvalue(*dst_)  = built_label->label_address;
			dst_->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		}
	}
	break;
	case E_Sce_Run_String_Value:{

		Sce_Built_In_Label* built_label = search_built_in_label_name(&str_class_built_in_table, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst));
		if (!built_label) {
						access_vm_ctx_for_throw(
			ctx_instance_obj_modules_failed,
			*vm_context,
			E_Sce_Run_String_Value, acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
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
			access_svr_value_type(*dst_), acs_run_ctx_cbyte_ext_inst(*vm_context, *sce_inst)
			);
		break;
	}
}
void sce_access_iter_start(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	Sce_Binary_Machine_Instructions* sce_inst_ = *sce_inst;
	Sce_Virtual_Register* dst = get_svr(vm_context, sce_inst_->ope1);
	Sce_Virtual_Register* src = get_svr(vm_context, sce_inst_->ope2);
	dst = sce_resolve_register_type(dst);
	src = sce_resolve_register_type(src);
	switch (src->sce_run_value.value_type){
	case E_Sce_Run_Array_Value:
		set_register_int_value(*dst, 0);
		break;
	default:
		access_vm_ctx_for_throw(
		ctx_instance_obj_modules_failed,
		*vm_context,
		access_svr_value_type(*src), "iterator::beg");
		break;
	}
}
void sce_access_iter_nxt(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	Sce_Binary_Machine_Instructions* sce_inst_ = *sce_inst;
	Sce_Virtual_Register* svr1 = get_svr(vm_context, sce_inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(vm_context, sce_inst_->ope2);
	Sce_Virtual_Register* svrr = get_svr(vm_context, SCE_VIRTUAL_REGISTER_RETURN);
	svr1 = sce_resolve_register_type(svr1);
	svr2 = sce_resolve_register_type(svr2);
	switch (svr2->sce_run_value.value_type){
	case E_Sce_Run_Array_Value:
		switch (svr1->sce_run_value.value_type){
		case E_Sce_Run_Int_Value:
			sce_access_array_basic(svrr, svr2, svr1);
			*svrr = *(sce_resolve_register_type(svrr));
			break;
		default:
			access_vm_ctx_for_throw(
			ctx_type_another_type_failed,
			*vm_context,
			run_value_type_str[access_svr_value_type(*svr1)],
			run_value_type_str[E_Sce_Run_Int_Value]
			);
			break;
		}
		break;
	default:
		access_vm_ctx_for_throw(
		ctx_instance_obj_modules_failed,
		*vm_context,
		access_svr_value_type(*svr2), "iterator::next");
		break;
	}
}
void sce_access_iter_end(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
	Sce_Binary_Machine_Instructions* sce_inst_ = *sce_inst;
	Sce_Virtual_Register* svr1 = get_svr(vm_context, sce_inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(vm_context, sce_inst_->ope2);
	Sce_Virtual_Register* svrr = get_svr(vm_context, SCE_VIRTUAL_REGISTER_RETURN);
	svr1 = sce_resolve_register_type(svr1);
	svr2 = sce_resolve_register_type(svr2);
	switch (svr2->sce_run_value.value_type){
	case E_Sce_Run_Array_Value:
		switch (svr1->sce_run_value.value_type){
		case E_Sce_Run_Int_Value:
			set_register_bool_value(*svrr, access_svr_ivalue(*svr1) < access_svr_lavalue(*svr2)->size_);
			break;
		default:
			access_vm_ctx_for_throw(
			ctx_type_another_type_failed,
			*vm_context,
			run_value_type_str[access_svr_value_type(*svr1)],
			run_value_type_str[E_Sce_Run_Int_Value]
			);
			break;
		}
		break;
	default:
		access_vm_ctx_for_throw(
		ctx_instance_obj_modules_failed,
		*vm_context,
		access_svr_value_type(*svr2), "iterator::end");
		break;
	}
}

void indirect_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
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
			acs_run_ctx_cbyte_ext_inst(*vm_context, *offset_), offset_->ope1, func_args_num_);
			return;
		}
		Sce_Binary_Machine_Instructions* vm_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*vm_context).label_context_, &access_run_vm_ctx_to_bytecode(*vm_context).bytes, offset_);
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

bool return_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {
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
			uint32_t load_size_ = ope1;
			acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ -= load_size_;
			vm_context->sce_stack_.stack_size_  -= load_size_;
			smart_memcpy_p(svrs_access_begin(vm_context->svrs_.svr), vm_context->sce_stack_.stack_mem_ + acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_, Sce_Virtual_Memory, load_size_);
			Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_);
			//smart_realloc(Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_);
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
