#ifndef SCE_OPERATOR_PROCESS_H_
#define SCE_OPERATOR_PROCESS_H_
#include "sce_run_vm_helper.h"
#include "sce_run_error_func.h"
#include "sce_vector_operator_helper.h"


#define SCE_OPERATOR_STRENGTH 0
#define SCE_OPERATOR_STRING 1
#define SCE_OPERATOR_ERROR 2
#define SCE_OPERATOR_REFERENCE_ERROR 3
#define SCE_OPERATOR_VECTOR 4
#define SCE_OPERATOR_CONST_TYPE 4
#define SCE_OPERATOR_OVERRIDE 5
#define sce_operator_value(a_, b_, ope_) a_ ope_ b_

#define sce_value_is_zero(value_) value_ == 0
#define is_cxt_type_object(type_) type_ >= E_Sce_Run_Obj_Value
static inline sce_vm_ope_min_t get_opeartor_process(Sce_Virtual_Memory * mem1) {
	if (is_svr_value_type(*mem1, E_Sce_Run_String_Value)) return SCE_OPERATOR_STRING;
	if (is_svr_value_type(*mem1, E_Sce_Run_Const_Member_Value)) return SCE_OPERATOR_CONST_TYPE;
	if (is_svr_value_type(*mem1, E_Sce_Run_Mem_Value)) return SCE_OPERATOR_REFERENCE_ERROR;
	if (is_svr_value_type(*mem1, E_Sce_Run_Vector3_Value)) return SCE_OPERATOR_VECTOR;
	if (is_svr_value_type(*mem1, E_Sce_Run_Vector2_Value)) return SCE_OPERATOR_VECTOR;
	if (is_svr_value_type(*mem1, E_Sce_Run_Name)) return SCE_OPERATOR_OVERRIDE;
	if (is_svr_value_type(*mem1, E_Sce_Run_Null_Value)) return SCE_OPERATOR_ERROR;
	if (is_cxt_type_object(mem1->sce_run_value.value_type)) return SCE_OPERATOR_ERROR;
	return SCE_OPERATOR_STRENGTH;
}




























































































static inline bool add_svr_left_string(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2) {
	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		append_u8_byte_u8_string_basic(
			&access_svr_ssvalue(*mem1),
			access_svr_bvalue(*mem2) ? bool_true_string : bool_false_string,
			access_svr_bvalue(*mem2)  ? sizeof(bool_true_string) : sizeof(bool_false_string)

		);
		break;
	case E_Sce_Run_Virtual_Value:
		append_u8_byte_u8_string_basic(
			&access_svr_ssvalue(*mem1),
			 virtual_string, sizeof(virtual_string)
		);
		break;
	case E_Sce_Run_Char_Value:
		append_u8_byte_u8_string_buffer(
			&access_svr_ssvalue(*mem1),

			access_svr_cvalue(*mem2) 
		);
		break;
	case E_Sce_Run_Int_Value:
		to_d64_u8strbuf(
			&access_svr_ssvalue(*mem1),
			
			access_svr_ivalue(*mem2) 

		);
		break;
	case E_Sce_Run_Float_Value:
		to_float_u8strbuf(
			&access_svr_ssvalue(*mem1),

			access_svr_fvalue(*mem2) 

		);
		break;
	case E_Sce_Run_Double_Value:
		to_double_u8strbuf(
			&access_svr_ssvalue(*mem1),

			access_svr_dvalue(*mem2) 

		);
		break;
	case E_Sce_Run_String_Value:
		append_u8_string_buffer_u8_string_buffer(
			&access_svr_ssvalue(*mem1),

			&access_svr_ssvalue(*mem2)
		);
		break;
	default:
		ctx_added_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}
