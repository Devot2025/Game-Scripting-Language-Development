#include "sce_cmp_operator.h"
#include "sce_run_vm_helper.h"
#include "sce_run_error_func.h"
#include "sce_ctx_vm_error.h"
#define VALUE_IS_CMP_PROCESS 0
#define VALUE_IS_CMP_ALWAYS_FALSE 1 
#define VALUE_IS_CMP_ALWAYS_TRUE 2
#define VALUE_IS_CMP_STRING_PROCESS 3
#define VALUE_IS_LEFT_ERROR_PROCESS 4
#define VALUE_IS_RIGHT_ERROR_PROCESS 5

#define SCE_COMPARE_LESS -1
#define SCE_COMPARE_GREATER 1
#define SCE_COMPARE_EQUAL 0
sce_si_strap sce_vm_ope_min_t is_valid_cmp_value_type(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	if (svr1->sce_run_value.value_type == E_Sce_Run_Null_Value) return VALUE_IS_LEFT_ERROR_PROCESS;
	if (svr2->sce_run_value.value_type == E_Sce_Run_Null_Value) return VALUE_IS_RIGHT_ERROR_PROCESS;
	if (svr1->sce_run_value.value_type > E_Sce_Run_Mem_Value) return VALUE_IS_LEFT_ERROR_PROCESS;
	if (svr2->sce_run_value.value_type > E_Sce_Run_Mem_Value) return VALUE_IS_RIGHT_ERROR_PROCESS;
	if (svr1->sce_run_value.value_type == E_Sce_Run_String_Value && svr2->sce_run_value.value_type == E_Sce_Run_String_Value) return VALUE_IS_CMP_STRING_PROCESS;
	if (svr1->sce_run_value.value_type > E_Sce_Run_String_Value || svr2->sce_run_value.value_type > E_Sce_Run_String_Value) return VALUE_IS_CMP_ALWAYS_FALSE;
	if (svr1->sce_run_value.value_type == E_Sce_Run_Virtual_Value) {
		if (svr2->sce_run_value.value_type == E_Sce_Run_Virtual_Value) return VALUE_IS_CMP_ALWAYS_TRUE;
		else return VALUE_IS_CMP_ALWAYS_FALSE;
	}
	if (svr2->sce_run_value.value_type == E_Sce_Run_Virtual_Value) {
		if (svr1->sce_run_value.value_type == E_Sce_Run_Virtual_Value) return VALUE_IS_CMP_ALWAYS_TRUE;
		else return VALUE_IS_CMP_ALWAYS_FALSE;
	}
	return VALUE_IS_CMP_PROCESS;
}

sce_si_strap bool eq_same_value(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svrr) {
	switch (svr1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		return svrs_calc(access_svr_bvalue(*svrr), access_svr_bvalue(*svr1), == );
	case E_Sce_Run_Char_Value:
		return svrs_calc(access_svr_cvalue(*svrr), access_svr_cvalue(*svr1), == );
	case E_Sce_Run_Int_Value:
		return svrs_calc(access_svr_ivalue(*svrr), access_svr_ivalue(*svr1), == );
	case E_Sce_Run_Float_Value:
		return svrs_calc(access_svr_fvalue(*svrr), access_svr_fvalue(*svr1), == );
	case E_Sce_Run_Double_Value:
		return svrs_calc(access_svr_dvalue(*svrr), access_svr_dvalue(*svr1), == );
	default:
		assert(false);
		break;
	}
	return false;
}

