#include "sce_array_list.h"
#include "sce_run_error_func.h"
#include "sce_run_vm_helper.h"

Sce_Built_In_Label array_class_built_in_address[] = {
	{.label_address = sce_size, .label_name = "size"},
	{.label_address = sce_sum, .label_name = "sum"},
	{.label_address = sce_append, .label_name = "append"},
	{.label_address = sce_remove, .label_name = "remove"},
};
Sce_Built_In_Label_Table array_class_built_in_table = {
	.label_ = array_class_built_in_address,
	.size_ = sizeof(array_class_built_in_address) / sizeof(Sce_Built_In_Label)
};
bool sce_access_array_basic(Sce_Virtual_Register * svrr, Sce_Virtual_Register * svr1, Sce_Virtual_Register * svr2) {
	if (check_range_idx(*access_svr_lavalue(*svr1), access_svr_ivalue(*svr2))) {
		svrr->sce_run_value.value_type = E_Sce_Run_Mem_Value;
		access_svr_mvalue(*svrr) = &access_list_array_memory(*access_svr_lavalue(*svr1), access_svr_ivalue(*svr2));
		return true;
	}
	return false;
}

void sce_access_array(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svrr =
		get_svr(vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr1 =
		get_svr(vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr2 =
		get_svr(vm_context, sce_inst->ope2);
	svr1 = sce_resolve_register_type(svr1);

	svr2 = sce_resolve_register_type(svr2);
	
	if (is_svr_value_type(*svr1, E_Sce_Run_Array_Value)) {
		if (is_svr_value_type(*svr2, E_Sce_Run_Int_Value)) {
			svrr->sce_run_value.value_type = E_Sce_Run_Mem_Value;
			if (check_range_idx(*access_svr_lavalue(*svr1), access_svr_ivalue(*svr2))) {
				access_svr_mvalue(*svrr) = &access_list_array_memory(*access_svr_lavalue(*svr1), access_svr_ivalue(*svr2));
				
			}
			else {
				
				access_vm_ctx_for_throw(
            	ctx_index_range_failed,
                *vm_context,
					run_value_type_str[E_Sce_Run_Array_Value],
					access_svr_ivalue(*svr2)
				);
			}
			return;
		}
		else {
			access_vm_ctx_for_throw(
            ctx_type_another_type_failed,
                *vm_context,
                run_value_type_str[vm_context->svrs_.svr[sce_inst->ope1].sce_run_value.value_type],
                run_value_type_str[E_Sce_Run_Int_Value]
            );
		}
	}
    access_vm_ctx_for_throw(
            ctx_type_another_type_failed,
                *vm_context,
        run_value_type_str[vm_context->svrs_.svr[sce_inst->ope1].sce_run_value.value_type],
        run_value_type_str[E_Sce_Run_Array_Value]
    );

}

void sce_array_size(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* destination = get_svr(vm_context, sce_inst->ope1);
	Sce_Virtual_Register* source = get_svr(vm_context, sce_inst->ope2);
	if (!destination || !source) {
		access_vm_ctx_for_throw(
		ctx_invalid_register_failed,*vm_context, 0);
		return;
	}
	if (is_svr_type(source, E_Sce_Run_Mem_Value)) {
		source = access_svr_mvalue(*source);
		if (!source) {
		access_vm_ctx_for_throw(
			ctx_operator_null_failed,*vm_context, run_value_type_str[E_Sce_Run_Array_Value]);
			return;
		}
	}
	if (!is_svr_type(source, E_Sce_Run_Array_Value)) {
		access_vm_ctx_for_throw(
		ctx_for_in_evaluate_failed,*vm_context);

		return;
	}
	set_register_int_value(*destination, access_svr_lavalue(*source)->size_);
}


#define sce_array_size_argc_num 1u
#define sce_array_append_argc_num 2u
#define sce_array_remove_argc_num 2u
sce_built_in_basic_define(size) {
	if (sce_array_size_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, 
			"sum",
			argc,
			sce_array_size_argc_num
		);
		return;
	}

	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);


	svr1 = sce_resolve_register_type(svr1);
	
	if (!(is_svr_type(svr1, E_Sce_Run_Array_Value))) {
		ctx_class_module_support_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "array", run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}

	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	
	set_register_int_value(*svrr, access_svr_lavalue(*svr1)->size_);
}
#define sce_array_sum_argc_num (uint32_t)1
sce_built_in_basic_define(sum) {

	if (sce_array_sum_argc_num != argc) {
		ctx_function_argc_failed(
			*dst_,
			svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, 
			"sum",
			argc,
			sce_array_sum_argc_num
		);
		return;
	}
	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
	svr1 = sce_resolve_register_type(svr1);

	if (!(is_svr_type(svr1, E_Sce_Run_Array_Value))) {
		ctx_class_module_support_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "array", run_value_type_str[svr1->sce_run_value.value_type]);
		
		return;
	}

	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	set_register_int_value(*svrr, 0);
	
	Sce_Virtual_Memory* amem = svr1;
	for (uint32_t i = 0; i < access_svr_lavalue(*amem)->size_; i++){
		Sce_Virtual_Memory * mem_ = &access_svr_lavalue(*amem)->mem_[i];
		sce_vm_ope_min_t t_ = cmp_value_type(svrr, mem_);
		if (t_ == 1) {
			switch (mem_->sce_run_value.value_type){
			case E_Sce_Run_Virtual_Value:
				break;
			case E_Sce_Run_Bool_Value:
				switch (svrr->sce_run_value.value_type){
				case E_Sce_Run_Int_Value:
					access_svr_ivalue(*svrr) += (int64_t)access_svr_bvalue(*mem_);
					break;
				case E_Sce_Run_Float_Value:
					access_svr_fvalue(*svrr) += (float)access_svr_bvalue(*mem_);
					break;

				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) += (double)access_svr_bvalue(*mem_);
					break;

				default:
					SCE_DMP_DEVELOPMENT_VM_SERIOUS_ERROR(stderr);
				}
				break;
			case E_Sce_Run_Char_Value:

				switch (svrr->sce_run_value.value_type) {
				case E_Sce_Run_Int_Value:
					access_svr_ivalue(*svrr) += (int64_t)access_svr_cvalue(*mem_);
					break;
				case E_Sce_Run_Float_Value:
					access_svr_fvalue(*svrr) += (float)access_svr_cvalue(*mem_);
					break;

				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) += (double)access_svr_cvalue(*mem_);
					break;

				default:
					ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
					return;
				}
				break;

			case E_Sce_Run_Int_Value:
				switch (svrr->sce_run_value.value_type) {
				case E_Sce_Run_Float_Value:
					access_svr_fvalue(*svrr) += (float)access_svr_ivalue(*mem_);
					break;
				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) += (double)access_svr_ivalue(*mem_);
					break;

				default:
					ctx_array_sum_failed(*dst_,svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_,  run_value_type_str[mem_->sce_run_value.value_type]);
					return;
				}
				break;

			case E_Sce_Run_Float_Value:
				switch (svrr->sce_run_value.value_type) {
				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) += (double)access_svr_fvalue(*mem_);
					break;

				default:
					ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
					return;
				}
				break;
			default:
				ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
				return;

			}
		}
		else if (t_ == 2) {
			switch (svrr->sce_run_value.value_type) {
			case E_Sce_Run_Int_Value:
				switch (mem_->sce_run_value.value_type) {
				case E_Sce_Run_Float_Value:
					access_svr_fvalue(*svrr) = (float)access_svr_ivalue(*svrr) + access_svr_fvalue(*mem_);

					access_svr_value(*svrr).value_type = E_Sce_Run_Float_Value;
					break;
				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) = (double)access_svr_ivalue(*svrr) + access_svr_dvalue(*mem_);
					access_svr_value(*svrr).value_type = E_Sce_Run_Double_Value;

					break;

				default:
					ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
					return;
				}
				break;

			case E_Sce_Run_Float_Value:
				switch (mem_->sce_run_value.value_type) {
				case E_Sce_Run_Double_Value:
					access_svr_dvalue(*svrr) = (double)access_svr_fvalue(*svrr) + access_svr_dvalue(*mem_);
					access_svr_value(*svrr).value_type = E_Sce_Run_Double_Value;
					break;
				default:
					ctx_array_sum_failed(*dst_,svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_,  run_value_type_str[mem_->sce_run_value.value_type]);

				}
				break;
			default:
				ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
				return;
			}
		}
		else {

			switch (svrr->sce_run_value.value_type) {
			case E_Sce_Run_Int_Value:
				access_svr_ivalue(*svrr) += access_svr_ivalue(*mem_);
				break;
			case E_Sce_Run_Float_Value:
				access_svr_fvalue(*svrr) += access_svr_fvalue(*mem_);
				break;

			case E_Sce_Run_Double_Value:
				access_svr_dvalue(*svrr) += access_svr_dvalue(*mem_);
				break;
			default:
				ctx_array_sum_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[mem_->sce_run_value.value_type]);
				return;
			}
		}
	}
}

