#ifndef SCE_MOV_PROCESS_H_
#define SCE_MOV_PROCESS_H_
#include "sce_run_vm_helper.h"
#include "sce_run_error_func.h"
#include "sce_search_symbols.h"
#include "sce_function_value.h"
#include "sce_module_call.h"
#include "sce_vector.h"
static void smov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void bmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void cmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void fmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void imov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void dmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void select_index_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void rmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void mmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void mov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void rmmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void nmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void stkmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
static void otmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);

static void smov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	if (svr1) {
		Sce_Strings * sce_str = smart_malloc(Sce_Strings, 1);
		if (!sce_str) goto Memory_Error_Label;
		setting_object_gc_status(sce_str->object_status);
		uint8_t * str_ = access_inst_str_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
		uint32_t len_ = u8strlen_u32(str_);

		init_u8_string_buffers(&sce_str->string_object, len_ + 1);
		if (!sce_str->string_object.str__) {
			free(sce_str);
			goto Memory_Error_Label;
		}
		
		append_u8_byte_u8_string_basic(&sce_str->string_object, str_, len_);

		if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_, sce_str, E_Sce_Run_String_Value)){
			delete_u8_string_buffers(&sce_str->string_object);
			free(sce_str);
			goto Memory_Error_Label;
		}
		set_register_string_value(*svr1, sce_str);

		return;
	}
	access_vm_ctx_for_throw(ctx_invalid_register_failed, *sce_vm_context, svr1);
	return;
	Memory_Error_Label:
	access_vm_ctx_for_throw(
	ctx_memory_allocation_failed,*sce_vm_context);
}
static void vmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	if (svr1) {
		set_register_virtual_value(*svr1);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context 
	,sce_inst->ope1);


}

static void bmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	bool bbuf_ = access_inst_bol_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
	if (svr1) {
		set_register_bool_value(*svr1, bbuf_);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context
	,sce_inst->ope1);
	

}

static void cmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	uint8_t cbuf_ = access_inst_chr_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
	if (svr1) {
		set_register_char_value(*svr1, cbuf_);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context
	,sce_inst->ope1);
}
static void fmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	float flt_ = access_inst_flt_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
	if (svr1) {
		set_register_float_value(*svr1, flt_);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,
	sce_inst->ope1);
	
}
static void imov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	int64_t int_ = access_inst_int_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
	if (svr1) {
		set_register_int_value(*svr1, int_);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,
	 sce_inst->ope1);

	
}

static void dmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr = get_svr(sce_vm_context, sce_inst->ope1);
	double dbl_ = access_inst_int_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_inst);
	if (!svr) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);
		
		return;
	}
	set_register_double_value(*svr, dbl_);
}

static void select_index_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* destination = get_svr(sce_vm_context, sce_inst->ope1);
	if (!destination) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);

		return;
	}
	Sce_Virtual_Register* value = destination;
	if (is_svr_type(value, E_Sce_Run_Mem_Value)) {
		value = access_svr_mvalue(*value);
		if (!value) {
			access_vm_ctx_for_throw(
			ctx_array_index_failed,*sce_vm_context,
			"selection");
			return;
		}
	}

	int64_t index = 0;
	switch (access_svr_value_type(*value)) {
	case E_Sce_Run_Bool_Value:
		index = access_svr_bvalue(*value) ? 1 : 0;
		break;
	case E_Sce_Run_Char_Value:
		index = access_svr_cvalue(*value);
		break;
	case E_Sce_Run_Int_Value:
		index = access_svr_ivalue(*value);
		break;
	case E_Sce_Run_Float_Value: {
		float number = access_svr_fvalue(*value);
		if (!(number >= 1.0f && number < (float)sce_inst->ope2 + 1.0f)) {
			index = 0;
			break;
		}
		index = (int64_t)number;
		break;
	}
	case E_Sce_Run_Double_Value: {
		double number = access_svr_dvalue(*value);
		if (!(number >= 1.0 && number < (double)sce_inst->ope2 + 1.0)) {
			index = 0;
			break;
		}
		index = (int64_t)number;
		break;
	}
	default:
		access_vm_ctx_for_throw(
		ctx_numeric_failed,*sce_vm_context,
		"selection");
		return;
	}

	if (index < 1 || (uint64_t)index > sce_inst->ope2) index = 0;
	set_register_int_value(*destination, index);
}