static bool add_svr_right_string(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2, Sce_Label_Context_Heap_Table ** heap_, size_t *size_) {
	Sce_Strings* new_ = smart_malloc(Sce_Strings, 1);
	if (!new_) {
		ctx_memory_allocation_failed(
			*error_status
		);
		return false;

	}
	setting_object_gc_status(new_->object_status);
	init_u8_string_buffers(&new_->string_object, 20);
	if(!set_new_heap_memory_table(heap_, size_, new_, E_Sce_Run_String_Value)){
		delete_u8_string_buffers(&new_->string_object);
		s_free(new_);
		return false;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		append_u8_byte_u8_string_basic(&new_->string_object, access_svr_bvalue(*mem1) ? bool_true_string : bool_false_string, access_svr_bvalue(*mem1) ? sizeof(bool_true_string) : sizeof(bool_false_string));
		break;
	case E_Sce_Run_Virtual_Value:
		append_u8_byte_u8_string_basic(&new_->string_object, virtual_string, sizeof(virtual_string));
		break;
	case E_Sce_Run_Char_Value:
		append_u8_byte_u8_string_buffer(&new_->string_object, access_svr_cvalue(*mem1));

		break;
	case E_Sce_Run_Int_Value:
		to_d64_u8strbuf(
			&new_->string_object,
			access_svr_ivalue(*mem1)
		);
		break;
	case E_Sce_Run_Float_Value:
		to_float_u8strbuf(
			&new_->string_object,
			access_svr_fvalue(*mem1)
		);
		break;
	case E_Sce_Run_Double_Value:
		to_double_u8strbuf(
			&new_->string_object,
			access_svr_dvalue(*mem1)

		);
		break;
		case E_Sce_Run_String_Value:
		append_u8_string_buffer_u8_string_buffer(
			&access_svr_ssvalue(*mem1),
			&access_svr_ssvalue(*mem2)
		);
		break;
	default:
		delete_u8_string_buffers(&new_->string_object);
		s_free(new_);
		ctx_added_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	append_u8_string_buffer_u8_string_buffer(&new_->string_object, &access_svr_ssvalue(*mem2));
	set_register_string_value(*mem1, new_);
	return true;
}
static bool add_svr_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {

	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type){
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), +);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_bvalue(*mem2)), +);
			break;
		case E_Sce_Run_Char_Value: 
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_cvalue(*mem2)), +);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_bvalue(*mem2)), +);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_bvalue(*mem2), +));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_cvalue(*mem2)), +);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_cvalue(*mem2), +));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_ivalue(*mem2)), +);

			if (is_sce_fvalue_inf(x_)) 	{
				
				set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_ivalue(*mem2), +));
			}
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_bvalue(*mem2)), +);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_cvalue(*mem2)), +);
			break;
		case E_Sce_Run_Int_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_ivalue(*mem2)), +);
			break;
		case E_Sce_Run_Float_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_fvalue(*mem2)), +);
			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;

		break;
	default:
		ctx_added_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}


static bool sub_svr_right_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), -);
			break;
		default:

			assert(false);
			exit(1);
		}
		
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_bvalue(*mem2)), -);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_cvalue(*mem2)), -);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_bvalue(*mem2)), -);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_bvalue(*mem2), -));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_cvalue(*mem2)), -);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_cvalue(*mem2), -));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:

			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_ivalue(*mem2)), -);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_ivalue(*mem2), -));
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_bvalue(*mem2)), -);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_cvalue(*mem2)), -);
			break;
		case E_Sce_Run_Int_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_ivalue(*mem2)), -);
			break;
		case E_Sce_Run_Float_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_fvalue(*mem2)), -);
			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;
		break;
	default:
		ctx_subtracted_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}



static bool sub_svr_left_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem2)), cast_register_ivalue(access_svr_bvalue(*mem1)), -);
			memr->sce_run_value.value_type = E_Sce_Run_Int_Value;
			break;
		default:

			assert(false);
			exit(1);
		}
		
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem2)), access_svr_ivalue(*mem1), -);
			memr->sce_run_value.value_type = E_Sce_Run_Int_Value;

			break;
		case E_Sce_Run_Char_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem2)), access_svr_ivalue(*mem1), -);
			memr->sce_run_value.value_type = E_Sce_Run_Int_Value;
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			x_ = svrs_calc( cast_register_fvalue(access_svr_bvalue(*mem2)), access_svr_fvalue(*mem1),-);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(access_svr_bvalue(*mem2), cast_register_dvalue(access_svr_fvalue(*mem1)), -));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			x_ = svrs_calc(cast_register_fvalue(access_svr_cvalue(*mem2)), access_svr_fvalue(*mem1), -);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_cvalue(*mem2)), access_svr_fvalue(*mem1), -));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_ivalue(*mem2)), -);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(access_svr_ivalue(*mem2), cast_register_dvalue(access_svr_fvalue(*mem1)), -));
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_bvalue(*mem2)), access_svr_dvalue(*mem1), -);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_cvalue(*mem2)), access_svr_dvalue(*mem1), -);
			break;
		case E_Sce_Run_Int_Value:
			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_ivalue(*mem2)), access_svr_dvalue(*mem1), -);
			break;
		case E_Sce_Run_Float_Value:
			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem2)), access_svr_dvalue(*mem1), -);
			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;

		break;
	default:
		ctx_subtracted_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}

