#ifndef SCE_VECTOR_OPERATOR_HELPER_H_
#define SCE_VECTOR_OPERATOR_HELPER_H_
#include "sce_run_vm_helper.h"
static inline bool new_vector3_label_ctx_heap_memory_table(Sce_Virtual_Memory * mem1, Sce_Vector3 * sce_v, Sce_Label_Context_Heap_Table ** heap_, size_t *size_){
    Sce_Vector3_Object* new_ = new_sce_vector3_object(sce_v);//smart_malloc(Sce_Vector3_Object, 1);
    if (!new_) return false;
    if(!set_new_heap_memory_table(heap_, size_, new_, E_Sce_Run_Vector3_Value)){
    	sce_speed_free(new_);
    	return false;
    }
    if(mem1) set_register_vector3_value(*mem1, new_);
    return true;
}

static inline Sce_Vector3 convert_sce_vec3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_) {
    Sce_Vector3 vec3;
    switch (mem->sce_run_value.value_type) {
    case E_Sce_Run_Bool_Value:
        construct_vec3_argc1_basic(vec3, (float)access_svr_bvalue(*mem));
    	break;
    case E_Sce_Run_Char_Value:
    	construct_vec3_argc1_basic(vec3, (float)access_svr_cvalue(*mem));
    	break;
    case E_Sce_Run_Int_Value:
    	construct_vec3_argc1_basic(vec3, (float)access_svr_ivalue(*mem));
    	break;
    case E_Sce_Run_Float_Value:
    	construct_vec3_argc1_basic(vec3, access_svr_fvalue(*mem));

    	break;
    case E_Sce_Run_Double_Value:
    	construct_vec3_argc1_basic(vec3, access_svr_dvalue(*mem));
    	break;
    case E_Sce_Run_Vector3_Value:
        vec3 = access_svr_v3value(*mem)->vec3;
    	break;
    default:
    	ctx_added_together_failed(
    		*error_status,
			error_status->vm_error_status.throw_reg_,
			heap_,
    		run_value_type_str[mem->sce_run_value.value_type]
    	);
    }
    return vec3;
}

static inline Sce_Vector3 sub_svr_operator_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
    if(is_svr_value_type(*mem1, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem2)->vec3;
    Sce_Vector3 vec1 = convert_sce_vec3(error_status, mem1, heap_);/**value*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};

    if(is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem1)->vec3;
    Sce_Vector3 vec2 = convert_sce_vec3(error_status, mem2, heap_);/***vec3*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};

    sub_vector3_vector3_basic(vec1, vec2);
    return vec1;
}

static inline void sub_svr_left_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
    Sce_Vector3 l_ = sub_svr_operator_vector3(error_status, mem1, mem2, heap_);
    access_svr_v3value(*mem1)->vec3 = l_;
}
static inline void sub_svr_right_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table* heap_) {
    Sce_Vector3 l_ = sub_svr_operator_vector3(error_status, mem1, mem2, heap_);
    if(!new_vector3_label_ctx_heap_memory_table(mem1, &l_, &heap_->heap_, &heap_->size_)){
        ctx_memory_allocation_failed(*error_status, error_status->vm_error_status.throw_reg_, heap_);
    }
}

static inline Sce_Vector3 mul_svr_operator_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table* heap_) {
    if(is_svr_value_type(*mem1, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem2)->vec3;
    Sce_Vector3 vec1 = convert_sce_vec3(error_status, mem1,heap_);/**value*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};
    //if(is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem1)->vec3;
    Sce_Vector3 vec2 = convert_sce_vec3(error_status, mem2, heap_);/***vec3*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};
    mul_vector3_vector3_basic(vec1, vec2);
    return vec1;
}
static inline void mul_svr_left_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
    Sce_Vector3 l_ = mul_svr_operator_vector3(error_status, mem1, mem2, heap_);
    access_svr_v3value(*mem1)->vec3 = l_;
}
static inline void mul_svr_right_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
    Sce_Vector3 l_ = mul_svr_operator_vector3(error_status, mem1, mem2, heap_);
    if(!new_vector3_label_ctx_heap_memory_table(mem1, &l_, &heap_->heap_, &heap_->size_)){
        ctx_memory_allocation_failed(*error_status, error_status->vm_error_status.throw_reg_, heap_);
    }
}

static inline Sce_Vector3 div_svr_operator_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
    if(is_svr_value_type(*mem1, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem2)->vec3;
    Sce_Vector3 vec1 = convert_sce_vec3(error_status, mem1, heap_);/**value*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};
	
    if(is_svr_value_type(*mem2, E_Sce_Run_Virtual_Value)) return access_svr_v3value(*mem1)->vec3;
    Sce_Vector3 vec2 = convert_sce_vec3(error_status, mem2, heap_);/***vec3*/
    if(error_status->vm_error_status.unwind_ != 0) return (Sce_Vector3){0};
    if(zero_checker_vector3(vec2)){
        ctx_divided_zero_failed(*error_status, error_status->vm_error_status.throw_reg_, heap_);
        return (Sce_Vector3){0};
    }
    div_vector3_vector3_basic(vec1, vec2);
    return vec1;
}