static ctx_error_t rmov_sce_vm_basic(Sce_Virtual_Register* rv1, Sce_Virtual_Register* rv2) {
	ctx_error_t res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	
	if (is_svr_type(rv1, E_Sce_Run_Mem_Value)) {

		if (is_svr_type(rv2, E_Sce_Run_Mem_Value)) {

			

			access_svr_mvalue(*rv1)->sce_run_value
				= access_svr_mvalue(*rv2)->sce_run_value;
		}
		else if (is_svr_type(rv2, E_Sce_Run_Const_Member_Value)) {
			res_ = access_svr_cmvalue(*rv2)->mem_func(access_svr_cmvalue(*rv2), access_svr_mvalue(*rv1), BUILT_IN_MEMBERS_GETTER_STATUS);
		}
		else {
			*access_svr_mvalue(*rv1) = *rv2;

		}
	}
	else if (is_svr_type(rv1, E_Sce_Run_Const_Member_Value)) {
		rv2 = sce_resolve_register_type(rv2);
		res_ =  access_svr_cmvalue(*rv1)->mem_func(access_svr_cmvalue(*rv1), rv2, BUILT_IN_MEMBERS_SETTER_STATUS);
	}
	else if (is_svr_type(rv2, E_Sce_Run_Const_Member_Value)) {
		rv1 = sce_resolve_register_type(rv1);
		res_ = access_svr_cmvalue(*rv2)->mem_func(access_svr_cmvalue(*rv2), rv1, BUILT_IN_MEMBERS_GETTER_STATUS);
	}
	else {
		/**
		 * November 6: There was a bug where, if SVR2 referenced memory, the memory was copied along with the reference.

			In other words, the register could end up containing the array's memory reference information.

			The basic reference memory was missing here. Therefore, if fixing this issue introduces or reveals new bugs, this location is a strong candidate for their source.
			
			If a bug occurs here, another possible approach would be to introduce an instruction that passes the register itself by reference.
		*/
		rv2 = sce_resolve_register_type(rv2);
		*(rv1) = *(rv2);
	}
	return res_;
}
static void rmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	if (svr2 && svr1) {
		
		ctx_error_t res = rmov_sce_vm_basic(svr1, svr2);
		if(res == BUILT_IN_MEMBERS_PROCCESS_STATUS){
			
		}
		else{
			assert(false);
		}
		return;
	}
	if (!svr1) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);

		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope2);

}

static Sce_Virtual_Memory mmov_new_mem(bool * is_result, Sce_Virtual_Memory* mem, Sce_Label_Context_Heap_Table ** heap_, size_t * size_) {
	
	Sce_Virtual_Memory ret = {0};

	switch (mem->sce_run_value.value_type) {
	case E_Sce_Run_Mem_Value:
		goto FALSE_LABEL;
	case E_Sce_Run_Vector3_Value:
		
		Sce_Vector3_Object* newv_ = new_sce_vector3_object(&access_svr_v3value(*mem)->vec3);
		if (!newv_) goto FALSE_LABEL;
		if(!set_new_heap_memory_table(heap_, size_, newv_, E_Sce_Run_Vector3_Value)){
			sce_speed_free(newv_);
			goto FALSE_LABEL;
		}
		set_register_vector3_value(ret, newv_);
		break;
	case E_Sce_Run_Array_Value:
		assert(false);
		break;
	case E_Sce_Run_String_Value:
		Sce_Strings * new_ = smart_malloc(Sce_Strings, 1);
		if (!new_) goto FALSE_LABEL;
		access_svr_sssvalue(ret) = new_;
		setting_object_gc_status(new_->object_status);
		init_u8_string_buffers(&new_->string_object, 1);
		ret.sce_run_value.value_type = mem->sce_run_value.value_type;
		append_u8_string_buffer_u8_string_buffer(&access_svr_sssvalue(ret)->string_object, &access_svr_sssvalue(*mem)->string_object);
		if(!set_new_heap_memory_table(heap_, size_, access_svr_sssvalue(ret), ret.sce_run_value.value_type)){
			delete_u8_string_buffers(&access_svr_sssvalue(ret)->string_object);
			s_free(access_svr_sssvalue(ret));
			goto FALSE_LABEL;
		}
		break;
	default:
		memcpy(&ret.sce_run_value, &mem->sce_run_value, sizeof(Sce_Run_Values));
	}
	*is_result = true;
	return ret;
	FALSE_LABEL:
	*is_result = false;
	return ret;
}
static bool mmov_mem_to_svr(Sce_Virtual_Register* svr, Sce_Virtual_Memory* mem, Sce_Label_Context_Heap_Table ** heap_, size_t *size_) {
	

	bool res = false;

	*svr = mmov_new_mem(&res, mem, heap_, size_);
	return res;
}

