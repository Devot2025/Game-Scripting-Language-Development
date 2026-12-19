#ifndef SCE_RUN_VM_HELPER_H_
#define SCE_RUN_VM_HELPER_H_
#include "sce_run_vm.h"
#define check_global_module_name(str1) u8simple_strcmp(str1, global_label)
#define get_global_module_symbol_table(run_vm_ctx___) &(run_vm_ctx___).vm_ctx_->root_symbol_
#define access_run_vm_ctx_to_bytecode(run_vm_ctx___) (run_vm_ctx___).vm_ctx_->bytecode_
#define acs_run_ctx_to_cbyte(run_vm_ctx___) access_run_vm_ctx_to_bytecode(run_vm_ctx___).bytes.c_bytes_
#define acs_run_ctx_to_cbytes(run_vm_ctx___) access_run_vm_ctx_to_bytecode(run_vm_ctx___).bytes
#define acs_run_ctx_cbyte_to_inst(run_vm_ctx___) access_inst_symbol_type(access_run_vm_ctx_to_bytecode(run_vm_ctx___).bytes.c_bytes_, *(run_vm_ctx___).vm_ctx_->inst_)
#define acs_run_ctx_cbyte_ext_inst(run_vm_ctx___, inst___) access_inst_symbol_type(access_run_vm_ctx_to_bytecode(run_vm_ctx___).bytes.c_bytes_, inst___)
#define acs_ctx_to_root(run_vm_ctx___) (run_vm_ctx___).vm_ctx_->root_symbol_
#define acs_ctx_to_thread(run_vm_ctx___) (run_vm_ctx___).vm_ctx_->thread_
#define acs_ctx_to_ctx_status(run_vm_ctx___) (run_vm_ctx___).ctx_status

#define access_vm_ctx_svr(vm_ctx, svr_idx) (vm_ctx).svrs_.svr[svr_idx]
#define access_vm_ctx_svrr(vm_ctx) (vm_ctx).svrs_.svr[SCE_VIRTUAL_REGISTER_RETURN]
#define access_vm_ctx_for_throw(throw_define___,vm_ctx___, ...) throw_define___((vm_ctx___).ctx_status, (vm_ctx___).ctx_status.vm_error_status.throw_reg_, (vm_ctx___).c_heap.h_table_ + (vm_ctx___).c_heap.size_ - 1, ##__VA_ARGS__)

#define eqaul_now_ctx_global(ctx_) &(ctx_).now_vm_symbol_->global_field == (ctx_).now_vm_symbol_->label_context
#define access_vm_ctx_label_heap_(ctx_) (*(((ctx_).c_heap.h_table_ + (ctx_).c_heap.size_ - 1))).heap_
#define access_vm_ctx_label_heaps_(ctx_) (*(((ctx_).c_heap.h_table_ + (ctx_).c_heap.size_ - 1)))
#define is_svr_type(srv_ptr, type) (srv_ptr->sce_run_value.value_type == type)
#define access_svr_value(svr) (svr).sce_run_value
#define cast_acs_svr_iv_to_size(svr) ((size_t)access_svr_value(svr).bv_.ivalue)
#define cast_acs_svr_iv_to_u32_t(svr) ((uint32_t)access_svr_value(svr).bv_.ivalue)

