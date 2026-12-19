#include "sce_bytes.h"
#include "sce_speed_alloc.h"
#include "sce_interanal_runtime_error.h"
Sce_Built_In_Label byte_class_built_in_address[] = {
	{.label_address = sce_byte_to_bool, .label_name = "to_bool"},
	{.label_address = sce_byte_to_char, .label_name = "to_char"},
	{.label_address = sce_byte_to_int, .label_name = "to_int"},
	{.label_address = sce_byte_to_float, .label_name = "to_float"},
	{.label_address = sce_byte_to_double, .label_name = "to_double"},
	{.label_address = sce_byte_to_string, .label_name = "to_string"},
};

Sce_Built_In_Label_Table byte_class_built_in_table = {
	.label_ = byte_class_built_in_address,
	.size_ = sizeof(byte_class_built_in_address) / sizeof(Sce_Built_In_Label)
};

bool new_sce_bytes(Sce_Virtual_Memory * mem1, void * buffer_, size_t buffer_size, Sce_Label_Context_Heap_Table ** heap_, size_t *size_){
    Sce_Bytes * new_ = sce_speed_type_alloc(Sce_Bytes);
    if (!new_) return false;
    new_->buffer_ = buffer_;
    new_->idx_ = 0;
    new_->size_ = buffer_size;
    setting_object_gc_status(new_->object_status);
    if(!set_new_heap_memory_table(heap_, size_, new_, E_Sce_Run_Byte_Value)){
    	sce_speed_free(new_);
    	return false;
    }
    if(mem1) set_register_byte_value(*mem1, new_);
    return true;
}

#define sce_byte_to_value_argc_num 1
void sce_built_in_prefix(byte_to_bool)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_value_argc_num != argc) {
		ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_bool", argc, sce_byte_to_value_argc_num);
		return;
	}
	Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
	Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
	svr1 = sce_resolve_register_type(svr1);
	if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
		ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_bool", run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    if (req_sz_ > idx_ || sizeof(bool) > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,dst_->vm_error_status.throw_reg_, heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    bool res_;
    smart_memcpy_p(&res_, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, bool, 1);
    set_register_bool_value(*svrr, res_);
    access_svr_byvalue(*svr1)->idx_ += sizeof(bool);

}

void sce_built_in_prefix(byte_to_char)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_value_argc_num != argc) {
    	ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_char", argc, sce_byte_to_value_argc_num);
    	return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_char", run_value_type_str[svr1->sce_run_value.value_type]);
    	return;
    }
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    if (req_sz_ > idx_ || sizeof(uint8_t) > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,dst_->vm_error_status.throw_reg_, heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    uint8_t res_;
    smart_memcpy_p(&res_, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, uint8_t, 1);
    set_register_char_value(*svrr, res_);
    access_svr_byvalue(*svr1)->idx_ += sizeof(uint8_t);

}
void sce_built_in_prefix(byte_to_int)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_value_argc_num != argc) {
    	ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_int", argc, sce_byte_to_value_argc_num);
    	return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_int", run_value_type_str[svr1->sce_run_value.value_type]);
    	return;
    }
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    if (req_sz_ > idx_ || sizeof(int64_t) > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,dst_->vm_error_status.throw_reg_, heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    int64_t res_;
    smart_memcpy_p(&res_, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, int64_t, 1);
    set_register_int_value(*svrr, res_);
    access_svr_byvalue(*svr1)->idx_ += sizeof(int64_t);
    
}
void sce_built_in_prefix(byte_to_float)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_value_argc_num != argc) {
    	ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_float", argc, sce_byte_to_value_argc_num);
    	return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
    	ctx_class_module_support_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_, "to_float", run_value_type_str[svr1->sce_run_value.value_type]);
    	return;
    }
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    if (req_sz_ > idx_ || sizeof(float) > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,dst_->vm_error_status.throw_reg_, heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    float res_;
    smart_memcpy_p(&res_, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, float, 1);
    set_register_float_value(*svrr, res_);
    access_svr_byvalue(*svr1)->idx_ += sizeof(float);

}
void sce_built_in_prefix(byte_to_double)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_value_argc_num != argc) {
    	ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_double", argc, sce_byte_to_value_argc_num);
    	return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
    	ctx_class_module_support_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"to_double", run_value_type_str[svr1->sce_run_value.value_type]);
    	return;
    }
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    if (req_sz_ > idx_ || sizeof(double) > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,dst_->vm_error_status.throw_reg_, heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    double res_;
    smart_memcpy_p(&res_, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, double, 1);
    set_register_double_value(*svrr, res_);
    access_svr_byvalue(*svr1)->idx_ += sizeof(double);
}
#define sce_byte_to_string_argc_num 2

void sce_built_in_prefix(byte_to_string)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_){
    if (sce_byte_to_string_argc_num != argc) {
    	ctx_function_argc_failed(*dst_,  dst_->vm_error_status.throw_reg_,heap_, "to_string", argc, sce_byte_to_string_argc_num);
    	return;
    }
    Sce_Virtual_Register* svr1 = svrs_access_begin(svrs);
    Sce_Virtual_Register* svr2 = svrs_access_begin(svrs) + 1;
    Sce_Virtual_Register* svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!(is_svr_type(svr1, E_Sce_Run_Byte_Value))){
    	ctx_class_module_support_failed(*dst_,  dst_->vm_error_status.throw_reg_,heap_,"to_string", run_value_type_str[svr1->sce_run_value.value_type]);
    	return;
    }
    if(!(is_svr_type(svr2, E_Sce_Run_Int_Value))){
        ctx_class_module_support_failed(*dst_,  dst_->vm_error_status.throw_reg_,heap_,"to_string", run_value_type_str[svr2->sce_run_value.value_type]);
        return;
    }
    size_t idx_ = access_svr_byvalue(*svr1)->size_;
    size_t req_sz_ = access_svr_byvalue(*svr1)->idx_;
    int64_t raw_sz_ = access_svr_ivalue(*svr2);
    if(raw_sz_ < 0){
        ctx_index_range_failed(*dst_,  dst_->vm_error_status.throw_reg_,heap_,run_value_type_str[svr1->sce_run_value.value_type], req_sz_);
        return;
    }
    size_t ran_sz_ = (size_t)raw_sz_;
    if (req_sz_ > idx_ || sizeof(uint8_t) * ran_sz_ > idx_ - req_sz_) {
        ctx_index_range_failed(
            *dst_,
             dst_->vm_error_status.throw_reg_,heap_,
            run_value_type_str[svr1->sce_run_value.value_type],
            req_sz_
        );
        return;
    }
    U8_String_Buffers res_;
    init_u8_string_buffers(&res_, ran_sz_);
    smart_memcpy_p(res_.str__, (uint8_t *)access_svr_byvalue(*svr1)->buffer_ + req_sz_, uint8_t, ran_sz_);
    new_sce_string_heap(svrr, heap_, &res_);
    access_svr_byvalue(*svr1)->idx_ += ran_sz_;
}