sce_si_strap bool gt_same_value(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svrr) {
	switch (svr1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		return svrs_calc(access_svr_bvalue(*svrr), access_svr_bvalue(*svr1), > );
	case E_Sce_Run_Char_Value:
		return svrs_calc(access_svr_cvalue(*svrr), access_svr_cvalue(*svr1), > );
	case E_Sce_Run_Int_Value:
		return svrs_calc(access_svr_ivalue(*svrr), access_svr_ivalue(*svr1), > );
	case E_Sce_Run_Float_Value:
		return svrs_calc(access_svr_fvalue(*svrr), access_svr_fvalue(*svr1), > );
	case E_Sce_Run_Double_Value:
		return svrs_calc(access_svr_dvalue(*svrr), access_svr_dvalue(*svr1), > );
	default:
		assert(false);
		break;
	}
	return false;
}
sce_si_strap bool ls_same_value(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svrr) {
	switch (svr1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		return svrs_calc(access_svr_bvalue(*svr1), access_svr_bvalue(*svrr), < );
	case E_Sce_Run_Char_Value:
		return svrs_calc(access_svr_cvalue(*svr1), access_svr_cvalue(*svrr), < );
	case E_Sce_Run_Int_Value:
		return svrs_calc(access_svr_ivalue(*svr1), access_svr_ivalue(*svrr), < );
	case E_Sce_Run_Float_Value:
		return svrs_calc(access_svr_fvalue(*svr1), access_svr_fvalue(*svrr), < );
	case E_Sce_Run_Double_Value:
		return svrs_calc(access_svr_dvalue(*svr1), access_svr_dvalue(*svrr), < );
	default:
		assert(false);
		break;
	}
	return false;
}
sce_si_strap bool leq_same_value(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svrr) {
	switch (svr1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		return svrs_calc(access_svr_bvalue(*svr1), access_svr_bvalue(*svrr), <= );
	case E_Sce_Run_Char_Value:
		return svrs_calc(access_svr_cvalue(*svr1), access_svr_cvalue(*svrr), <= );
	case E_Sce_Run_Int_Value:
		return svrs_calc(access_svr_ivalue(*svr1), access_svr_ivalue(*svrr), <= );
	case E_Sce_Run_Float_Value:
		return svrs_calc(access_svr_fvalue(*svr1), access_svr_fvalue(*svrr), <= );
	case E_Sce_Run_Double_Value:
		return svrs_calc(access_svr_dvalue(*svr1), access_svr_dvalue(*svrr), <= );
	default:
		assert(false);
		break;
	}
	return false;
}

