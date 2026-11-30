
#include "sce_vector.h"
#include "sce_ctx_heap.h"
/*
ctx_error_t new_sce_vector3_heap(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, Sce_Vector3 * vec3){
	Sce_Vector3_Object * sce_vec3 = smart_malloc(Sce_Vector3_Object, 1);

	if(!sce_vec3) return - 1;
    sce_vec3->vec3 = *vec3;
	setting_object_gc_status(sce_vec3->object_status);
	if(!set_new_heap_memory_table(&heap_->heap_, &heap_->size_, sce_vec3, E_Sce_Run_Vector3_Value)) {
        s_free(sce_vec3);
        return -2;
    }
	if(!mem) return 1;
	mem->sce_run_value.v3value = sce_vec3;
	mem->sce_run_value.value_type = E_Sce_Run_Vector3_Value;
	return 1;
}
*/
ctx_error_t new_sce_vector3_heap(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, Sce_Vector3 * vec3){
    Sce_Vector3_Object * sce_vec3 = new_sce_vector3_object(vec3);
    if(!sce_vec3) return -1;
	if(!set_new_heap_memory_table(&heap_->heap_, &heap_->size_, sce_vec3, E_Sce_Run_Vector3_Value)) {
        sce_speed_free(sce_vec3);
        return -2;
    }
	if(!mem) return 1;
	access_svr_v3value(*mem) = sce_vec3;
	mem->sce_run_value.value_type = E_Sce_Run_Vector3_Value;
	return 1;
}

float get_construct_vector3_memory_value(Sce_Virtual_Register * svr, ctx_error_t * ert_){
    switch (svr->sce_run_value.value_type){
    case E_Sce_Run_Bool_Value:
    return (float)access_svr_bvalue(*svr);
    case E_Sce_Run_Char_Value:
    return (float)access_svr_cvalue(*svr);
    case E_Sce_Run_Int_Value:
    return (float)access_svr_ivalue(*svr);
    case E_Sce_Run_Float_Value:
    return access_svr_ivalue(*svr);
    case E_Sce_Run_Double_Value:
    return (float)access_svr_dvalue(*svr);
    default:
        *ert_ = false;
    }
    return 0.0f;
}

void add_sce_vector3_vector3(Sce_VM_Context_Status * err_, struct Sce_Context_Heap_Table * heap_, Sce_Virtual_Register * dst, float x_){
    
}
static void length_sce_vec3(Sce_VM_Context_Status * err_, Sce_Virtual_Register * svr1, Sce_Virtual_Register * svr2){
    svr2 = sce_resolve_register_type(svr2);
    if(!is_svr_type(svr2, E_Sce_Run_Vector3_Value)){
        //ctx_type_another_type_failed(*err_, run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr2->sce_run_value.value_type]);
        return;
    }
    Sce_Vector3 tmp_ = access_svr_v3value(*svr2)->vec3;
    float x_;
    length_vector3_basic(x_, tmp_);
    set_register_float_value(*svr1, x_);
}

void construct_vec3_vec3(bool *is_result_, struct Sce_Context_Heap_Table ** heap_, Sce_Virtual_Register * dst, Sce_Virtual_Register * src){
    src = sce_resolve_register_type(src);
    if(new_sce_vector3_heap(dst, *heap_, &access_svr_v3value(*src)->vec3) < 0){
        *is_result_ = false;
    }
}

void construct_vec3_argc1(
    Sce_VM_Context_Status * err_, 
    struct Sce_Context_Heap_Table * heap_, 
    Sce_Virtual_Register * dst, 
    Sce_Virtual_Register * src
){
    src = sce_resolve_register_type(src);
    ctx_error_t ert_ = true;
    float x_ = get_construct_vector3_memory_value(src, &ert_);
    if(!ert_){
        ctx_numeric_failed(*err_, err_->vm_error_status.throw_reg_, heap_, run_value_type_str[src->sce_run_value.value_type]);
        return;
    }
    Sce_Vector3 tmp_;
    construct_vec3_argc1_basic(tmp_, x_);
    if(new_sce_vector3_heap(dst, heap_, &tmp_) < 0){
        ctx_memory_allocation_failed(*err_, err_->vm_error_status.throw_reg_, heap_);
    }
}