#define access_svr_value_type(svr) (svr).sce_run_value.value_type
#define access_svr_mvalue(svr) (access_svr_value(svr).rv_.mvalue)
#define access_svr_vvalue(svr) (access_svr_value(svr).bv_.vvalue)
#define access_svr_bvalue(svr) (access_svr_value(svr).bv_.bvalue)
#define access_svr_cvalue(svr) (access_svr_value(svr).bv_.cvalue)
#define access_svr_ivalue(svr) (access_svr_value(svr).bv_.ivalue)
#define access_svr_fvalue(svr) (access_svr_value(svr).bv_.fvalue)
#define access_svr_dvalue(svr) (access_svr_value(svr).bv_.dvalue)
#define access_svr_ssvalue(svr) (access_svr_value(svr).cv_.ssvalue->string_object)
#define access_svr_sssvalue(svr) (access_svr_value(svr).cv_.ssvalue)
#define access_svr_byvalue(svr) (access_svr_value(svr).cv_.byvalue)
#define access_svr_sbovalue(svr) (access_svr_value(svr).sv_.sbovalue)
#define access_svr_vevalue(svr) (access_svr_value(svr).sv_.vevalue)
#define access_svr_ceovalue(svr) (access_svr_value(svr).sv_.ceovalue)
#define access_svr_feovalue(svr) (access_svr_value(svr).sv_.feovalue)
#define access_svr_v2value(svr) (access_svr_value(svr).gv_.v2value)
#define access_svr_v3value(svr) (access_svr_value(svr).gv_.v3value)
#define access_svr_v4value(svr) (access_svr_value(svr).gv_.v4value)
#define access_svr_qvalue(svr) (access_svr_value(svr).gv_.qvalue)
#define access_svr_stvalue(svr) (access_svr_value(svr).cv_.stvalue)
#define access_svr_lavalue(svr) (access_svr_value(svr).cv_.lavalue)
#define access_svr_fovalue(svr) (access_svr_value(svr).rv_.fovalue)
#define access_svr_ffvalue(svr) (access_svr_value(svr).rv_.ffvalue)
#define access_svr_thvalue(svr) (access_svr_value(svr).rv_.thvalue)
#define access_svr_blvalue(svr) (access_svr_value(svr).rv_.blvalue)
#define access_svr_lvalue(svr) (access_svr_value(svr).rv_.lvalue)
#define access_svr_cmvalue(svr) (access_svr_value(svr).rv_.cmvalue)
#define access_svr_nvalue(svr) (access_svr_value(svr).rv_.nvalue)
#define access_svr_dlvalue(svr) (access_svr_value(svr).rv_.dlvalue)
#define access_svr_sszvalue(svr) (access_svr_value(svr).rv_.sszvalue)
#define access_svr_const_mem(svr) (access_svr_value(svr).rv_.cmvalue)
#define access_svr_cvvalue(svr) (access_svr_value(svr).av_.cvvalue)
#define access_svr_cbvalue(svr) (access_svr_value(svr).av_.cbvalue)
#define access_svr_ccvalue(svr) (access_svr_value(svr).av_.ccvalue)
#define access_svr_civalue(svr) (access_svr_value(svr).av_.civalue)
#define access_svr_cfvalue(svr) (access_svr_value(svr).av_.cfvalue)
#define access_svr_cdvalue(svr) (access_svr_value(svr).av_.cdvalue)