sce_si_strap bool geq_same_value(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svrr) {
	switch (svr1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		return svrs_calc(access_svr_bvalue(*svr1), access_svr_bvalue(*svrr), >= );
	case E_Sce_Run_Char_Value:
		return svrs_calc(access_svr_cvalue(*svr1), access_svr_cvalue(*svrr), >= );
	case E_Sce_Run_Int_Value:
		return svrs_calc(access_svr_ivalue(*svr1), access_svr_ivalue(*svrr), >= );
	case E_Sce_Run_Float_Value:
		return svrs_calc(access_svr_fvalue(*svr1), access_svr_fvalue(*svrr), >= );
	case E_Sce_Run_Double_Value:
		return svrs_calc(access_svr_dvalue(*svr1), access_svr_dvalue(*svrr), >= );
	default:
		assert(false);
		break;
	}
	return false;
}
static sce_vm_ope_min_t compare_promoted_value(Sce_Virtual_Memory* svrl, Sce_Virtual_Memory* svrr) {
	
	switch (svrr->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		switch (svrl->sce_run_value.value_type) {
		default:
			assert(false);
		}
		break;

	case E_Sce_Run_Char_Value:
		switch (svrl->sce_run_value.value_type) {

		case E_Sce_Run_Bool_Value: {
			uint8_t tmp1_ = (uint8_t)access_svr_bvalue(*svrl);
			uint8_t tmp_ = access_svr_cvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		default:
			assert(false);
		}
		break;
	case E_Sce_Run_Int_Value:
		switch (svrl->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
		{
			int64_t tmp1_ = (int64_t)access_svr_bvalue(*svrl);
			int64_t tmp_ = access_svr_ivalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Char_Value: {
			int64_t tmp1_ = (int64_t)access_svr_cvalue(*svrl);
			int64_t tmp_ = access_svr_ivalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		default:
			assert(false);
		}
		break;

	case E_Sce_Run_Float_Value:

		switch (svrl->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
		{
			float tmp1_ = (float)access_svr_bvalue(*svrl);
			float tmp_ = access_svr_fvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Char_Value: {
			float tmp1_ = (float)access_svr_cvalue(*svrl);
			float tmp_ = access_svr_fvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Int_Value: {
			float tmp1_ = (float)access_svr_ivalue(*svrl);
			float tmp_ = access_svr_fvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		default:
			assert(false);
		}
		break;

	case E_Sce_Run_Double_Value:

		switch (svrl->sce_run_value.value_type) {
		case E_Sce_Run_Bool_Value:
		{
			double tmp1_ = (double)access_svr_bvalue(*svrl);
			double tmp_ = access_svr_dvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Int_Value: {
			double tmp1_ = (double)access_svr_ivalue(*svrl);
			double tmp_ = access_svr_dvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Char_Value: {
			double tmp1_ = (double)access_svr_cvalue(*svrl);
			double tmp_ = access_svr_dvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		case E_Sce_Run_Float_Value: {
			double tmp1_ = (double)access_svr_fvalue(*svrl);
			double tmp_ = access_svr_dvalue(*svrr);
			if (tmp1_ > tmp_) return SCE_COMPARE_GREATER;
			if (tmp1_ < tmp_) return SCE_COMPARE_LESS;
			return SCE_COMPARE_EQUAL;
		}
		default:
			assert(false);

		}
		break;

	default:
		assert(false);
	}
	return false;
}

static bool to_leq_value_sce_memory(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	sce_vm_ope_min_t i = cmp_value_type(svr1, svr2);

	if (i == 0) return leq_same_value(svr1, svr2);
	else if (i == 1) return compare_promoted_value(svr2, svr1) != SCE_COMPARE_LESS;
	else return compare_promoted_value(svr1, svr2) != SCE_COMPARE_GREATER;
}

static bool to_ls_value_sce_memory(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	char i = cmp_value_type(svr1, svr2);
	if (i == 0) {
		return ls_same_value(svr1, svr2);
	}
	else if (i == 1) {
		return compare_promoted_value(svr2, svr1) == SCE_COMPARE_GREATER;
	}
	else {
		return compare_promoted_value(svr1, svr2) == SCE_COMPARE_LESS;
	}
}

static bool to_geq_value_sce_memory(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	char i = cmp_value_type(svr1, svr2);
	if (i == 0) {
		return geq_same_value(svr1, svr2);
	}
	else if (i == 1) {
		return compare_promoted_value(svr2, svr1) != SCE_COMPARE_GREATER;
	}
	else {
		return compare_promoted_value(svr1, svr2) != SCE_COMPARE_LESS;
	}
}
static bool to_gt_value_sce_memory(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	char i = cmp_value_type(svr1, svr2);
	if (i == 0) {
		return gt_same_value(svr2, svr1);
	}
	else if (i == 1) {
		return compare_promoted_value(svr2, svr1) == SCE_COMPARE_LESS;
	}
	else {
		return compare_promoted_value(svr1, svr2) == SCE_COMPARE_GREATER;
	}
}

static bool to_eq_value_sce_memory(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	char i = cmp_value_type(svr1, svr2);
	if (i == 0) {
		return eq_same_value(svr1, svr2);
	}
	else if (i == 1) {
		return compare_promoted_value(svr2, svr1) == SCE_COMPARE_EQUAL;
	}
	else {
		return compare_promoted_value(svr1, svr2) == SCE_COMPARE_EQUAL;
	}
}

void leq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;

	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);

	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, false);
	}
	else if (i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, true);
	}
	if (i == VALUE_IS_CMP_PROCESS) {
		set_register_bool_value(*svrr, to_leq_value_sce_memory(tmp_svr1, tmp_svr2));

	}
	if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");
		return;

	}
	if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");
		return;

	}
	if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, leq_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
	
	
}

void eq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);

	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, false);
	}
	else if(i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, true);
	}
	if (i == VALUE_IS_CMP_PROCESS) {
		set_register_bool_value(*svrr, to_eq_value_sce_memory(tmp_svr1, tmp_svr2));
	}
	if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");
		
		return;

	}
	if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");

		return;

	}
	if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, is_same_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
	
	
}

void neq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);

	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, true);
	}
	else if (i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, false);
	}
	else if (i == VALUE_IS_CMP_PROCESS) {
		set_register_bool_value(*svrr, !to_eq_value_sce_memory(tmp_svr1, tmp_svr2));
	}
	else if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");
	}
	else if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");
	}
	else if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, !is_same_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
}

void ls_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);

	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, false);
	}
	else if (i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, false);
	}
	if (i == VALUE_IS_CMP_PROCESS) {
		set_register_bool_value(*svrr, to_ls_value_sce_memory(tmp_svr1, tmp_svr2));

	}
	if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");

		return;

	}
	if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");

		return;

	}
	if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, ls_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
	
	
}


void gt_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);

	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, false);
	}
	else if (i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, false);
	}
	if (i == VALUE_IS_CMP_PROCESS) {
		
		set_register_bool_value(*svrr, to_gt_value_sce_memory(tmp_svr1, tmp_svr2));
	}
	if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");

		return;

	}
	if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");

		return;

	}
	if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, gt_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
	
	
}


