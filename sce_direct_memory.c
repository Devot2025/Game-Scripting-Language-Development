#include "sce_run_vm_helper.h"
#define SCE_DIRECT_TYPE_ERROR -2
#define SCE_DIRECT_MEMORY_NULL_ERROR -1
#define SCE_DIRECT_DST_NULL_ERROR 0 
#define SCE_DIRECT_SUCCESS 1
#define sce_direct_entry_check(vm___, dst___)\
do{\
if(!vm___) return SCE_DIRECT_MEMORY_NULL_ERROR;\
if(!dst___) return SCE_DIRECT_DST_NULL_ERROR;\
}while(0)
ctx_error_t sce_direct_virtual_memory_to_bool(const Sce_Virtual_Memory * mem_, bool * const dst_){
	sce_direct_entry_check(mem_, dst_);
	switch (mem_->sce_run_value.value_type){
		case E_Sce_Run_Bool_Value:
		*dst_ = access_svr_bvalue(*mem_);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ = (bool)access_svr_cvalue(*mem_);
		break;
		case E_Sce_Run_Int_Value:
		*dst_ =  (bool)access_svr_ivalue(*mem_);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ =  (bool)access_svr_fvalue(*mem_);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ =  (bool)access_svr_dvalue(*mem_);
		break;
		default:
		return SCE_DIRECT_TYPE_ERROR;
	}
	return SCE_DIRECT_SUCCESS;

}
ctx_error_t sce_direct_virtual_memory_to_char(const Sce_Virtual_Memory * mem_, uint8_t * const dst_){
	sce_direct_entry_check(mem_, dst_);
	switch (mem_->sce_run_value.value_type){
		case E_Sce_Run_Bool_Value:
		*dst_ = (uint8_t)access_svr_bvalue(*mem_);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ =  access_svr_cvalue(*mem_);
		break;
		case E_Sce_Run_Int_Value:
		*dst_ =  (uint8_t)access_svr_ivalue(*mem_);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ =  (uint8_t)access_svr_fvalue(*mem_);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ =  (uint8_t)access_svr_dvalue(*mem_);
		break;
		default:
		return SCE_DIRECT_TYPE_ERROR;
	}
	return SCE_DIRECT_SUCCESS;
}

ctx_error_t sce_direct_virtual_memory_to_int(const Sce_Virtual_Memory* mem_, int64_t * const dst_){
	sce_direct_entry_check(mem_, dst_);
	switch (mem_->sce_run_value.value_type){
	case E_Sce_Run_Bool_Value:
	*dst_ = (int64_t)access_svr_bvalue(*mem_);
	break;
	case E_Sce_Run_Char_Value:
	*dst_ =  (int64_t)access_svr_cvalue(*mem_);
	break;
	case E_Sce_Run_Int_Value:
	*dst_ =  access_svr_ivalue(*mem_);
	break;
	case E_Sce_Run_Float_Value:
	*dst_ =  (int64_t)access_svr_fvalue(*mem_);
	break;
	case E_Sce_Run_Double_Value:
	*dst_ =  access_svr_dvalue(*mem_);
	break;
	default:
	return SCE_DIRECT_TYPE_ERROR;
	}
	return SCE_DIRECT_SUCCESS;
}
ctx_error_t sce_direct_virtual_memory_to_float(const Sce_Virtual_Memory * mem_, float * const dst_){
	sce_direct_entry_check(mem_, dst_);
	switch (mem_->sce_run_value.value_type){
		case E_Sce_Run_Bool_Value:
		*dst_ = (float)access_svr_bvalue(*mem_);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ =  (float)access_svr_cvalue(*mem_);
		break;
		case E_Sce_Run_Int_Value:
		*dst_ =  (float)access_svr_ivalue(*mem_);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ =  access_svr_fvalue(*mem_);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ = (float)access_svr_dvalue(*mem_);
		break;
		default:
		return SCE_DIRECT_TYPE_ERROR;
	}
	return SCE_DIRECT_SUCCESS;
}
ctx_error_t sce_direct_virtual_memory_to_double(const Sce_Virtual_Memory * mem_, float * const dst_){
	sce_direct_entry_check(mem_, dst_);
	switch (mem_->sce_run_value.value_type){
		case E_Sce_Run_Bool_Value:
		*dst_ = (double)access_svr_bvalue(*mem_);
		break;
		case E_Sce_Run_Char_Value:
		*dst_ =  (double)access_svr_cvalue(*mem_);
		break;
		case E_Sce_Run_Int_Value:
		*dst_ =  (double)access_svr_ivalue(*mem_);
		break;
		case E_Sce_Run_Float_Value:
		*dst_ =  (double)access_svr_fvalue(*mem_);
		break;
		case E_Sce_Run_Double_Value:
		*dst_ =  access_svr_dvalue(*mem_);
		break;
		default:
		return SCE_DIRECT_TYPE_ERROR;
	}
	return SCE_DIRECT_SUCCESS;
}
