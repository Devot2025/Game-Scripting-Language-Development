#ifndef SCE_STRINGS_H_
#define SCE_STRINGS_H_
#include "sce_ctx_heap.h"
#include "sce_run_vm.h"
#include "sce_run_error_func.h"
#include "sce_built_in_functions.h"
#include "sce_run_vm_helper.h"
#include "sce_ctx_vm_error.h"

static inline sce_built_in_basic_define(len){
	exit(1);
	if (sce_len_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"len",
			argc,
			sce_len_argc_num
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs + 1;

	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);

	switch (svr1->sce_run_value.value_type){
	case E_Sce_Run_Null_Value:
	case E_Sce_Run_Virtual_Value:
	case E_Sce_Run_Bool_Value:
	case E_Sce_Run_Char_Value:
	case E_Sce_Run_Int_Value:
	case E_Sce_Run_Float_Value:
	case E_Sce_Run_Double_Value:
	case E_Sce_Run_Obj_Value:
	case E_Sce_Run_Mem_Value:
		/*
		GET_ERROR_STRING(
			dst_->error_str,
			"%s type is has not len",
			run_value_type_str[svr1->sce_run_value.value_type]
			);
			*/
		break;
	case E_Sce_Run_String_Value:
		set_register_int_value(
			*svrr,
			access_svr_ssvalue(*svr1).index__
		);
		break;
	default:
		assert(false);
	}
}

#define sce_spilt_argc_num 2
static inline sce_built_in_basic_define(spilt){
	if (sce_spilt_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"spilt",
			argc,
			sce_spilt_argc_num
		);
		
		return;
	}
	
	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
	
	Sce_Virtual_Register* svr2 = svr1 + 1;

	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;

	svr1 = sce_resolve_register_type(svr1);
	svr2 = sce_resolve_register_type(svr2);

	if(!is_svr_value_type(*svr2, E_Sce_Run_Int_Value)) goto TYPE_FALSE_LABEL;
	U8_String_Buffers u8_str;

	init_u8_string_buffers(&u8_str, access_svr_ivalue(*svr2));
	if(access_svr_ivalue(*svr2) > access_svr_ssvalue(*svr1).index__) goto RANGE_FALSE_LABEL;
	append_u8_byte_u8_string_basic(&u8_str, access_svr_ssvalue(*svr1).str__, access_svr_ivalue(*svr2));
	ctx_error_t i_ = new_sce_string_heap(svrr, heap_, &u8_str);
	if(i_ < 0) goto TYPE_FALSE_LABEL;
	
	return;
	TYPE_FALSE_LABEL:
	ctx_argc_type_failed(
		*dst_,
		dst_->vm_error_status.throw_reg_,
		heap_,
		(uint32_t)2,
		run_value_type_str[E_Sce_Run_Int_Value],
		run_value_type_str[svr2->sce_run_value.value_type]
	);
	return;
	RANGE_FALSE_LABEL:
	ctx_index_range_failed(*dst_, 
	dst_->vm_error_status.throw_reg_,
		heap_,run_value_type_str[E_Sce_Run_Array_Value], access_svr_ivalue(*svr2));
	return;
	ALLOC_FALSE_LABEL:
	ctx_memory_allocation_failed(*dst_, dst_->vm_error_status.throw_reg_,
		heap_);
}
#define to_serious_argc 1
sce_si_strap sce_built_in_basic_define(to_int) {
	if (to_serious_argc != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_int",
			argc,
			to_serious_argc
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
	if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_int",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;

	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	set_register_int_value(*svrr, to_int_u8_string_bufferr(&access_svr_ssvalue(*svr1)));
}
sce_si_strap sce_built_in_basic_define(to_float) {
	if (to_serious_argc != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_float",
			argc,
			to_serious_argc
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
	if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_float",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;

	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	double v_ = to_double_u8_string_bufferr(&access_svr_ssvalue(*svr1));
	if(is_sce_fvalue_inf((float)v_)){
		set_register_double_value(*svrr, v_);
	}
	else{
		set_register_float_value(*svrr, (float)v_);
	}
}

sce_si_strap sce_built_in_basic_define(to_double) {
	if (to_serious_argc != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_double",
			argc,
			to_serious_argc
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
	if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_double",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;

	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	double v_ = to_double_u8_string_bufferr(&access_svr_ssvalue(*svr1));
	set_register_double_value(*svrr, v_);
}

sce_si_strap sce_built_in_basic_define(to_bool) {
	if (to_serious_argc != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_bool",
			argc,
			to_serious_argc
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
	if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"to_bool",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;
	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	bool is_ = is_same_u8_string_buffers_str(&access_svr_ssvalue(*svr1), bool_true_string, sizeof(bool_true_string));
	bool res_ = false;
	if(is_) res_ = true;
	is_ = is_same_u8_string_buffers_str(&access_svr_ssvalue(*svr1), bool_true_string, sizeof(bool_true_string));
	if(is_) res_ = false;
	set_register_bool_value(*svrr, res_);
}


#define sce_string_upper_argc_num 1u
sce_si_strap sce_built_in_basic_define(upper) {
	if (sce_len_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"upper",
			argc,
			sce_len_argc_num
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
	if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"upper",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;

	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	upper_u8_string_bufferr(&access_svr_ssvalue(*svr1));
	*svrr = *svr1;
}

#define sce_string_lower_argc_num 1u
sce_si_strap sce_built_in_basic_define(lower) {
	if (sce_len_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"lower",
			argc,
			sce_len_argc_num
		);
		return;
	}
	Sce_Virtual_Register* tmp_svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svr1 = sce_resolve_register_type(tmp_svr1);
		if (!(is_svr_type(svr1, E_Sce_Run_String_Value))) {
		ctx_class_module_support_failed(
			*dst_,
			dst_->vm_error_status.throw_reg_,
			heap_,
			"lower",
			run_value_type_str[svr1->sce_run_value.value_type]
		);
		return;
	}
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN ;
	lower_u8_string_bufferr(&access_svr_ssvalue(*svr1));
	
	*svrr = *svr1;
}

static Sce_Built_In_Label str_class_built_in_address[] = {
	{.label_address = sce_upper, .label_name = "upper"},
	{.label_address = sce_lower, .label_name = "lower"},
	{.label_address = sce_spilt, .label_name = "spilt"},
	{.label_address = sce_to_int, .label_name = "to_int"},
	{.label_address = sce_to_float, .label_name = "to_float"},
	{.label_address = sce_to_double, .label_name = "to_double"},
	{.label_address = sce_to_bool, .label_name = "to_bool"},
};

static Sce_Built_In_Label_Table str_class_built_in_table = {
	.label_ = str_class_built_in_address,
	.size_ = sizeof(str_class_built_in_address) / sizeof(Sce_Built_In_Label)
};
static Sce_Built_In_Label built_in_address[] = {
	{.label_address = sce_len, .label_name = "len"},
};

#endif