void construct_vec3_argc3(
    Sce_VM_Context_Status * err_, 
    struct Sce_Context_Heap_Table * heap_, 
    Sce_Virtual_Register * dst, 
    Sce_Virtual_Register * src1,
    Sce_Virtual_Register * src2,
    Sce_Virtual_Register * src3
    ){
    src1 = sce_resolve_register_type(src1);
    src2 = sce_resolve_register_type(src2);
    src3 = sce_resolve_register_type(src3);
    ctx_error_t ert_ = true;
    float x1_ = get_construct_vector3_memory_value(src1, &ert_);
    if(!ert_){
        ctx_numeric_failed(*err_, err_->vm_error_status.throw_reg_, heap_, run_value_type_str[src1->sce_run_value.value_type]);
        return;
    }
    float x2_ = get_construct_vector3_memory_value(src2, &ert_);
    if(!ert_){
        ctx_numeric_failed(*err_,err_->vm_error_status.throw_reg_,heap_, run_value_type_str[src2->sce_run_value.value_type]);
        return;
    }
    float x3_ = get_construct_vector3_memory_value(src3, &ert_);
    if(!ert_){
        ctx_numeric_failed(*err_,err_->vm_error_status.throw_reg_, heap_,run_value_type_str[src2->sce_run_value.value_type]);
        return;
    }
    Sce_Vector3 tmp_;

    construct_vec3_argc3_basic(tmp_, x1_, x2_, x3_);
    if(new_sce_vector3_heap(dst, heap_, &tmp_) < 0){
        ctx_memory_allocation_failed(*err_, err_->vm_error_status.throw_reg_, heap_);
    }
}
#define sce_vector3_dot_argc_num 2
#define sce_vector3_cross_argc_num 2
#define sce_vector3_length_argc_num 1
#define sce_vector3_normalize_argc_num 1
sce_built_in_basic_define(dot){
    if (sce_vector3_dot_argc_num != argc) {
		ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, "dot", argc, sce_vector3_dot_argc_num);
	    return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    Sce_Virtual_Register* svr2 = svr1 + 1;
    svr1 = sce_resolve_register_type(svr1);
    svr2 = sce_resolve_register_type(svr2);
    if(!is_svr_type(svr1, E_Sce_Run_Vector3_Value)){
		ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    if(!is_svr_type(svr2, E_Sce_Run_Vector3_Value)){
		ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr2->sce_run_value.value_type]);
    }
    dot_vector3_basic(access_svr_fvalue(*svrr), access_svr_v3value(*svr1)->vec3, access_svr_v3value(*svr2)->vec3);
    svrr->sce_run_value.value_type = E_Sce_Run_Float_Value;
}
sce_built_in_basic_define(cross){
    if (sce_vector3_cross_argc_num != argc) {
	    ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, "cross", argc,	sce_vector3_cross_argc_num);
        return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    Sce_Virtual_Register* svr2 = svr1 + 1;
    svr1 = sce_resolve_register_type(svr1);
    svr2 = sce_resolve_register_type(svr2);
    if(!is_svr_type(svr1, E_Sce_Run_Vector3_Value)){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    if(!is_svr_type(svr2, E_Sce_Run_Vector3_Value)){
    	ctx_class_module_support_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_,  run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr2->sce_run_value.value_type]);
    }
    Sce_Vector3 tmp_;
    cross_vector3_basic(tmp_, access_svr_v3value(*svr1)->vec3, access_svr_v3value(*svr2)->vec3);
    if(new_sce_vector3_heap(svrr, heap_, &tmp_) < 0){
        ctx_memory_allocation_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_);
    }
}
sce_dl_strap sce_built_in_basic_define(length){
    if (sce_vector3_length_argc_num != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, "length", argc,	sce_vector3_length_argc_num);
        return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!is_svr_type(svr1, E_Sce_Run_Vector3_Value)){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    float tmp_;
    length_vector3_basic(tmp_, access_svr_v3value(*svr1)->vec3);
    set_register_float_value(*svrr, tmp_);
}
sce_dl_strap sce_built_in_basic_define(normalize){
    if (sce_vector3_length_argc_num != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, "cross", argc,	sce_vector3_length_argc_num);
        return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!is_svr_type(svr1, E_Sce_Run_Vector3_Value)){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[E_Sce_Run_Vector3_Value], run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    Sce_Vector3 tmp_ = access_svr_v3value(*svr1)->vec3;
    normalize_vector3_basic(tmp_);
    if(new_sce_vector3_heap(svrr, heap_, &tmp_) < 0){
        ctx_memory_allocation_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_);
    }
}