static bool mul_svr_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {

	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), *);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_bvalue(*mem2)), *);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_cvalue(*mem2)), *);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_bvalue(*mem2)), *);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_bvalue(*mem2), *));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_cvalue(*mem2)), *);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_cvalue(*mem2), *));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:
			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_ivalue(*mem2)), *);

			if (is_sce_fvalue_inf(x_)) 	{
				set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_ivalue(*mem2), *));
			}
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_bvalue(*mem2)), *);
			break;
		case E_Sce_Run_Char_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_cvalue(*mem2)), *);
			break;
		case E_Sce_Run_Int_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_ivalue(*mem2)), *);
			break;
		case E_Sce_Run_Float_Value:
			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_fvalue(*mem2)), *);
			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;

		break;
	default:
		ctx_multiplied_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}



static bool div_svr_right_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), /);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_bvalue(*mem2)), /);
			break;

		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_cvalue(*mem2)), /);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_fvalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_bvalue(*mem2)), /);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_bvalue(*mem2), /));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(cast_register_fvalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_cvalue(*mem2)), /);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_cvalue(*mem2), /));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:
			if (sce_value_is_zero(cast_register_fvalue(access_svr_ivalue(*mem2)))) goto Zero_Error;

			x_ = svrs_calc(access_svr_fvalue(*mem1), cast_register_fvalue(access_svr_ivalue(*mem2)), /);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_ivalue(*mem2), /));
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_dvalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_bvalue(*mem2)), /);
			break;
		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(cast_register_dvalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_cvalue(*mem2)), /);
			break;
		case E_Sce_Run_Int_Value:
			if (sce_value_is_zero(cast_register_dvalue(access_svr_ivalue(*mem2)))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_ivalue(*mem2)), /);
			break;
		case E_Sce_Run_Float_Value:
			if (sce_value_is_zero(cast_register_dvalue(access_svr_fvalue(*mem2)))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(access_svr_dvalue(*mem1), cast_register_dvalue(access_svr_fvalue(*mem2)), /);
			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;

		break;
	default:
		ctx_divided_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:

	ctx_divided_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}


static bool div_svr_left_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem1)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem2)), cast_register_ivalue(access_svr_cvalue(*mem1)),  /);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(access_svr_ivalue(*mem1))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem2)), access_svr_ivalue(*mem1), /);
			break;

		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(access_svr_ivalue(*mem1))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem2)), access_svr_ivalue(*mem1), /);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = 0.0f;
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(access_svr_fvalue(*mem1))) goto Zero_Error;

			x_ = svrs_calc(cast_register_fvalue(access_svr_bvalue(*mem2)), access_svr_fvalue(*mem1), /);
			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(access_svr_bvalue(*mem2), cast_register_dvalue(access_svr_fvalue(*mem1)), /));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(access_svr_fvalue(*mem1))) goto Zero_Error;

			x_ = svrs_calc(cast_register_fvalue(access_svr_cvalue(*mem2)), access_svr_fvalue(*mem1), /);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(access_svr_cvalue(*mem2), cast_register_dvalue(access_svr_fvalue(*mem1)), /));
			else set_register_float_value(*memr, x_);
			break;
		case E_Sce_Run_Int_Value:
			if (sce_value_is_zero(access_svr_fvalue(*mem1))) goto Zero_Error;

			x_ = svrs_calc(cast_register_fvalue(access_svr_ivalue(*mem2)), access_svr_fvalue(*mem1), /);

			if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*memr, svrs_calc(access_svr_ivalue(*mem2), cast_register_dvalue(access_svr_fvalue(*mem1)), /));
			else set_register_float_value(*memr, x_);
			break;
		default:

			assert(false);
			exit(1);
		}
		break;

	}
	case E_Sce_Run_Double_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(access_svr_dvalue(*mem1))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_bvalue(*mem2)), access_svr_dvalue(*mem1), /);
			break;
		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(access_svr_dvalue(*mem1))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_cvalue(*mem2)), access_svr_dvalue(*mem1), /);
			break;
		case E_Sce_Run_Int_Value:
			if (sce_value_is_zero(access_svr_dvalue(*mem1))) goto Zero_Error;

			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_ivalue(*mem2)), access_svr_dvalue(*mem1), /);
			break;
		case E_Sce_Run_Float_Value:
			if (sce_value_is_zero(access_svr_dvalue(*mem1))) goto Zero_Error;
			access_svr_dvalue(*memr) = svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem2)), access_svr_dvalue(*mem1),  /);

			break;
		default:
			assert(false);
			exit(1);
		}
		memr->sce_run_value.value_type = E_Sce_Run_Double_Value;

		break;
	default:
		ctx_divided_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:

	ctx_divided_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}