static void mrov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr =
	get_svr(sce_vm_context, sce_inst->ope1);
	if(!svr){
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);
		return;
	}
	Sce_VM_Object_Table* obj_table_ = sce_vm_context->now_vm_symbol_->obj_table_;
	obj_table_ = search_object_symbol(obj_table_, sce_inst->scope2);
	if(!obj_table_) goto FALSE_LABEL;
	Sce_Virtual_Memory * v_mem = &obj_table_->svm;
	svr->sce_run_value = v_mem->sce_run_value;
	return;

	//if (&sce_vm_context->root_symbol != sce_vm_context->now_vm_symbol_) {
	//	obj_table_ = search_object_symbol(sce_vm_context->root_symbol.obj_table_, sce_inst->scope2);
	//}
	if (!obj_table_) {
		obj_table_ = search_object_symbol(
			sce_vm_context->now_vm_symbol_->obj_table_,
			sce_inst->scope2);
	}
	if (!obj_table_) {
		
		
		
	}
	if (obj_table_) {
		Sce_Virtual_Memory * v_mem = &obj_table_->svm;;
		svr->sce_run_value = v_mem->sce_run_value;
		return;
	}
	FALSE_LABEL:
}

static void rmrov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr =
	get_svr(sce_vm_context, sce_inst->ope1);
	if(!svr){
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context, sce_inst->ope1);
		return;
	}
	Sce_Virtual_Memory * svr1 = sce_resolve_register_type(svr);
	sce_resolve_builtin_register_type(svr1);
	*svr = *svr1;
}
static void mmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_VM_Object_Table* obj_table_ = search_object_symbol(sce_vm_context->now_vm_symbol_->obj_table_, sce_inst->scope2);
	if(!obj_table_){
		access_vm_ctx_for_throw(
		ctx_define_object_failed,*sce_vm_context,
		sce_inst->scope2
		);
		return;
	}

	if(!mmov_mem_to_svr(svr, &obj_table_->svm, &access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_)) {
		access_vm_ctx_for_throw(
		ctx_memory_allocation_failed,*sce_vm_context);
		
	}

	return;
	//if (sce_vm_context->root_symbol != sce_vm_context->now_vm_symbol_) {
		Sce_VM_Object_Table* obj_table_root_;// = search_object_symbol(sce_vm_context->root_symbol.global_field.obj_table_, sce_inst->scope2);
		if (obj_table_root_) {

			if(!mmov_mem_to_svr(svr, &obj_table_root_->svm, &access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_)) {
				
				
				
				
			}
			return;
		}
	//}
	
	if (obj_table_) {

		if(!mmov_mem_to_svr(svr, &obj_table_->svm, &access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_)) {
			
			
			
			
		}
		return;
	}
}
static void rmmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svrr = svr;
	if (!svr) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);
		return;
	}
	bool res = false;

	svr = sce_resolve_register_type(svr);
	sce_resolve_builtin_register_type(svr);
	*svrr = mmov_new_mem(&res, svr, &access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_);

	if(!res) {
		access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,
			*sce_vm_context
		);
	}
}

static void mov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr =
		get_svr(sce_vm_context, sce_inst->ope1);
	if (!svr) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context, sce_inst->ope1);
		return;
	}
	Sce_VM_Object_Table* obj_table_ = NULL;
	obj_table_ = sce_vm_context->now_vm_symbol_->obj_table_;
	obj_table_ = search_object_symbol(obj_table_, sce_inst->scope2);
	if(!obj_table_) goto FALSE_LABEL;
	access_svr_mvalue(*svr) = &obj_table_->svm;
	svr->sce_run_value.value_type = E_Sce_Run_Mem_Value;
	return;
	//if (&sce_vm_context->root_symbol != sce_vm_context->now_vm_symbol_) {
		//obj_table_ =
		//	search_object_symbol(sce_vm_context->root_symbol.obj_table_, sce_inst->scope2);
	//}
	if (!obj_table_) {
		obj_table_ = search_object_symbol(
			sce_vm_context->now_vm_symbol_->obj_table_,
			sce_inst->scope2);
	}
	if (!obj_table_) {
		
		
		
	}
	if (obj_table_) {
		//svr->sce_run_value.mvalue = &obj_table_->svm;
		svr->sce_run_value.value_type = E_Sce_Run_Mem_Value;
		return;
	}
	FALSE_LABEL:
}

