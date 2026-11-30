#ifndef SCE_RUN_VM_HELPER_H_
#define SCE_RUN_VM_HELPER_H_
#include "sce_run_vm.h"
#define check_global_module_name(str1) simple_strcmp(str1, global_label)
#define get_global_module_symbol_table(run_vm_ctx___) &(run_vm_ctx___).vm_ctx_->root_symbol_
#define access_run_vm_ctx_to_bytecode(run_vm_ctx___) (run_vm_ctx___).vm_ctx_->bytecode_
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
#define access_svr_v3value(svr) (access_svr_value(svr).gv_.v3value)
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
#define is_svr_value_type(svr, type) (svr).sce_run_value.value_type == type
#define get_svr_ivalue(svr) (svr).sce_run_value.ivalue
#define sce_resolve_register_type(svrs__) svrs__->sce_run_value.value_type == E_Sce_Run_Mem_Value ? svrs__->sce_run_value.rv_.mvalue : svrs__
#define sce_resolve_builtin_register_type(svrs__)\
svrs__->sce_run_value.value_type == E_Sce_Run_Const_Member_Value ?\
svrs__->sce_run_value.rv_.cmvalue->mem_func(svrs__->sce_run_value.rv_.cmvalue, svrs__, BUILT_IN_MEMBERS_GETTER_STATUS) : BUILT_IN_MEMBERS_PROCCESS_STATUS
#define svrs_access_begin(svrs__) (svrs__ + 1)
#define svrs_calc(svr1_, svr2_, ope1_) svr1_ ope1_ svr2_
#define sce_type_switch_field_statement(state1, state2, state3, state4, state5, state6, state7, state8, state9, state10)\
case E_Sce_Run_Null_Value: state1 \
case E_Sce_Run_Virtual_Value: state2 \
case E_Sce_Run_Bool_Value: state3 \
case E_Sce_Run_Char_Value: state4 \
case E_Sce_Run_Int_Value: state5 \
case E_Sce_Run_Float_Value: state6 \
case E_Sce_Run_Double_Value: state7 \
case E_Sce_Run_String_Value: state8 \
case E_Sce_Run_Obj_Value: state9 \
case E_Sce_Run_Mem_Value: state10 
#define is_sce_inst_ope_unique_label(sce_inst____, LABEL_IDX____) ((sce_inst____)->ope2 == LABEL_IDX____)

#define new_array_virtual_memory(array_, n__) (array_->mem_ = smart_malloc(Sce_Virtual_Memory, n__), array_->size_ = n__, (bool)array_->mem_)
#define new_zero_size_array_virtual_memory(array_) new_array_virtual_memory(array_, 1)
#define GLOBAL_LABEL (0x1 << 0x0)
#define LOCAL_LABEL (0x1 << 0x1)
#define INIT_FINISHED   (0x1 << 0x2)
static const uint8_t bool_false_string[] = "false";
static const uint8_t bool_true_string[] = "true";
static const uint8_t virtual_string[] = "virtual";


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

_EXTERN_C_BEGIN_
#define IS_ERROR_CALC_VALUE 0
#define IS_CALC_VALUE 1
#define IS_VIRTUAL_CALC_VALUE 1
#define IS_STRING_CALC_VALUE 2
#define IS_OBJECT_CALC_VALUE 3
static inline int is_calc_value_sce_memory(Sce_Virtual_Memory* svr1) {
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
typedef char sce_vm_ope_min_t;
void run_sce_vm_context_basic(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst);
sce_si_strap sce_vm_ope_min_t cmp_value_type(Sce_Virtual_Memory* svr1, Sce_Virtual_Memory* svr2) {
	if (svr1->sce_run_value.value_type == svr2->sce_run_value.value_type) return 0;
	if (svr1->sce_run_value.value_type > svr2->sce_run_value.value_type) return 1;
	return 2;
}
static uint8_t* get_svr_value_to_str_(bool* is_ref, uint32_t* size_, Sce_Virtual_Register* svr, Sce_Run_Value_Type * type_) {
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
static uint8_t* get_svr_value_to_str(bool* is_ref, uint32_t* size_, Sce_Virtual_Register* svr) {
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
		static uint8_t true_value[] = "true";
		static uint8_t false_value[] = "false";
		uint8_t* value = access_svr_bvalue(*svr) ? true_value : false_value;
		*size_ = access_svr_bvalue(*svr)? 4 : 5;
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

static Sce_Binary_Machine_Instructions * resolve_phase_label_instructions(Sce_VM_Overload_Label * override_) {return override_ && override_->count_ == 1 ? override_->label_address_ : NULL;}
//static Sce_Binary_Machine_Instructions * resolve_phase_label_instructions(Sce_VM_Overload_Label * override_) {return override_ && override_->count_ == 1 ? override_->label_address_ : NULL;}

static int sce_putchar_call(FILE * file, int sep_c) {
	int i = fgetc(file);
	if (i == sep_c) return 0;
	if (i == EOF) return 0;

	return i;
}
_EXTERN_C_END_
#endif 