#define access_svr_const_mem_func(svr, dst, sts) access_svr_const_mem(svr)->mem_func(access_svr_const_mem(svr)->value_, dst, sts)
#define reflesh_ctx_general_memory(ctx__) memset((ctx__).svrs_.svr, 0, sizeof((ctx__).svrs_.svr))
#define set_register_value_basic(reg__, acc_v__, v__, tv___, t__) ((reg__).sce_run_value.value_type = t__, (reg__).sce_run_value.tv___.acc_v__ = v__)
#define set_register_value_basic_tmp(reg__, acc_v__, v__, t__) ((reg__).sce_run_value.value_type = t__, (reg__).sce_run_value.acc_v__ = v__)
#define set_register_virtual_value(reg__) set_register_value_basic(reg__, vvalue, NULL, bv_, E_Sce_Run_Virtual_Value)
#define set_register_bool_value(reg__, vb__) set_register_value_basic(reg__, bvalue, vb__, bv_, E_Sce_Run_Bool_Value)
#define set_register_int_value(reg__, vb__) set_register_value_basic(reg__, ivalue, vb__, bv_, E_Sce_Run_Int_Value)
#define set_register_char_value(reg__, vb__) set_register_value_basic(reg__, cvalue, vb__, bv_, E_Sce_Run_Char_Value)
#define set_register_float_value(reg__, vb__) set_register_value_basic(reg__, fvalue, vb__, bv_, E_Sce_Run_Float_Value)
#define set_register_double_value(reg__, vb__) set_register_value_basic(reg__, dvalue, vb__, bv_, E_Sce_Run_Double_Value)
#define set_register_string_value(reg__, vb__) set_register_value_basic(reg__, ssvalue, vb__, cv_, E_Sce_Run_String_Value)
#define set_register_vector3_value(reg__, vb__) set_register_value_basic(reg__, v3value, vb__, gv_, E_Sce_Run_Vector3_Value)
#define set_register_byte_value(reg__, vb__) set_register_value_basic(reg__, byvalue, vb__, cv_,  E_Sce_Run_Byte_Value)
#define cast_register_cvalue(reg___) (uint8_t)reg__
#define cast_register_ivalue(reg___) (int64_t)reg___
#define cast_register_fvalue(reg___) (float)reg___
#define cast_register_dvalue(reg___) (double)reg___
#define is_svr_value_type(svr, type) ((svr).sce_run_value.value_type == type)
#define get_svr_ivalue(svr) (svr).sce_run_value.ivalue
#define sce_resolve_register_type(svrs__) svrs__->sce_run_value.value_type == E_Sce_Run_Mem_Value ? svrs__->sce_run_value.rv_.mvalue : svrs__
#define sce_resolve_builtin_register_type(svrs__)\
svrs__->sce_run_value.value_type == E_Sce_Run_Const_Member_Value ?\
svrs__->sce_run_value.rv_.cmvalue->mem_func(svrs__->sce_run_value.rv_.cmvalue, svrs__, BUILT_IN_MEMBERS_GETTER_STATUS) : BUILT_IN_MEMBERS_PROCCESS_STATUS
#define svrs_access_begin(svrs__) (svrs__ + 1)
#define svrs_calc(svr1_, svr2_, ope1_) svr1_ ope1_ svr2_
#define is_sce_inst_ope_unique_label(sce_inst____, LABEL_IDX____) ((sce_inst____)->ope2 == LABEL_IDX____)
#define new_array_virtual_memory(array_, n__) (array_->mem_ = smart_malloc(Sce_Virtual_Memory, n__), array_->size_ = n__, array_->mem_ == NULL)
#define new_zero_size_array_virtual_memory(array_) new_array_virtual_memory(array_, 1)
#define sce_const_memory_setter_specific_operation(dst___, process___, normal_process___)\
do{\
	if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Member_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		(dst___).sce_run_value.rv_.cmvalue->mem_func((dst___).sce_run_value.rv_.cmvalue, &tmp_, BUILT_IN_MEMBERS_SETTER_STATUS);\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Null_Value) {\
		BUILT_IN_MEMBERS_PROCCESS_STATUS;\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Virtual_Value) {\
		set_register_virtual_value(dst___);		\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Bool_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		ctx_error_t st_;\
		sce_cast_to_bool(access_svr_cbvalue(tmp_), &st_, &dst___);\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Char_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		ctx_error_t st_;\
		sce_cast_to_char(access_svr_ccvalue(tmp_) , &st_, &dst___);\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Int_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		ctx_error_t st_;\
		sce_cast_to_int(access_svr_civalue(tmp_) , &st_, &dst___);\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Float_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		ctx_error_t st_;\
		sce_cast_to_float(access_svr_cfvalue(tmp_), &st_, &dst___);\
	}\
	else if((dst___).sce_run_value.value_type == E_Sce_Run_Const_Double_Value) {\
		Sce_Virtual_Memory tmp_;\
		process___\
		ctx_error_t st_;\
		sce_cast_to_double(access_svr_cdvalue(tmp_), &st_, &dst___);\
	}\
	else normal_process___\
}while(0)

/***RESOLVED SETTING LABEL*/
#define GLOBAL_LABEL (0x1 << 0x0)
#define LOCAL_LABEL (0x1 << 0x1)
#define INIT_FINISHED   (0x1 << 0x2)
/**TYPE DEFINED*/
static uint8_t bool_false_string[] sce_no_used_attribute = "false";
static uint8_t bool_true_string[] sce_no_used_attribute = "true";
static uint8_t virtual_string[] sce_no_used_attribute = "virtual";
typedef char sce_vm_ope_min_t;
#ifdef SCE_FLOAT_OLD_CHECK
#if FLT_RADIX == 2 && FLT_MANT_DIG == 24 && FLT_MAX_EXP == 128
static const union {
	float gf_____;
	uint32_t gi_____;
} global_inf = {
		.gi_____ = 0x7F800000U
};
#else
#error __FILE__" : Unsupported float format"
#endif
#define is_sce_fvalue_inf(a_) ((a_ == global_inf.gf_____) || (a_ == -global_inf.gf_____))
#else
#define is_sce_fvalue_inf(a_) (a_ > FLT_MAX || a_ < -FLT_MAX)
#endif