static void rrmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	if (svr2 && svr1) {
		
		*svr1 = *svr2;
		
		return;
	}
	if (!svr1) {
		access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope1);
		return;
	}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context,sce_inst->ope2);

}
Sce_VM_Symbol_Table * search_sce_names(Sce_VM_Symbol_Table * symbols, const uint8_t * name_){
	while(symbols){
		
		if(simple_strcmp(symbols->module_name_, name_)) return symbols;
		symbols = symbols->next_;
	}
	return NULL;
}
static void nmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
	get_svr(sce_vm_context, sce_inst->ope1);
	if(!simple_strcmp(sce_inst->scope2, global_label))access_svr_nvalue(*svr1) = search_sce_names(sce_vm_context->vm_symbol_, sce_inst->scope2);
	else access_svr_nvalue(*svr1)  = &acs_ctx_to_root(*sce_vm_context);
	access_svr_value_type(*svr1) = E_Sce_Run_Name;
	if(!access_svr_nvalue(*svr1) ){
		access_vm_ctx_for_throw(
		ctx_event_name_found_failed,*sce_vm_context,
			sce_inst->scope2
		);
	}

}
static void stkmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
	get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Memory * mem_;
	
	size_t copy_range = 0;
	if (is_memory_idx_register(sce_inst->ope2)) {

		copy_range = sce_inst->ope2 - sce_inst->ope1;
		if (copy_range) {
			
			
			mem_ = smart_malloc(Sce_Virtual_Memory, copy_range);
			if (!mem_)goto MEMORY_ERROR_PROCESS;
			smart_memcpy_p(mem_, svr1 + 1, Sce_Virtual_Memory, copy_range);
		}
		else {
			if (new_zero_size_array_virtual_memory(access_svr_lavalue(*svr1))) goto MEMORY_ERROR_PROCESS;
		}
	}
	else {


		if (is_memory_idx_general_register(sce_inst->ope1 + 1)) {
			Sce_Virtual_Register* svro = svr1 + 1;
			Sce_Virtual_Register* svrs = now_stack_mem(now_stack_idx(SCE_VIRTUAL_STACK_MIN, *sce_vm_context), *sce_vm_context);
			
			
			
			uint32_t res_size_ = 0;
			uint32_t i = SCE_VIRTUAL_REGISTER_MAX - sce_inst->ope1;
			uint32_t j = sce_inst->ope2 - SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			res_size_ = i + j;
			mem_ = smart_malloc(Sce_Virtual_Memory, res_size_);
			if (!mem_) goto MEMORY_ERROR_PROCESS; 
			copy_range = res_size_;
			smart_memcpy_p(access_svr_lavalue(*svr1)->mem_, svro, Sce_Virtual_Memory, i);
			smart_memcpy_p(access_svr_lavalue(*svr1)->mem_ + i, svrs, Sce_Virtual_Memory, j);

		}
		else {
			
			uint32_t res_size_ = sce_inst->ope2 - sce_inst->ope1;
			if (res_size_) {
				Sce_Virtual_Register* svrs = now_stack_mem(now_stack_idx(sce_inst->ope1 + 1, *sce_vm_context), *sce_vm_context);

				mem_ = smart_malloc(Sce_Virtual_Memory, res_size_);
				if (!mem_) goto MEMORY_ERROR_PROCESS; 
				copy_range = res_size_;
				smart_memcpy_p(mem_, svrs, Sce_Virtual_Memory, res_size_);

			}
			else {
				if (new_zero_size_array_virtual_memory(access_svr_lavalue(*svr1))) goto MEMORY_ERROR_PROCESS;

			}

		}
	}
	Sce_Stacks_Object * obj_ = new_stack_objects(mem_, copy_range);
	access_svr_stvalue(*svr1) = obj_;
	svr1->sce_run_value.value_type = E_Sce_Run_Stack_Value;

	if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_, access_svr_stvalue(*svr1), E_Sce_Run_Stack_Value)) {
		s_free(access_svr_lavalue(*svr1));
		goto MEMORY_ERROR_PROCESS;
	}

	return;