static inline void div_svr_left_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2,  Sce_Context_Heap_Table * heap_) {
    Sce_Vector3 l_ = div_svr_operator_vector3(error_status, mem1, mem2, heap_);
    access_svr_v3value(*mem1)->vec3 = l_;
}

static inline void div_svr_right_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * hp_) {
    Sce_Vector3 l_ = div_svr_operator_vector3(error_status, mem1, mem2, hp_);
    if(!new_vector3_label_ctx_heap_memory_table(mem1, &l_, &hp_->heap_, &hp_->size_)){
        ctx_memory_allocation_failed(*error_status, error_status->vm_error_status.throw_reg_, hp_);
    }
}

static inline bool add_svr_left_vector3(Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2) {
	switch (mem2->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		add_vector3_value_basic(access_svr_v3value(*mem1)->vec3, (float)access_svr_bvalue(*mem2));
		break;
	case E_Sce_Run_Virtual_Value:
		//add_vector3_value_basic(mem1->sce_run_value.v3value->vec3, 0.0f);
		break;
	case E_Sce_Run_Char_Value:
		add_vector3_value_basic(access_svr_v3value(*mem1)->vec3, (float)access_svr_cvalue(*mem2));
		break;
	case E_Sce_Run_Int_Value:
		add_vector3_value_basic(access_svr_v3value(*mem1)->vec3, (float)access_svr_ivalue(*mem2));
		break;
	case E_Sce_Run_Float_Value:
		add_vector3_value_basic(access_svr_v3value(*mem1)->vec3, access_svr_fvalue(*mem2));

		break;
	case E_Sce_Run_Double_Value:
		add_vector3_value_basic(access_svr_v3value(*mem1)->vec3, (float)access_svr_dvalue(*mem2));
		break;
	case E_Sce_Run_Vector3_Value:
		add_vector3_vector3_basic(access_svr_v3value(*mem1)->vec3, access_svr_v3value(*mem2)->vec3);
		break;
	default:
		return false;
	}
	return true;
}

static inline bool add_svr_right_vector3(Sce_VM_Context_Status* error_status, Sce_Virtual_Memory * mem1, Sce_Virtual_Memory*mem2, Sce_Context_Heap_Table * heap_) {
	/**
	 * float + vec3
	*/
	Sce_Vector3 sce = access_svr_v3value(*mem2)->vec3;
	
	switch (mem1->sce_run_value.value_type) {
	case E_Sce_Run_Bool_Value:
		add_vector3_value_basic(sce, (float)access_svr_bvalue(*mem1));
		break;
	case E_Sce_Run_Virtual_Value:
		break;
	case E_Sce_Run_Char_Value:
		add_vector3_value_basic(sce, (float)access_svr_cvalue(*mem1));
		break;
	case E_Sce_Run_Int_Value:
		add_vector3_value_basic(sce, (float)access_svr_ivalue(*mem1));
		break;
	case E_Sce_Run_Float_Value:
		add_vector3_value_basic(sce, access_svr_fvalue(*mem1));

		break;
	case E_Sce_Run_Double_Value:
		add_vector3_value_basic(sce, (float)access_svr_fvalue(*mem1));
		break;
	case E_Sce_Run_Vector3_Value:
		add_vector3_vector3_basic(sce, access_svr_v3value(*mem1)->vec3);
		break;
	default:
		ctx_added_together_failed(
			*error_status,
			error_status->vm_error_status.throw_reg_,
			heap_,
			run_value_type_str[mem1->sce_run_value.value_type]
		);
		return false;
	}
	Sce_Vector3_Object* new_ = sce_speed_type_alloc(Sce_Vector3_Object);
	if (!new_) {
		ctx_memory_allocation_failed(
			*error_status,
			error_status->vm_error_status.throw_reg_,
			heap_
		);
		return false;
	}
	setting_object_gc_status(new_->object_status);
	new_->vec3 = sce;
	if(!set_new_heap_memory_table(&heap_->heap_, &heap_->size_, new_, E_Sce_Run_Vector3_Value)){
		s_free(new_);
		ctx_memory_allocation_failed(
			*error_status,
			error_status->vm_error_status.throw_reg_,
			heap_
		);
		return false;
	}
	set_register_vector3_value(*mem1, new_);
	return true;
}

#endif //SCE_VECTOR_OPERATOR_HELPER_H_