static bool mod_svr_right_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), % );
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_bvalue(*mem2)), % );
			break;

		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(access_svr_ivalue(*mem1), cast_register_ivalue(access_svr_cvalue(*mem2)), % );
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	default:
		ctx_modulo_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:

	ctx_modulo_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}

static bool mod_svr_left_strength_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* memr, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2){
	
	if (is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) {
		*memr = *mem1;
		return true;
	}
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (mem2->sce_run_value.value_type) {
		default:
			assert(false);
			exit(1);
		}
	case E_Sce_Run_Char_Value: {
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem1)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem2)), cast_register_ivalue(access_svr_cvalue(*mem1)),  % );
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	}
	case E_Sce_Run_Int_Value:
		switch (mem2->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_ivalue(*mem1)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem2)), access_svr_ivalue(*mem1), % );
			break;

		case E_Sce_Run_Char_Value:
			if (sce_value_is_zero(cast_register_ivalue(access_svr_ivalue(*mem1)))) goto Zero_Error;

			access_svr_ivalue(*memr) = svrs_calc(cast_register_ivalue(access_svr_cvalue(*mem2)), access_svr_ivalue(*mem1), % );
			break;
		default:

			assert(false);
			exit(1);
		}
		break;
	default:
		ctx_modulo_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:

	ctx_modulo_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}
static bool add_svr_same_type_num_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2, Sce_Label_Context_Heap_Table **heap_, size_t *size_) {

	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		access_svr_ivalue(*mem1) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), + );
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Char_Value: {
		uint8_t c_ = access_svr_cvalue(*mem2);
		access_svr_sssvalue(*mem1) = smart_malloc(Sce_Strings, 1);
		if (!access_svr_sssvalue(*mem1)) {
			ctx_memory_allocation_failed(
				*error_status
			);
			error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
			return false;
		}
		if(!set_new_heap_memory_table(heap_, size_, access_svr_sssvalue(*mem1), E_Sce_Run_String_Value)){
			delete_u8_string_buffers(&access_svr_ssvalue(*mem1));
			s_free(access_svr_sssvalue(*mem1));
		}
		setting_object_gc_status(access_svr_sssvalue(*mem1)->object_status);
		
		append_u8_byte_u8_string_buffer(&access_svr_ssvalue(*mem1), c_);
		append_u8_byte_u8_string_buffer(&access_svr_ssvalue(*mem1), access_svr_cvalue(*mem2));
		mem1->sce_run_value.value_type = E_Sce_Run_String_Value;
		break;
	}
	case E_Sce_Run_Int_Value:

		svrs_calc(access_svr_ivalue(*mem1), access_svr_ivalue(*mem2), +=);
		break;
	case E_Sce_Run_Float_Value: {
		
		float x_ = svrs_calc(access_svr_fvalue(*mem1), access_svr_fvalue(*mem2), +);
		float s_ = access_svr_fvalue(*mem1);
		float s1_ = access_svr_fvalue(*mem2);

		if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*mem1, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_fvalue(*mem2), +));
		else set_register_float_value(*mem1, x_);
		break;
	}
	case E_Sce_Run_Double_Value:
		
		svrs_calc(access_svr_dvalue(*mem1), access_svr_dvalue(*mem2), +=);
		break;
	default:
		ctx_added_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}

static bool sub_svr_same_type_num_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {

	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Bool_Value:
		access_svr_ivalue(*mem1) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), -);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	case E_Sce_Run_Char_Value: {
		access_svr_ivalue(*mem1) = svrs_calc(
			cast_register_ivalue(access_svr_cvalue(*mem1)),
			cast_register_ivalue(access_svr_cvalue(*mem2)),
			-
			);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	}
	case E_Sce_Run_Int_Value:

		svrs_calc(access_svr_ivalue(*mem1), access_svr_ivalue(*mem2), -=);
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = svrs_calc(access_svr_fvalue(*mem1), access_svr_fvalue(*mem2), -);
		if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*mem1, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_fvalue(*mem2), -));
		else set_register_float_value(*mem1, x_);
		break;
	}
	case E_Sce_Run_Double_Value:

		svrs_calc(access_svr_dvalue(*mem1), access_svr_dvalue(*mem2), -=);
		break;
	default:
		ctx_subtracted_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
}

