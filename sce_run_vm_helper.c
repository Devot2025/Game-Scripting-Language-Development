#include "sce_run_vm_helper.h"
int is_calc_value_sce_memory(Sce_Virtual_Memory* svr1) {
	switch (svr1->sce_run_value.value_type){
	case E_Sce_Run_Null_Value:
		return IS_ERROR_CALC_VALUE;
	case E_Sce_Run_Virtual_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_Bool_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_Char_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_Int_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_Float_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_Double_Value:
		return IS_CALC_VALUE;
	case E_Sce_Run_String_Value:
		return IS_STRING_CALC_VALUE;
	case E_Sce_Run_Obj_Value:
		return IS_OBJECT_CALC_VALUE;
	case E_Sce_Run_Mem_Value:
		return IS_ERROR_CALC_VALUE;
	default:
		return IS_ERROR_CALC_VALUE;
		assert(false);
	}
	return false;
}

void sce_cast_to_bool(bool * dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		/*ALL VALUE SLIP TYPE.*/
		*dst_ = 0;
		break;
		case E_Sce_Run_Bool_Value:
		*dst_ = access_svr_bvalue(*mem);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ = (bool)access_svr_cvalue(*mem);
		break;
		case E_Sce_Run_Int_Value:
		
		*dst_ = (bool)access_svr_ivalue(*mem);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ = (bool)access_svr_fvalue(*mem);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ = (bool)access_svr_dvalue(*mem);
		break;
		case E_Sce_Run_String_Value:
		*dst_ = (bool)access_svr_ssvalue(*mem).str__[0];
		break;
	default:
		*res_ = BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
		return;
	}
	*res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
}
void sce_cast_to_char(uint8_t *dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		*dst_ = 0;
		break;
		case E_Sce_Run_Bool_Value:
		*dst_ = (uint8_t)access_svr_bvalue(*mem);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ = access_svr_cvalue(*mem);
		break;
		case E_Sce_Run_Int_Value:
		
		*dst_ = (uint8_t)access_svr_ivalue(*mem);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ = (uint8_t)access_svr_fvalue(*mem);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ = (uint8_t)access_svr_dvalue(*mem);
		break;
		case E_Sce_Run_String_Value:
		*dst_ = (uint8_t)access_svr_ssvalue(*mem).str__[0];
		break;
	default:
		*res_ = BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
		return;
	}
	*res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
}
void sce_cast_to_int(int64_t* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		*dst_ = 0;
		break;
		case E_Sce_Run_Bool_Value:
		*dst_ = (int64_t)access_svr_bvalue(*mem);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ = (int64_t)access_svr_cvalue(*mem);
		break;
		case E_Sce_Run_Int_Value:
		
		*dst_ = access_svr_ivalue(*mem);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ = (int64_t)access_svr_fvalue(*mem);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ = (int64_t)access_svr_dvalue(*mem);
		break;
		case E_Sce_Run_String_Value:
		*dst_ = (int64_t)access_svr_ssvalue(*mem).str__[0];
		break;
	default:
		*res_ = BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
		return;
	}
	*res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
}
void sce_cast_to_float(float * dst_,ctx_error_t * res_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		*dst_ = 0;
		break;
		case E_Sce_Run_Bool_Value:
		*dst_ = (float)access_svr_bvalue(*mem);
		break;
		case E_Sce_Run_Char_Value:
		*dst_  = (float)access_svr_cvalue(*mem);
		break;
		case E_Sce_Run_Int_Value:
		
		*dst_  = (float)access_svr_ivalue(*mem);
		break;
		case E_Sce_Run_Float_Value:
		*dst_  = access_svr_fvalue(*mem);
		break;
		case E_Sce_Run_Double_Value:
		*dst_  = (float)access_svr_dvalue(*mem);
		break;
		case E_Sce_Run_String_Value:
		*dst_  = (float)access_svr_ssvalue(*mem).str__[0];
		break;
	default:
		*res_ = BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
		return;
	}
	*res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
}
void sce_cast_to_double(double * dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem){
	switch (mem->sce_run_value.value_type){
		case E_Sce_Run_Virtual_Value:
		*dst_ = 0;
		break;
		case E_Sce_Run_Bool_Value:
		*dst_ = (double)access_svr_bvalue(*mem);
		break;
		case E_Sce_Run_Char_Value:
		*dst_  = (double)access_svr_cvalue(*mem);
		break;
		case E_Sce_Run_Int_Value:
		*dst_  = (double)access_svr_ivalue(*mem);
		break;
		case E_Sce_Run_Float_Value:
		*dst_  = (double)access_svr_fvalue(*mem);
		break;
		case E_Sce_Run_Double_Value:
		*dst_  = access_svr_dvalue(*mem);
		break;
		case E_Sce_Run_String_Value:
		*dst_  = (double)access_svr_ssvalue(*mem).str__[0];
		break;
	default:
		*res_ = BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
		return;
	}
	*res_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
}