void geq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svr2 = get_svr(sce_vm_context, inst_->ope2);
	Sce_Virtual_Register* tmp_svr1 = svr1;
	Sce_Virtual_Register* tmp_svr2 = svr2;
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_value_type(*svr1, E_Sce_Run_Mem_Value)) tmp_svr1 = access_svr_mvalue(*tmp_svr1);
	if (is_svr_value_type(*svr2, E_Sce_Run_Mem_Value)) tmp_svr2 = access_svr_mvalue(*tmp_svr2);
	resolve_sce_const_memory_type(tmp_svr1);//<=sce_resolve_builtin_register_type(tmp_svr1);
	resolve_sce_const_memory_type(tmp_svr2);//<=sce_resolve_builtin_register_type(tmp_svr2);
	sce_vm_ope_min_t i = is_valid_cmp_value_type(tmp_svr1, tmp_svr2);
	if (i == VALUE_IS_CMP_ALWAYS_FALSE) {
		set_register_bool_value(*svrr, false);
	}
	else if (i == VALUE_IS_CMP_ALWAYS_TRUE) {
		set_register_bool_value(*svrr, true);
	}
	if (i == VALUE_IS_CMP_PROCESS) {
		set_register_bool_value(*svrr, to_geq_value_sce_memory(tmp_svr1, tmp_svr2));

	}
	if (i == VALUE_IS_LEFT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");

		return;

	}
	if (i == VALUE_IS_RIGHT_ERROR_PROCESS) {
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "right");

		return;

	}
	if (i == VALUE_IS_CMP_STRING_PROCESS) {
		set_register_bool_value(*svrr, geq_u8_string_buffers(&access_svr_ssvalue(*tmp_svr1), &access_svr_ssvalue(*tmp_svr2)));
	}
}
void test_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* svr1 = get_svr(sce_vm_context, inst_->ope1);
	Sce_Virtual_Register* svrr = get_svr(sce_vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (is_svr_type(svr1, E_Sce_Run_Mem_Value)) svr1 = access_svr_mvalue(*svr1);
	resolve_sce_const_memory_type(svr1);//<=sce_resolve_builtin_register_type(svr1);
	
	switch (access_svr_value(*svr1).value_type){
	case E_Sce_Run_Null_Value:
		access_vm_ctx_for_throw(ctx_operator_null_failed, *sce_vm_context, "left");
		break;
	case E_Sce_Run_Virtual_Value:
		set_register_bool_value(*svrr, false);
		break;
	case E_Sce_Run_Bool_Value:
		set_register_bool_value(*svrr, access_svr_bvalue(*svr1));
		break;
	case E_Sce_Run_Char_Value:
		set_register_bool_value(*svrr, (bool)access_svr_cvalue(*svr1));
		break;
	case E_Sce_Run_Int_Value:
		set_register_bool_value(*svrr, (bool)access_svr_ivalue(*svr1));
		break;

	case E_Sce_Run_Float_Value:
		set_register_bool_value(*svrr, (bool)access_svr_fvalue(*svr1));
		break;
	case E_Sce_Run_Double_Value:
		set_register_bool_value(*svrr, (bool)access_svr_dvalue(*svr1));
		break;
	case E_Sce_Run_String_Value:
		set_register_bool_value(*svrr, (bool)access_svr_ssvalue(*svr1).index__);
		break;
	case E_Sce_Run_Obj_Value:
		set_register_bool_value(*svrr, true);

		break;
	case E_Sce_Run_Mem_Value:
		set_register_bool_value(*svrr, true);
		break;
	default:
		assert(false);
	}
}

void logical_not_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* value = get_svr(vm_context, inst_->ope2);
	Sce_Virtual_Register* result = get_svr(vm_context, inst_->ope1);
	if (is_svr_type(value, E_Sce_Run_Mem_Value)) value = access_svr_mvalue(*value);
	bool resv_= false;
	switch (access_svr_value(*value).value_type) {
	case E_Sce_Run_Virtual_Value:
		resv_ = true;
		//set_register_bool_value(*result, true);
		break;
	case E_Sce_Run_Bool_Value:
		resv_ = !access_svr_bvalue(*value);
		break;
	case E_Sce_Run_Char_Value:
		resv_ = access_svr_cvalue(*value) == 0;
		break;
	case E_Sce_Run_Int_Value:
		resv_ = access_svr_ivalue(*value) == 0;
		break;
	case E_Sce_Run_Float_Value:
		resv_ = access_svr_fvalue(*value) == 0.0;
		break;
	case E_Sce_Run_Double_Value:
		resv_ = access_svr_dvalue(*value) == 0.0;
		break;
	case E_Sce_Run_String_Value:
		resv_ = access_svr_ssvalue(*value).index__ == 0;
		break;
	case E_Sce_Run_Obj_Value:
	case E_Sce_Run_Array_Value:
		break;
	case E_Sce_Run_Null_Value:
		access_vm_ctx_for_throw(ctx_logical_null_failed, *vm_context);

		return;
	default:
		access_vm_ctx_for_throw(ctx_logical_unsupported_failed, *vm_context);

		return;
	}
	sce_const_memory_setter_specific_operation(*result, set_register_bool_value(tmp_, resv_);, set_register_bool_value(*result, resv_););
	/*
	if(is_svr_type(result, E_Sce_Run_Const_Member_Value)) {
		Sce_Virtual_Memory tmp_;
		set_register_bool_value(tmp_, resv_);
		access_svr_const_mem_func(*result, &tmp_, BUILT_IN_MEMBERS_SETTER_STATUS);
	}
	else {
		set_register_bool_value(*result, resv_);
	}
	**/
}