#define IS_ERROR_CALC_VALUE 0
#define IS_CALC_VALUE 1
#define IS_VIRTUAL_CALC_VALUE 1
#define IS_STRING_CALC_VALUE 2
#define IS_OBJECT_CALC_VALUE 3
_EXTERN_C_BEGIN_

int is_calc_value_sce_memory(Sce_Virtual_Memory* svr1);
void run_sce_vm_context_basic(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
void sce_cast_to_bool(bool* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem);
void sce_cast_to_char(uint8_t* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem);
void sce_cast_to_int(int64_t* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem);
void sce_cast_to_float(float* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem);
void sce_cast_to_double(double* dst_, ctx_error_t * res_, Sce_Virtual_Memory * mem);

bool resolve_sce_read_const_memory_type_basic(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst,  ctx_error_t * st);
bool resolve_sce_write_const_memory_type_basic(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst, ctx_error_t * st_);


sce_si_strap bool resolve_sce_write_const_memory_type(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst, ctx_error_t * st_) {
	return resolve_sce_write_const_memory_type_basic(src_, sce_resolve_register_type(dst), st_);
}
sce_si_strap bool resolve_sce_read_const_memory_type(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst,  ctx_error_t * st) {
	return resolve_sce_read_const_memory_type_basic(src_, sce_resolve_register_type(dst), st);
}
bool access_sce_const_memory_type(Sce_Virtual_Memory* src_, Sce_Virtual_Memory* dst, uint32_t status_, ctx_error_t * st_);
ctx_error_t resolve_sce_const_memory_type(Sce_Virtual_Memory* src_);sce_si_strap sce_vm_ope_min_t cmp_value_type(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	if (svr1->sce_run_value.value_type == svr2->sce_run_value.value_type) return 0;
	if (svr1->sce_run_value.value_type > svr2->sce_run_value.value_type) return 1;
	return 2;
}
sce_si_strap uint8_t* get_svr_value_to_str_(bool* is_ref, uint32_t* size_, Sce_Virtual_Register* svr, Sce_Run_Value_Type * type_) {
	*type_ = svr->sce_run_value.value_type;
	if (is_svr_value_type(*svr, E_Sce_Run_String_Value)) {
		uint8_t* dst_ = access_svr_ssvalue(*svr).str__;
		*size_ = access_svr_ssvalue(*svr).index__;
		*is_ref = true;
		return dst_;
	}
	else if (is_svr_value_type(*svr, E_Sce_Run_Obj_Value)) return NULL;
	else if (is_svr_value_type(*svr, E_Sce_Run_Mem_Value)) {  return NULL; }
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
		static uint8_t true_value[] = "true";
		static uint8_t false_value[] = "false";
		uint8_t* value = access_svr_bvalue(*svr) ? true_value : false_value;
		*size_ = access_svr_bvalue(*svr) ? 4 : 5;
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
uint8_t* get_svr_value_to_str(bool* is_ref, uint32_t* size_, Sce_Virtual_Register* svr);
sce_si_strap Sce_Binary_Machine_Instructions * resolve_phase_label_instructions(Sce_VM_Overload_Label * override_) {return override_ && override_->count_ == 1 ? override_->label_address_ : NULL;}
//static Sce_Binary_Machine_Instructions * resolve_phase_label_instructions(Sce_VM_Overload_Label * override_) {return override_ && override_->count_ == 1 ? override_->label_address_ : NULL;}
void sce_rflush(FILE * fp);
sce_si_strap int sce_putchar_call(FILE * file, int sep_c) {
	int i = fgetc(file);
	if (i == sep_c) return 0;
	if (i == EOF) return 0;
	return i;
}
_EXTERN_C_END_
#endif 
