#ifndef SCE_BYTES_H_
#define SCE_BYTES_H_
#include "sce_ctx_heap.h"
#include "sce_run_vm.h"
#include "sce_built_in_functions.h"

typedef struct Sce_Bytes{
    void * buffer_;
    size_t size_;
    size_t idx_;
    Sce_Object_Status object_status;
}Sce_Bytes;
sce_si_strap void delete_sce_run_bytes(Sce_Bytes * byte_) {
	s_free(byte_->buffer_);	
}

bool new_sce_bytes(Sce_Virtual_Memory * mem1, void * buffer_, size_t buffer_size, Sce_Label_Context_Heap_Table ** heap_, size_t *size_);
void sce_built_in_prefix(byte_to_bool)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(byte_to_char)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(byte_to_int)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(byte_to_float)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(byte_to_double)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);
void sce_built_in_prefix(byte_to_string)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_Run_VM_Error_Status* dst_);

static Sce_Built_In_Label byte_class_built_in_address[] = {
	{.label_address = sce_byte_to_bool, .label_name = "to_bool"},
	{.label_address = sce_byte_to_char, .label_name = "to_char"},
	{.label_address = sce_byte_to_int, .label_name = "to_int"},
	{.label_address = sce_byte_to_float, .label_name = "to_float"},
	{.label_address = sce_byte_to_double, .label_name = "to_double"},
	{.label_address = sce_byte_to_string, .label_name = "to_string"},
};

static Sce_Built_In_Label_Table byte_class_built_in_table = {
	.label_ = byte_class_built_in_address,
	.size_ = sizeof(byte_class_built_in_address) / sizeof(Sce_Built_In_Label)
};

#endif