sce_built_in_basic_define(append) {
	if (sce_array_append_argc_num != argc) {
		ctx_function_argc_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "append", argc,	sce_array_append_argc_num);
		return;
	}
	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	Sce_Virtual_Register* svr2 = svr1 + 1;
	svr1 = sce_resolve_register_type(svr1);
	svr2 = sce_resolve_register_type(svr2);
	if(!(is_svr_type(svr1, E_Sce_Run_Array_Value))){
		ctx_class_module_support_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "array", run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}
	Sce_Virtual_Memory * mem_ = smart_realloc(Sce_Virtual_Memory, access_svr_lavalue(*svr1)->mem_, access_svr_lavalue(*svr1)->size_ + 1);
	if(!mem_){
		ctx_memory_allocation_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_);
		return;
	}

	access_svr_lavalue(*svr1)->mem_ = mem_;
	*(access_svr_lavalue(*svr1)->mem_ + access_svr_lavalue(*svr1)->size_++) = *svr2;
	*svrr = *svr1;
	return;
}

sce_built_in_basic_define(remove) {
	if (sce_array_remove_argc_num != argc) {
		ctx_function_argc_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "remove", argc,	sce_array_remove_argc_num);
		return;
	}
	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	Sce_Virtual_Register* svr2 = svr1 + 1;
	svr1 = sce_resolve_register_type(svr1);
	svr2 = sce_resolve_register_type(svr2);
	if(!(is_svr_type(svr1, E_Sce_Run_Array_Value))){
		ctx_class_module_support_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, "array", run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}
	if(!(is_svr_type(svr2, E_Sce_Run_Int_Value))){
		ctx_value_type_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[svr2->sce_run_value.value_type]);
		return;
	}
	int64_t i_ = access_svr_ivalue(*svr2);
	if(!access_svr_lavalue(*svr1)->size_) goto RETURN_LABEL;
	if(i_ < 0 || i_ >= access_svr_lavalue(*svr1)->size_) {
		ctx_array_index_failed(*dst_, svrs+SCE_VIRTUAL_REGISTER_RETURN,heap_, run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}

	for(int64_t i = i_; i < access_svr_lavalue(*svr1)->size_ - 1; ++i){
		access_list_array_memory(*access_svr_lavalue(*svr1), i_) = access_list_array_memory(*access_svr_lavalue(*svr1), i_ + 1);
	}
	access_svr_lavalue(*svr1)->size_--;
	RETURN_LABEL:
	*svrr = *svr1;
	return;
}