MEMORY_ERROR_PROCESS:
	access_vm_ctx_for_throw(
		ctx_memory_allocation_failed,*sce_vm_context);
}
static void amov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {

	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);

	svr1->sce_run_value.value_type = E_Sce_Run_Array_Value;
	access_svr_lavalue(*svr1) = smart_malloc(Sce_List_Array, 1);
	if (!access_svr_lavalue(*svr1)) goto MEMORY_ERROR_PROCESS;
	setting_object_gc_status(access_svr_lavalue(*svr1)->obj_status);
	if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_, access_svr_lavalue(*svr1), E_Sce_Run_Array_Value)) {
		s_free(access_svr_lavalue(*svr1));
		goto MEMORY_ERROR_PROCESS;
	}
	if (is_memory_idx_register(sce_inst->ope2)) {
		uint32_t copy_range = sce_inst->ope2 - sce_inst->ope1;
		if (copy_range) {
			

			access_svr_lavalue(*svr1)->mem_ = smart_malloc(Sce_Virtual_Memory, copy_range);
			if (!access_svr_lavalue(*svr1)->mem_)goto MEMORY_ERROR_PROCESS;
			access_svr_lavalue(*svr1)->size_= copy_range;
			smart_memcpy_p(access_svr_lavalue(*svr1)->mem_, svr1 + 1, Sce_Virtual_Memory, copy_range);
			
		}
		else {
			if (new_zero_size_array_virtual_memory(access_svr_lavalue(*svr1))) goto MEMORY_ERROR_PROCESS;
		}
	}
	else {
		if (is_memory_idx_general_register(sce_inst->ope1 + 1)) {
			Sce_Virtual_Register* svro = svr1 + 1;
			Sce_Virtual_Register* svrs = now_stack_mem(now_stack_idx(SCE_VIRTUAL_STACK_MIN, *sce_vm_context), *sce_vm_context);
			
			
			uint32_t res_size_ = 0;
			uint32_t i = SCE_VIRTUAL_REGISTER_MAX - sce_inst->ope1;
			uint32_t j = sce_inst->ope2 - SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			res_size_ = i + j;
			access_svr_lavalue(*svr1)->mem_ = smart_malloc(Sce_Virtual_Memory, res_size_);
			if (!access_svr_lavalue(*svr1)->mem_) goto MEMORY_ERROR_PROCESS; 
			access_svr_lavalue(*svr1)->size_ = res_size_;
			smart_memcpy_p(access_svr_lavalue(*svr1)->mem_, svro, Sce_Virtual_Memory, i);
			smart_memcpy_p(access_svr_lavalue(*svr1)->mem_ + i, svrs, Sce_Virtual_Memory, j);

		}
		else {
			
			uint32_t res_size_ = sce_inst->ope2 - sce_inst->ope1;
			if (res_size_) {
				Sce_Virtual_Register* svrs = now_stack_mem(now_stack_idx(sce_inst->ope1 + 1, *sce_vm_context), *sce_vm_context);

				access_svr_lavalue(*svr1)->mem_ = smart_malloc(Sce_Virtual_Memory, res_size_);
				if (!access_svr_lavalue(*svr1)->mem_) goto MEMORY_ERROR_PROCESS; 
				access_svr_lavalue(*svr1)->size_ = res_size_;
				smart_memcpy_p(access_svr_lavalue(*svr1)->mem_, svrs, Sce_Virtual_Memory, res_size_);

			}
			else {
				if (new_zero_size_array_virtual_memory(access_svr_lavalue(*svr1))) goto MEMORY_ERROR_PROCESS;

			}

		}
	}
	return;
MEMORY_ERROR_PROCESS:
	access_vm_ctx_for_throw(
		ctx_memory_allocation_failed,*sce_vm_context);
}

static void omov_sce_vm_basic(Sce_Run_VM_Context * sce_vm_context, Sce_Virtual_Register* svr1, Sce_Virtual_Register* svr2) {
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) *svr1 = *access_svr_mvalue(*svr2);
	else *svr1 = *svr2;
}

static void omov_sce_vm(Sce_Run_VM_Context * sce_vm_context, Sce_Binary_Machine_Instructions * sce_inst) {
		
		Sce_Virtual_Register* svr1 =
			get_svr(sce_vm_context, sce_inst->ope1);
		Sce_Virtual_Register* svr2 =
			get_svr(sce_vm_context, sce_inst->ope2);
		if (svr2 && svr1) {
			
			omov_sce_vm_basic(sce_vm_context, svr1, svr2);
			return;
		}
		if (!svr1) {
			access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context, sce_inst->ope1);
			return;
		}
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*sce_vm_context, sce_inst->ope2);		
}
static bool cast_to_bool(Sce_Run_VM_Context * ctx_,Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		return 0;
		case E_Sce_Run_Bool_Value:
		return access_svr_bvalue(*mem);
		case E_Sce_Run_Char_Value:
		return (bool)access_svr_cvalue(*mem);
		case E_Sce_Run_Int_Value:
		return (bool)access_svr_ivalue(*mem);
		case E_Sce_Run_Float_Value:
		return (bool)access_svr_fvalue(*mem);
		case E_Sce_Run_Double_Value:
		return (bool)access_svr_dvalue(*mem);
		case E_Sce_Run_String_Value:
		return (bool)access_svr_ssvalue(*mem).str__[0];
	default:
		access_vm_ctx_for_throw(
			ctx_cast_type_failed,*ctx_,
		 run_value_type_str[mem->sce_run_value.value_type], run_value_type_str[E_Sce_Run_Bool_Value]);
		break;
	}
}