void bitwise_not_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst_) {
	Sce_Virtual_Register* value = get_svr(vm_context, inst_->ope2);
	Sce_Virtual_Register* result = get_svr(vm_context, inst_->ope1);
	if (is_svr_type(value, E_Sce_Run_Mem_Value)) value = access_svr_mvalue(*value);
	if (!is_svr_type(value, E_Sce_Run_Int_Value)) {
		access_vm_ctx_for_throw(ctx_bitwise_not_integer_failed, *vm_context);
		return;
	}

	sce_const_memory_setter_specific_operation(*result, set_register_bool_value(tmp_, ~access_svr_ivalue(*value));, set_register_int_value(*result, ~access_svr_ivalue(*value)););
	/*
	if(is_svr_type(result, E_Sce_Run_Const_Member_Value)){
		Sce_Virtual_Memory tmp_;
		
		access_svr_const_mem_func(*result, &tmp_, BUILT_IN_MEMBERS_SETTER_STATUS);
	}
	else set_register_int_value(*result, ~access_svr_ivalue(*value));
	*/
}

bool get_bitwise_integer_operand(
	Sce_Run_VM_Context* vm_context,
	uint32_t register_index,
	int64_t* value
) {
	Sce_Virtual_Register* reg = get_svr(vm_context, register_index);
	if (!reg) {
		access_vm_ctx_for_throw(ctx_invalid_register_failed, *vm_context, register_index);
		//get_vm_error_status(*vm_context, "bitwise operation received an invalid register.");
		return false;
	}
	reg = sce_resolve_register_type(reg);
	resolve_sce_const_memory_type(reg);//<=sce_resolve_builtin_register_type(reg);
	if (!reg || !is_svr_type(reg, E_Sce_Run_Int_Value)) {
		access_vm_ctx_for_throw(ctx_bitwise_integer_failed, *vm_context);
		return false;
	}
	*value = access_svr_ivalue(*reg);
	return true;
}

void bitwise_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst) {
	int64_t left;
	int64_t right;
	if (!get_bitwise_integer_operand(vm_context, inst->ope1, &left) ||
		!get_bitwise_integer_operand(vm_context, inst->ope2, &right)) {
		return;
	}

	uint64_t result;
	switch (inst->sce_bmr_code) {
	case E_SCE_BINARY_INST_AND__:
		result = (uint64_t)left & (uint64_t)right;
		break;
	case E_SCE_BINARY_INST_OR__:
		result = (uint64_t)left | (uint64_t)right;
		break;
	case E_SCE_BINARY_INST_XOR__:
		result = (uint64_t)left ^ (uint64_t)right;
		break;
	case E_SCE_BINARY_INST_SHL__:
	case E_SCE_BINARY_INST_SHR__:
		if (right < 0 || right >= (int64_t)(sizeof(uint64_t) * CHAR_BIT)) {
		access_vm_ctx_for_throw(ctx_shift_between_failed, *vm_context);
			
			return;
		}
		if (inst->sce_bmr_code == E_SCE_BINARY_INST_SHL__)
			result = (uint64_t)left << (uint32_t)right;
		else
			result = (uint64_t)(left >> (uint32_t)right);
		break;
	default:
		assert(false);
		return;
	}
	Sce_Virtual_Register* destination = get_svr(vm_context, inst->ope1);
	if (destination) set_register_int_value(*destination, (int64_t)result);
	else  
		access_vm_ctx_for_throw(ctx_invalid_register_failed, *vm_context, inst->ope1);

}