bool resolve_sce_read_const_memory_type_basic(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst,  ctx_error_t * st) {
	if(src_->sce_run_value.value_type == E_Sce_Run_Const_Member_Value) {
		*st = src_->sce_run_value.rv_.cmvalue->mem_func(src_->sce_run_value.rv_.cmvalue, dst, BUILT_IN_MEMBERS_GETTER_STATUS);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Null_Value) {
		smart_memset_0(dst, Sce_Virtual_Memory, 1);
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Virtual_Value) {
		set_register_virtual_value(*dst);		
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Bool_Value) {
		set_register_bool_value(*dst, *access_svr_cbvalue(*src_));
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Char_Value) {
		set_register_char_value(*dst, *access_svr_ccvalue(*src_));
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
		
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Int_Value) {
		set_register_int_value(*dst, *access_svr_civalue(*src_));
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Float_Value) {
		set_register_float_value(*dst, *access_svr_cfvalue(*src_));
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Double_Value) {
		set_register_double_value(*dst, *access_svr_cdvalue(*src_));
		*st = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else return false;
	return true;
}
bool resolve_sce_write_const_memory_type_basic(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst, ctx_error_t * st_) {

	if(src_->sce_run_value.value_type == E_Sce_Run_Const_Member_Value) {
		*st_ = src_->sce_run_value.rv_.cmvalue->mem_func(src_->sce_run_value.rv_.cmvalue, dst, BUILT_IN_MEMBERS_SETTER_STATUS);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Null_Value) {
		*st_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Virtual_Value) {
		set_register_virtual_value(*dst);		
		*st_ = BUILT_IN_MEMBERS_PROCCESS_STATUS;
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Bool_Value) {
		sce_cast_to_bool(access_svr_cbvalue(*src_), st_, dst);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Char_Value) {
		sce_cast_to_char(access_svr_ccvalue(*src_) , st_, dst);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Int_Value) {
		sce_cast_to_int(access_svr_civalue(*src_) , st_, dst);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Float_Value) {
		sce_cast_to_float(access_svr_cfvalue(*src_), st_, dst);
	}
	else if(src_->sce_run_value.value_type == E_Sce_Run_Const_Double_Value) {
		sce_cast_to_double(access_svr_cdvalue(*src_), st_, dst);
	}
	else return false;
	return true;
}
bool access_sce_const_memory_type(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst, uint32_t status_, ctx_error_t * st_) {
	if(status_ == BUILT_IN_MEMBERS_GETTER_STATUS){
		return resolve_sce_read_const_memory_type(src_, dst, st_);
	}
	else if(status_ == BUILT_IN_MEMBERS_SETTER_STATUS){
		return resolve_sce_read_const_memory_type(src_, dst, st_);
	}
	else{
		assert(false);
	}
}

ctx_error_t resolve_sce_const_memory_type(Sce_Virtual_Memory* src_) {
	ctx_error_t res_;
	resolve_sce_read_const_memory_type(src_, src_, &res_);
	return BUILT_IN_MEMBERS_PROCCESS_STATUS;
}

uint8_t* get_svr_value_to_str(bool* is_ref, uint32_t* size_, Sce_Virtual_Register* svr) {
	if (is_svr_value_type(*svr, E_Sce_Run_String_Value)) {
		uint8_t* dst_ = access_svr_ssvalue(*svr).str__;
		*size_ = access_svr_ssvalue(*svr).index__;
		*is_ref = true;
		return dst_;
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Obj_Value)) return NULL;
	else if (is_svr_value_type(*svr, E_Sce_Run_Mem_Value)) return NULL;
	else if (is_svr_value_type(*svr, E_Sce_Run_Int_Value)) {
		return to_64_str(access_svr_ivalue(*svr), size_);
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Char_Value)) {
		uint8_t* value = smart_malloc(uint8_t, 2);
		if (!value) return NULL;
		value[0] = access_svr_cvalue(*svr);
		value[1] = '\0';
		*size_ = 1;
		return value;
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Bool_Value)) {
		uint8_t* value = access_svr_bvalue(*svr) ? bool_true_string : bool_false_string;
		*size_ = access_svr_bvalue(*svr)? sizeof(bool_true_string) : sizeof(bool_false_string);
		*size_--;
		*is_ref = true;
		return value;
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Float_Value)) {
		return to_float_str(access_svr_fvalue(*svr), size_);
	}

	else if (is_svr_value_type(*svr, E_Sce_Run_Double_Value)) {
		return to_double_str(access_svr_dvalue(*svr), size_);
	}
	return NULL;
}