static uint8_t cast_to_char(Sce_Run_VM_Context * ctx_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		return 0;
		case E_Sce_Run_Bool_Value:
		return (uint8_t)access_svr_bvalue(*mem);
		case E_Sce_Run_Char_Value:
		return access_svr_cvalue(*mem);
		case E_Sce_Run_Int_Value:
		return (uint8_t)access_svr_ivalue(*mem);
		case E_Sce_Run_Float_Value:
		return (uint8_t)access_svr_fvalue(*mem);
		case E_Sce_Run_Double_Value:
		return (uint8_t)access_svr_dvalue(*mem);
		case E_Sce_Run_String_Value:
		return (uint8_t)access_svr_ssvalue(*mem).str__[0];
	default:
		access_vm_ctx_for_throw(
		ctx_cast_type_failed,*ctx_,
		 run_value_type_str[mem->sce_run_value.value_type], run_value_type_str[E_Sce_Run_Char_Value]);
		break;
	}
}

static int64_t cast_to_int(Sce_Run_VM_Context * ctx_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		return 0;
		case E_Sce_Run_Bool_Value:
		return (int64_t)access_svr_bvalue(*mem);
		case E_Sce_Run_Char_Value:
		return (int64_t)access_svr_cvalue(*mem);
		case E_Sce_Run_Int_Value:
		return access_svr_ivalue(*mem);
		case E_Sce_Run_Float_Value:
		
		return (int64_t)access_svr_fvalue(*mem);
		case E_Sce_Run_Double_Value:
		return (int64_t)access_svr_dvalue(*mem);
		case E_Sce_Run_String_Value:
		return (int64_t)access_svr_ssvalue(*mem).str__[0];
	default:
		access_vm_ctx_for_throw(
			ctx_cast_type_failed,*ctx_,
		run_value_type_str[mem->sce_run_value.value_type], run_value_type_str[E_Sce_Run_Int_Value]);
		break;
	}
}

static float cast_to_float(Sce_Run_VM_Context * ctx_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		return 0;
		case E_Sce_Run_Bool_Value:
		return (float)access_svr_bvalue(*mem);
		case E_Sce_Run_Char_Value:
		return (float)access_svr_cvalue(*mem);
		case E_Sce_Run_Int_Value:
		
		return (float)access_svr_ivalue(*mem);
		case E_Sce_Run_Float_Value:
		return (float)access_svr_fvalue(*mem);
		case E_Sce_Run_Double_Value:
		return (float)access_svr_dvalue(*mem);
		case E_Sce_Run_String_Value:
		return (float)access_svr_ssvalue(*mem).str__[0];
	default:
		access_vm_ctx_for_throw(
			ctx_cast_type_failed,*ctx_,
		run_value_type_str[mem->sce_run_value.value_type], run_value_type_str[E_Sce_Run_Float_Value]);
		break;
	}
}

static U8_String_Buffers cast_to_str(Sce_Run_VM_Context * ctx_, Sce_Virtual_Memory * mem){
	U8_String_Buffers u;
	uint32_t len_;
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		len_ = strlen(virtual_string);
		init_u8_string_buffers(&u, len_);
		append_u8_byte_u8_string_basic(&u, virtual_string, len_);
		break;
		case E_Sce_Run_Bool_Value:
		const uint8_t * ts_ = access_svr_bvalue(*mem) ? bool_true_string : bool_false_string;
		len_ = strlen(ts_);
		append_u8_byte_u8_string_basic(&u, ts_, len_);
		break;
		case E_Sce_Run_Char_Value:
		init_u8_string_buffers(&u, 1);
		append_u8_byte_u8_string_buffer(&u, access_svr_cvalue(*mem));
		break;
		case E_Sce_Run_Int_Value:
		init_u8_string_buffers(&u, 1);

		to_u64_u8strbuf(&u, access_svr_ivalue(*mem));
		break;
		case E_Sce_Run_Float_Value:
		init_u8_string_buffers(&u, 1);

		to_float_u8strbuf(&u, access_svr_fvalue(*mem));

		break;
		case E_Sce_Run_Double_Value:
		init_u8_string_buffers(&u, 1);
		to_float_u8strbuf(&u, access_svr_dvalue(*mem));
		break;
		case E_Sce_Run_String_Value:
		init_u8_string_buffers(&u, access_svr_sssvalue(*mem)->string_object.index__);
		append_u8_string_buffer_u8_string_buffer(&u, &access_svr_sssvalue(*mem)->string_object);
		break;
	default:
		access_vm_ctx_for_throw(
			ctx_cast_type_failed,*ctx_,
		run_value_type_str[mem->sce_run_value.value_type], run_value_type_str[E_Sce_Run_Float_Value]);
		u.str__ = NULL;
		u.size__ = u.index__ = 0;
		break;
	}
	return u;

}