static bool mul_svr_same_type_num_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Bool_Value:
		access_svr_ivalue(*mem1) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), *);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	case E_Sce_Run_Char_Value: {
		access_svr_ivalue(*mem1) = svrs_calc(
			cast_register_ivalue(access_svr_cvalue(*mem1)),
			cast_register_ivalue(access_svr_cvalue(*mem2)),
			*
		);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	}
	case E_Sce_Run_Int_Value:

		svrs_calc(access_svr_ivalue(*mem1), access_svr_ivalue(*mem2), *=);
		break;
	case E_Sce_Run_Float_Value: {
		float x_ = svrs_calc(access_svr_fvalue(*mem1), access_svr_fvalue(*mem2), *);
		if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*mem1, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_fvalue(*mem2), *));
		else set_register_float_value(*mem1, x_);
		break;
	}
	case E_Sce_Run_Double_Value:

		svrs_calc(access_svr_dvalue(*mem1), access_svr_dvalue(*mem2), *=);
		break;
	default:
		ctx_multiplied_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	
	return true;
}
static bool div_svr_same_type_num_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {
	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Bool_Value:
		if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;
		access_svr_ivalue(*mem1) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), /);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	case E_Sce_Run_Char_Value: {
		if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

		access_svr_ivalue(*mem1) = svrs_calc(
			cast_register_ivalue(access_svr_cvalue(*mem1)),
			cast_register_ivalue(access_svr_cvalue(*mem2)),
			/
		);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	}
	case E_Sce_Run_Int_Value:
		if (sce_value_is_zero(access_svr_ivalue(*mem2))) goto Zero_Error;
		svrs_calc(access_svr_ivalue(*mem1), access_svr_ivalue(*mem2), /=);
		break;
	case E_Sce_Run_Float_Value: {
		if (sce_value_is_zero(access_svr_fvalue(*mem2))) goto Zero_Error;

		float x_ = svrs_calc(access_svr_fvalue(*mem1), access_svr_fvalue(*mem2), /);
		if (is_sce_fvalue_inf(x_)) 	set_register_double_value(*mem1, svrs_calc(cast_register_dvalue(access_svr_fvalue(*mem1)), access_svr_fvalue(*mem2), /));
		else set_register_float_value(*mem1, x_);
		break;
	}
	case E_Sce_Run_Double_Value:
		if (sce_value_is_zero(access_svr_dvalue(*mem2))) goto Zero_Error;
		svrs_calc(access_svr_dvalue(*mem1), access_svr_dvalue(*mem2), /=);
		break;
	default:
		ctx_divided_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:
	ctx_divided_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}

static bool mod_svr_same_type_num_value(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Memory* mem2) {

	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Bool_Value:
		if (sce_value_is_zero(cast_register_ivalue(access_svr_bvalue(*mem2)))) goto Zero_Error;
		access_svr_ivalue(*mem1) = svrs_calc(cast_register_ivalue(access_svr_bvalue(*mem1)), cast_register_ivalue(access_svr_bvalue(*mem2)), % );
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	case E_Sce_Run_Char_Value: {
		if (sce_value_is_zero(cast_register_ivalue(access_svr_cvalue(*mem2)))) goto Zero_Error;

		access_svr_ivalue(*mem1) = svrs_calc(
			cast_register_ivalue(access_svr_cvalue(*mem1)),
			cast_register_ivalue(access_svr_cvalue(*mem2)),
			%
		);
		access_svr_value(*mem1).value_type = E_Sce_Run_Int_Value;
		break;
	}
	case E_Sce_Run_Int_Value:
		if (sce_value_is_zero(access_svr_ivalue(*mem2))) goto Zero_Error;
		svrs_calc(access_svr_ivalue(*mem1), access_svr_ivalue(*mem2), %=);
		break;

	default:
		ctx_modulo_together_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return false;
	}
	return true;