static void otmov_sce_vm(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst){


	Sce_Virtual_Register * svrr = &access_vm_ctx_svr(*sce_vm_context, SCE_VIRTUAL_REGISTER_RETURN);
	Sce_Virtual_Register * svr1 = &access_vm_ctx_svr(*sce_vm_context, 1);
	svr1 = sce_resolve_register_type(svr1);
	switch (sce_inst->ope2){
	case 0:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;

		access_svr_bvalue(*svrr) = cast_to_bool(sce_vm_context, svr1);
		svrr->sce_run_value.value_type = E_Sce_Run_Bool_Value;
		break;
	case 1:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;
		access_svr_cvalue(*svrr) = cast_to_char(sce_vm_context, svr1);
		svrr->sce_run_value.value_type = E_Sce_Run_Char_Value;
		break;
	case 2:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;

		access_svr_ivalue(*svrr) = cast_to_int(sce_vm_context, svr1);
		svrr->sce_run_value.value_type = E_Sce_Run_Int_Value;
		break;
	case 3:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;

		access_svr_fvalue(*svrr) = cast_to_float(sce_vm_context, svr1);
		svrr->sce_run_value.value_type = E_Sce_Run_Float_Value;
		break;
	case 4:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;

		break;
	case 5:
		if(sce_inst->ope1 != 1) goto ARGC_FAILED;
		
		U8_String_Buffers u = cast_to_str(sce_vm_context, svr1);
		
		new_sce_string_heap(svrr, &access_vm_ctx_label_heaps_(*sce_vm_context), &u);
		break;
	case 7:
		if(sce_inst->ope1 == 1) construct_vec3_argc1(&acs_ctx_to_ctx_status(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context), svrr, svr1);
		else if(sce_inst->ope1 == 3) 
		construct_vec3_argc3(&acs_ctx_to_ctx_status(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context), svrr, svr1, &access_vm_ctx_svr(*sce_vm_context, 2), &access_vm_ctx_svr(*sce_vm_context, 3));
		else goto ARGC_FAILED;
		break;
	default:
		tmp_printf_e("type %d\n", sce_inst->ope2);
		assert(false);
		break;
	}	
	return;
	ARGC_FAILED:
	const uint8_t * std_type_list[] = {"bool", "char", "int", "float", "str", "vec2", "vec3", "vec4", "quat"};	
	access_vm_ctx_for_throw(
		ctx_function_argc_failed,*sce_vm_context,
	 std_type_list[sce_inst->ope2], 1, sce_inst->ope1);
}
// value_[0] = value_.add(1)
//
static ctx_error_t sce_object_ffmov(Sce_Run_VM_Context* vm_context, Sce_Virtual_Register * svr1, const uint8_t * func_name){
	Sce_VM_Overload_Label * label_ = access_sce_event_label_member(access_svr_nvalue(*svr1) , func_name);	
	if(!label_){
		return -2;
	}
	Sce_Function_Objects * fo_ = new_symbol_table_function_object(label_, access_svr_nvalue(*svr1) );
	if(!fo_) return -1;
	if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*vm_context), &access_vm_ctx_label_heaps_(*vm_context).size_, fo_, E_Sce_Run_Function_Object_Value)){
		free(fo_);
		return -1;
	}
	access_svr_ffvalue(*svr1) = fo_;
	svr1->sce_run_value.value_type = E_Sce_Run_Function_Object_Value;
	return 1;
}
static ctx_error_t sce_built_in_ffmov
(Sce_Run_VM_Context* vm_context, Sce_Virtual_Register * svr1, Sce_Built_In_Label_Table * table_, Sce_Run_Value_Type type_, void * object_, const uint8_t * func_name){
	Sce_Built_In_Label * built_ = search_built_in_label_name(
		table_,
		func_name
	);
	if(!built_) return -2;
	Sce_Function_Objects * fo_ = new_built_in_function_object(built_->label_address, object_, type_);
	if(!fo_) return -1;
	if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*vm_context), &access_vm_ctx_label_heaps_(*vm_context).size_, fo_, E_Sce_Run_Function_Object_Value)){
		free(fo_);
		return -1;
	}
	access_svr_ffvalue(*svr1) = fo_;
	svr1->sce_run_value.value_type = E_Sce_Run_Function_Object_Value;
	return 1;
}
static void ffmov_sce_vm(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(vm_context, sce_inst->ope1);
	if(!svr1)goto INVALID_CTX_REGISTER_LABEL;
	svr1 = sce_resolve_register_type(svr1);
	ctx_error_t res_ = -3;
	const uint8_t * func_name = sce_inst->scope2;
	switch (svr1->sce_run_value.value_type){
	case E_Sce_Run_Name:
	res_ = sce_object_ffmov(vm_context, svr1, func_name);
		break;
	case E_Sce_Run_Obj_Value:

		break;
	case E_Sce_Run_Stack_Value:
		break;
	case E_Sce_Run_Array_Value:
	res_ = sce_built_in_ffmov(vm_context, svr1, &array_class_built_in_table, svr1->sce_run_value.value_type, access_svr_lavalue(*svr1),func_name);
		break;
	case E_Sce_Run_String_Value:
	res_ = sce_built_in_ffmov(vm_context, svr1, &str_class_built_in_table, svr1->sce_run_value.value_type, access_svr_sssvalue(*svr1), func_name);
		break;
	default:
	access_vm_ctx_for_throw(
		ctx_value_type_failed,*vm_context,
		run_value_type_str[svr1->sce_run_value.value_type]);
	}
	if(res_ == 1) return;
	if(res_ == -3) goto INVALID_CTX_REGISTER_LABEL;
	if(res_ == -1) goto MEMORY_ERROR_PROCESS;
	if(res_ == -2) goto FUNCTION_DEFINE_LABEL;
	assert(false);
	return;
INVALID_CTX_REGISTER_LABEL:
	access_vm_ctx_for_throw(
	ctx_invalid_register_failed,*vm_context,
	sce_inst->ope1);
	return;
MEMORY_ERROR_PROCESS:
	access_vm_ctx_for_throw(
	ctx_memory_allocation_failed,*vm_context);
	return;
FUNCTION_DEFINE_LABEL:
	access_vm_ctx_for_throw(
		ctx_function_defined_failed,*vm_context,
		func_name
	);

}

static void nfrmov_sce_vm(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
	get_svr(vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
	get_svr(vm_context, sce_inst->ope2);
	if(!svr1){
		access_vm_ctx_for_throw(
		ctx_invalid_register_failed,*vm_context,
		sce_inst->ope1);
		return;
	}

	Sce_Virtual_Register * svrt = sce_resolve_register_type(svr2);
	if(!is_svr_type(svrt, E_Sce_Run_Function_Object_Value)){
		access_vm_ctx_for_throw(
		ctx_value_type_failed,*vm_context,
		run_value_type_str[svrt->sce_run_value.value_type]);
		return;
	}
	void * st_ = access_svr_ffvalue(*svrt)->rv.nvalue;
	void * lt_ = access_svr_ffvalue(*svrt)->lvalue;
	switch (access_svr_ffvalue(*svrt)->type){
	case E_Sce_Run_Name:
		st_ = access_svr_ffvalue(*svrt)->rv.nvalue;
		svr1->sce_run_value.value_type = E_Sce_Run_Name;
		access_svr_nvalue(*svr1) = st_;
		svr2->sce_run_value.value_type = E_Sce_Run_Function_Value;
		access_svr_lvalue(*svr2) = lt_;
		break;
	case E_Sce_Run_Obj_Value:
		break;
	case E_Sce_Run_Stack_Value:
		break;
	case E_Sce_Run_Array_Value:

		svr1->sce_run_value.value_type = E_Sce_Run_Array_Value;
		access_svr_lavalue(*svr1) = st_;
		svr2->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		access_svr_lvalue(*svr2) = lt_;
		break;
	case E_Sce_Run_String_Value:
		svr1->sce_run_value.value_type = E_Sce_Run_String_Value;
		access_svr_sssvalue(*svr1) = st_;
		svr2->sce_run_value.value_type = E_Sce_Run_Built_In_Function_Value;
		access_svr_lvalue(*svr2) = lt_;
		break;
	default:
		access_vm_ctx_for_throw(
		ctx_value_type_failed,*vm_context,
		run_value_type_str[svrt->sce_run_value.value_type]);
	}
}

#endif 