Zero_Error:
	ctx_modulo_zero_failed(
		*error_status
	);
	if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
	return false;
}
static Sce_Binary_Machine_Instructions * search_svr_operator_override(Sce_Override_Operator_Label_Table * lt_, uint32_t i_){
	while(lt_){
		if(lt_->ope_ == i_) return lt_->label_address_;
	}
	return NULL;
}
#include "sce_ctx_setter_symbols.h"

static void add_svr_operator_override(Sce_Run_VM_Context* ctx_, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2, Sce_Binary_Machine_Instructions ** inst_) {
	if(mem1->sce_run_value.value_type == E_Sce_Run_Name){
		
		size_t ope1 = (*inst_)->ope1 - 1;
		if(ope1){
			
		}
		ctx_->label_context_->label_address_ = *inst_;
		Sce_VM_Symbol_Table * sy_ = access_svr_nvalue(*mem1);
		Sce_Binary_Machine_Instructions * inst = search_svr_operator_override(sy_->ope_label_table_, SCE_ADD_OPERATOR_OVERRIDE);
		size_t sp_ = *inst_;
		if(!inst){
			test_foo_failed(
				ctx_->vm_error_status
			);
			return;
		}
		Sce_Binary_Machine_Instructions* vm_ = set_new_label_vm_context_table(&ctx_->label_context_, inst);
		Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(ctx_->c_heap.h_table_, ctx_->c_heap.size_);
		if(!h_){
			ctx_memory_allocation_failed(ctx_->vm_error_status);
			return;
		}
		ctx_->c_heap.h_table_ = h_;
		ctx_->c_heap.size_++;
		*inst_ = vm_;
		ctx_->sce_stack_.stack_point_ = ctx_->sce_stack_.stack_size_;
		ctx_->label_context_->stack_point = ctx_->sce_stack_.stack_point_;
		ctx_->label_context_->stack_point_ = ctx_->sce_stack_.stack_point_;
	}
	else assert(false);
}
void add_svr_values(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2, Sce_Label_Context_Heap_Table ** heap_, size_t * size_) {
	Sce_Virtual_Memory* tmp_mem2 = mem2;
	mem1 = sce_resolve_register_type(mem1);
	mem2 = sce_resolve_register_type(mem2);
	sce_resolve_builtin_register_type(mem1);
	sce_resolve_builtin_register_type(mem2);
	sce_vm_ope_min_t l_ = get_opeartor_process(mem1);
	if (l_ == SCE_OPERATOR_ERROR) {
		ctx_addition_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	sce_vm_ope_min_t r_ = get_opeartor_process(mem2);
	if (l_ == SCE_OPERATOR_REFERENCE_ERROR || r_ == SCE_OPERATOR_REFERENCE_ERROR) {
		ctx_addition_using_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if (r_ == SCE_OPERATOR_ERROR) {
		ctx_addition_using_failed(
			*error_status,
			run_value_type_str[mem2->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if(l_ == SCE_OPERATOR_VECTOR){
		if (!add_svr_left_vector3(error_status, mem1, mem2)) return;
		Sce_Vector3* vec =
        &access_svr_v3value(*mem1)->vec3;
		/*
    	printf("Vector3(%f, %f, %f)\n",
        	vec->x,
        	vec->y,
        	vec->z
    	);
		*/
	} 
	else if(r_ == SCE_OPERATOR_VECTOR){
		if(!add_svr_right_vector3(error_status, mem1, mem2, heap_, size_)) return;
	}
	else if (l_ == SCE_OPERATOR_STRING) {
		if (!add_svr_left_string(error_status, mem1, mem2)) return;
	}
	else if (r_ == SCE_OPERATOR_STRING) {
		if(!add_svr_right_string(error_status, mem1, mem2, heap_, size_)) return;
	}
	else if (l_ == SCE_OPERATOR_STRENGTH && r_ == SCE_OPERATOR_STRENGTH) {
		l_ = cmp_value_type(mem1, mem2);
		switch (l_){
		case 0:
			if (!add_svr_same_type_num_value(error_status, mem1, mem2, heap_, size_)) return;
			break;
		case 1:

			if (!add_svr_strength_value(error_status, mem1, mem1, mem2))return;
			break;
		case 2:

			if(!add_svr_strength_value(error_status, mem1, mem2, mem1))return;
			break;
		default:
			break;
		}
	}
	else {
		assert(false);
	}
	
}

void sub_svr_values(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2, Sce_Label_Context_Heap_Table ** heap_, size_t * size_) {
	Sce_Virtual_Memory* tmp_mem2 = mem2;
	
	mem1 = sce_resolve_register_type(mem1);
	mem2 = sce_resolve_register_type(mem2);
	sce_resolve_builtin_register_type(mem1);
	sce_resolve_builtin_register_type(mem2);
	sce_vm_ope_min_t l_ = get_opeartor_process(mem1);
	sce_vm_ope_min_t r_ = get_opeartor_process(mem2);
	if (l_ == SCE_OPERATOR_STRING || r_ == SCE_OPERATOR_STRING || l_ == SCE_OPERATOR_ERROR || r_ == SCE_OPERATOR_ERROR) {
		ctx_subtraction_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if (l_ == SCE_OPERATOR_REFERENCE_ERROR || r_ == SCE_OPERATOR_REFERENCE_ERROR) {
		ctx_subtraction_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if(l_ == SCE_OPERATOR_VECTOR){
		sub_svr_left_vector3(error_status, mem1, mem2);
	}
	else if(r_ == SCE_OPERATOR_VECTOR){
		sub_svr_right_vector3(error_status, mem1, mem2, heap_, size_);
		//printf("%f %f %f", 
		//mem1->sce_run_value.v3value->vec3.x,
		//mem1->sce_run_value.v3value->vec3.y,
		//mem1->sce_run_value.v3value->vec3.z
		//);
	}
	else if (l_ == SCE_OPERATOR_STRENGTH && r_ == SCE_OPERATOR_STRENGTH) {
		l_ = cmp_value_type(mem1, mem2);
		switch (l_) {
		case 0:
			if (!sub_svr_same_type_num_value(error_status, mem1, mem2)) return;
			break;
		case 1:
			if (!sub_svr_right_strength_value(error_status, mem1, mem1, mem2))return;
			break;
		case 2:
			if (!sub_svr_left_strength_value(error_status, mem1, mem2, mem1))return;
			break;
		default:
			break;
		}

	}
	else {
		assert(false);
	}
	
}

void mul_svr_values(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2, Sce_Label_Context_Heap_Table ** heap_, size_t * size_) {
	
	Sce_Virtual_Memory* tmp_mem2 = mem2;
	mem1 = sce_resolve_register_type(mem1);
	mem2 = sce_resolve_register_type(mem2);
	sce_resolve_builtin_register_type(mem1);
	sce_resolve_builtin_register_type(mem2);
	
	sce_vm_ope_min_t l_ = get_opeartor_process(mem1);
	sce_vm_ope_min_t r_ = get_opeartor_process(mem2);
	
	if (l_ == SCE_OPERATOR_STRING || r_ == SCE_OPERATOR_STRING || l_ == SCE_OPERATOR_ERROR || r_ == SCE_OPERATOR_ERROR) {
		ctx_multiplication_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if (l_ == SCE_OPERATOR_REFERENCE_ERROR || r_ == SCE_OPERATOR_REFERENCE_ERROR) {
		ctx_multiplication_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if(l_ == SCE_OPERATOR_VECTOR){
		mul_svr_left_vector3(error_status, mem1, mem2);
	}
	else if(r_ == SCE_OPERATOR_VECTOR){
		mul_svr_right_vector3(error_status, mem1, mem2, heap_, size_);
	}
	else if (l_ == SCE_OPERATOR_STRENGTH && r_ == SCE_OPERATOR_STRENGTH) {
		l_ = cmp_value_type(mem1, mem2);
		switch (l_) {
		case 0:
			if (!mul_svr_same_type_num_value(error_status, mem1, mem2)) return;
			break;
		case 1:
			if (!mul_svr_strength_value(error_status, mem1, mem1, mem2))return;
			break;
		case 2:
			if (!mul_svr_strength_value(error_status, mem1, mem2, mem1))return;
			break;
		default:
			break;
		}

	}
	else {
		assert(false);
	}
	
}

void div_svr_values(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2, Sce_Label_Context_Heap_Table ** heap_, size_t * size_) {
	Sce_Virtual_Memory* tmp_mem2 = mem2;
	mem1 = sce_resolve_register_type(mem1);
	mem2 = sce_resolve_register_type(mem2);
	sce_resolve_builtin_register_type(mem1);
	sce_resolve_builtin_register_type(mem2);
	sce_vm_ope_min_t l_ = get_opeartor_process(mem1);
	sce_vm_ope_min_t r_ = get_opeartor_process(mem2);
	
	if (l_ == SCE_OPERATOR_STRING || r_ == SCE_OPERATOR_STRING || l_ == SCE_OPERATOR_ERROR || r_ == SCE_OPERATOR_ERROR) {
		ctx_division_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if (l_ == SCE_OPERATOR_REFERENCE_ERROR || r_ == SCE_OPERATOR_REFERENCE_ERROR) {
		ctx_division_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		if (!error_status->error_str) error_status->error_vm_fallback_code = SCE_VM_FALLBACK_CODE;
		return;
	}
	if(l_ == SCE_OPERATOR_VECTOR){
		div_svr_left_vector3(error_status, mem1, mem2);
	}
	else if(r_ == SCE_OPERATOR_VECTOR){
		div_svr_right_vector3(error_status, mem1, mem2, heap_, size_);
	}
	else if (l_ == SCE_OPERATOR_STRENGTH && r_ == SCE_OPERATOR_STRENGTH) {
		
		l_ = cmp_value_type(mem1, mem2);
		switch (l_) {
		case 0:

			if (!div_svr_same_type_num_value(error_status, mem1, mem2)) return;
			break;
		case 1:

			if (!div_svr_right_strength_value(error_status, mem1, mem1, mem2))return;
			break;
		case 2:

			if (!div_svr_left_strength_value(error_status, mem1, mem2, mem1))return;
			break;
		default:
			break;
		}

	}
	else {
		assert(false);
	}
	
}

void mod_svr_values(Sce_Run_VM_Error_Status* error_status, Sce_Virtual_Memory* mem1, Sce_Virtual_Register* mem2) {
	Sce_Virtual_Memory* tmp_mem2 = mem2;
	mem1 = sce_resolve_register_type(mem1);
	mem2 = sce_resolve_register_type(mem2);
	sce_resolve_builtin_register_type(mem1);
	sce_resolve_builtin_register_type(mem2);
	sce_vm_ope_min_t l_ = get_opeartor_process(mem1);
	sce_vm_ope_min_t r_ = get_opeartor_process(mem2);
	if (l_ == SCE_OPERATOR_STRING || r_ == SCE_OPERATOR_STRING || l_ == SCE_OPERATOR_ERROR || r_ == SCE_OPERATOR_ERROR) {
		ctx_modulo_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		return;
	}

	if (l_ == SCE_OPERATOR_REFERENCE_ERROR || r_ == SCE_OPERATOR_REFERENCE_ERROR) {
		ctx_modulo_using_failed(
			*error_status,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		return;
	}
	if (
		is_svr_value_type(*mem1, E_Sce_Run_Float_Value) || is_svr_value_type(*mem1, E_Sce_Run_Double_Value) ||
		is_svr_value_type(*mem2, E_Sce_Run_Double_Value) || is_svr_value_type(*mem2, E_Sce_Run_Float_Value)) {

		ctx_modulo_integer_failed(
			*error_status
		);
		return;

	}
	else{
		l_ = cmp_value_type(mem1, mem2);
		switch (l_) {
		case 0:
			if (!mod_svr_same_type_num_value(error_status, mem1, mem2)) return;
			break;
		case 1:
			if (!mod_svr_right_strength_value(error_status, mem1, mem1, mem2))return;
			break;
		case 2:
			if (!mod_svr_left_strength_value(error_status, mem1, mem2, mem1))return;
			break;
		default:
			assert(false);
			break;
		}
	}
}
static void div_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	div_svr_values(
		&sce_vm_context->vm_error_status,
		svr1, svr2,
		&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_

	);

}

static void mul_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	mul_svr_values(
		&sce_vm_context->vm_error_status,
		svr1, svr2,
		&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_

	);

}
static void add_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	add_svr_values(
		&sce_vm_context->vm_error_status,
		svr1, svr2,
		&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_
	);

}

static void sub_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	sub_svr_values(
		&sce_vm_context->vm_error_status,
		svr1, svr2,
		&access_vm_ctx_label_heap_(*sce_vm_context), &access_vm_ctx_label_heaps_(*sce_vm_context).size_
	);

}

static void mod_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svr1 =
		get_svr(sce_vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(sce_vm_context, sce_inst->ope2);
	mod_svr_values(
		&sce_vm_context->vm_error_status,
		svr1, svr2
	);

}

#endif