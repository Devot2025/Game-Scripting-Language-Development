#include "sce_ctx_setter_symbols.h"
#include "sce_ir.h"

#include "sce_runtuime_gc.h"
#include "sce_module_call.h"
void set_global_built_in_function(Sce_Run_VM_Context* sce_vm_context) {
	acs_ctx_to_root(*sce_vm_context).built_in_table.label_ = built_in_address;
	acs_ctx_to_root(*sce_vm_context).built_in_table.size_ = 1;
}
void set_global_label_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) {
	Sce_VM_Symbol_Table * symbol_ = &acs_ctx_to_root(*sce_vm_context);
	ctx_error_t res_ = false;
	size_t offset_ = search_label_name(&acs_run_ctx_to_cbytes(*sce_vm_context),&symbol_->label_table_, acs_run_ctx_cbyte_to_inst(*sce_vm_context), &res_);
	if(!res_) return;
	if(offset_ != SIZE_MAX){
		Sce_VM_Overload_Label * new_ = smart_realloc(Sce_VM_Overload_Label, symbol_->label_table_.label_, symbol_->label_table_.size_ + 1);
		if(!new_) goto Alloc_Label;
		size_t shift_ = symbol_->label_table_.size_ - (offset_ + 1);
		Sce_VM_Overload_Label tmp_ = new_[offset_ + 1];
		for(size_t i = 0; i < shift_; ++i){
			Sce_VM_Overload_Label tmp1_ = new_[offset_ + i + 2];
			new_[offset_ + i + 2] = tmp_;
			tmp_ = tmp1_;
		}
		(new_ + offset_ + 1)->label_address_ = sce_vm_context->vm_ctx_->inst_;
		smart_memset_0(&(new_+offset_+1)->label_expect, Sce_VM_Label_Expect, 0);
		(new_ + offset_ + 1)->count_ = 0;
		(new_ + offset_)->count_++;
		symbol_->label_table_.label_ = new_;
		symbol_->label_table_.size_++;

	}
	else{
		Sce_VM_Overload_Label * new_ = smart_realloc(Sce_VM_Overload_Label, symbol_->label_table_.label_, symbol_->label_table_.size_ + 1);
		if(!new_)  goto Alloc_Label;
		new_[symbol_->label_table_.size_].label_address_ = sce_vm_context->vm_ctx_->inst_;
		smart_memset_0(&(new_+symbol_->label_table_.size_)->label_expect, Sce_VM_Label_Expect, 0);

		new_[symbol_->label_table_.size_++].count_ = 1;

		symbol_->label_table_.label_ = new_;
	}
	return;
	Alloc_Label:
	access_vm_ctx_for_throw(
        ctx_memory_allocation_failed,
            *sce_vm_context);

	/*
	Sce_Binary_Machine_Instructions** vm_label = smart_realloc(Sce_Binary_Machine_Instructions*, sce_vm_context->root_symbol.label_table_.label_address_, sce_vm_context->root_symbol.label_table_.size_ + 1);
	if(!vm_label) {
		return;
	}

	vm_label[sce_vm_context->root_symbol.label_table_.size_++] = sce_vm_context->inst_;
	sce_vm_context->root_symbol.label_table_.label_address_ = vm_label;

	
	
	
	
	return;
    */
}
Sce_VM_Symbol_Table* get_module_symbol_table(Sce_Run_VM_Context* sce_vm_context, const uint8_t* name_) {

	Sce_VM_Symbol_Table* module_;
	if (
		sce_vm_context->now_vm_symbol_ &&
		sce_vm_context->now_vm_symbol_->module_name_ &&
		u8simple_strcmp(sce_vm_context->now_vm_symbol_->module_name_, name_)
		) {
		module_ = sce_vm_context->now_vm_symbol_;
	}
	else {

		module_ = search_module_name(
			sce_vm_context->vm_symbol_, name_
		);
	}
	return module_;
}
bool set_new_label_address_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* label_) {
	run_vm_context_symbol(vm_context);
	vm_context->now_vm_symbol_->u_label_address_ = label_;
	return true;
}

int set_new_local_label_vm_context(
	Sce_Run_VM_Context* vm_context,
	Sce_Binary_Machine_Instructions** sce_inst
) {
	Sce_Binary_Machine_Instructions* begin = access_run_vm_ctx_to_bytecode(*vm_context).instructions;
	if (!begin || !access_run_vm_ctx_to_bytecode(*vm_context).count) return -2;
	Sce_Binary_Machine_Instructions * inst_ = (*sce_inst)->ope2 == NORMAL_LLABEL_OPE_IDX ? (*sce_inst + (*sce_inst)->ope1) : (*sce_inst - (*sce_inst)->ope1);
	size_t pos_ = (size_t)(inst_ - begin);
	if (pos_ >= access_run_vm_ctx_to_bytecode(*vm_context).count) return -2;
	Sce_Binary_Machine_Instructions* target = inst_; 
	if (
		target->sce_bmr_code != E_SCE_BINARY_INST_LLABEL__ ||
		target->ope2 != pos_) return -2;
	Sce_Virtual_Register* comparison = get_svr(vm_context, SCE_VIRTUAL_REGISTER_CMP_RETURN);
	if (!comparison || comparison->sce_run_value.value_type != E_Sce_Run_Bool_Value) return -3;
	if (!access_svr_bvalue(*comparison)) {
		*sce_inst = ++target;
		return 1;
	}
	return 3;
}
ctx_error_t set_new_label_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) {

	if ((*sce_inst)->ope2 <= UNSIGNED_NORMAL_LLABEL_OPE_IDX) return set_new_local_label_vm_context(vm_context, sce_inst);
	if (is_sce_inst_ope_unique_label((*sce_inst), START_LLABEL_OPE_IDX)) {
		Sce_Binary_Machine_Instructions *label_ = resolve_phase_label_instructions(get_label_address(&acs_run_ctx_to_cbytes(*vm_context),&vm_context->now_vm_symbol_->label_table_, cast_to_sce_str_prefix start_label));
		if (!set_new_label_address_vm_context(vm_context, label_)) return -1;
		return 2;
	}
	if (is_sce_inst_ope_unique_label((*sce_inst), MAIN_LLABEL_OPE_IDX)) {
		
		Sce_Binary_Machine_Instructions *label_ = resolve_phase_label_instructions(get_label_address(&acs_run_ctx_to_cbytes(*vm_context),&vm_context->now_vm_symbol_->label_table_,cast_to_sce_str_prefix main_label));
		if (!set_new_label_address_vm_context(vm_context, label_)) return -1;

		return 2;
	}
	else if (is_sce_inst_ope_unique_label((*sce_inst), END_LLABEL_OPE_IDX)) {
		Sce_Binary_Machine_Instructions *label_ = resolve_phase_label_instructions(get_label_address(&acs_run_ctx_to_cbytes(*vm_context),&vm_context->now_vm_symbol_->label_table_,cast_to_sce_str_prefix end_label));
		if (!set_new_label_address_vm_context(vm_context, label_)) return -1;
		return 2;
	}
	else if (is_sce_inst_ope_unique_label((*sce_inst), EXIT_LLABEL_OPE_IDX)) {
		if(acs_ctx_to_ctx_status(*vm_context).label_context_->next_){
			restoration_check_event_ctx(vm_context, sce_inst);
			return 3;
		}
		run_vm_context_symbol(vm_context);
		return 2;
	}
	else if (is_sce_inst_ope_unique_label((*sce_inst), NEXT_LLABEL_OPE_IDX)) {
		vm_context->now_vm_symbol_->module_counter_++;
		run_vm_context_symbol(vm_context);	
		return 2;
	}
	return -2;
}
void set_init_label_name_isce_vm(Sce_Run_VM_Context* sce_vm_context) {
	sce_vm_context->vm_symbol_->init_label_ = sce_vm_context->vm_ctx_->inst_ + 1;
}

void set_global_init_label_name_isce_vm(Sce_Run_VM_Context* sce_vm_context) {
	acs_ctx_to_root(*sce_vm_context).init_label_ = sce_vm_context->vm_ctx_->inst_ + 1;
}

Sce_Binary_Machine_Instructions *  set_new_label_vm_context_table(Sce_VM_Label_Table_Context **module_, Sce_Const_Byte * bytes_, Sce_Binary_Machine_Instructions*label_) {
	Sce_VM_Label_Table_Context* table_ctx = smart_malloc(Sce_VM_Label_Table_Context, 1);
	if (!table_ctx) return NULL;
	table_ctx->next_ = *module_;
	table_ctx->label_address_ = label_;
	table_ctx->name_ = access_inst_symbol_type(bytes_->c_bytes_, *label_);
	(*module_) = table_ctx;
	return label_;
}

Sce_Binary_Machine_Instructions *  set_new_init_label_vm_context_table(Sce_VM_Label_Table_Context **module_, Sce_Binary_Machine_Instructions*label_) {
	Sce_VM_Label_Table_Context* table_ctx = smart_malloc(Sce_VM_Label_Table_Context, 1);
	if (!table_ctx) return NULL;
	table_ctx->next_ = *module_;
	table_ctx->label_address_ = label_;
	table_ctx->name_ = NULL;
	table_ctx->stack_point = table_ctx->stack_point_ = 0;
	(*module_) = table_ctx;
	return label_;
}

void set_label_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) {
	Sce_VM_Symbol_Table * symbol_ = sce_vm_context->vm_symbol_;
	ctx_error_t res_ = false;
	size_t offset_ = search_label_name(&acs_run_ctx_to_cbytes(*sce_vm_context),&symbol_->label_table_, acs_run_ctx_cbyte_to_inst(*sce_vm_context), &res_);
	if(!res_){
		return;
	}
	if(offset_ != SIZE_MAX){
		
		
		Sce_VM_Overload_Label * new_ = smart_realloc(Sce_VM_Overload_Label, symbol_->label_table_.label_, symbol_->label_table_.size_ + 1);

		if(!new_) goto Alloc_Label;
		size_t shift_ = symbol_->label_table_.size_ - (offset_ + 1);
		Sce_VM_Overload_Label tmp_ = new_[offset_ + 1];

		for(size_t i = 0; i < shift_; ++i){
			Sce_VM_Overload_Label tmp1_ = new_[offset_ + i + 2];
			new_[offset_ + i + 2] = tmp_;
			tmp_ = tmp1_;
		}

		(new_ + offset_ + 1)->label_address_ = sce_vm_context->vm_ctx_->inst_;
		(new_ + offset_ + 1)->count_ = 0;
		smart_memset_0(&(new_+offset_+1)->label_expect, Sce_VM_Label_Expect, 0);
		(new_ + offset_)->count_++;
		symbol_->label_table_.label_ = new_;
		symbol_->label_table_.size_++;
		
	}
	else{
		Sce_VM_Overload_Label * new_ = smart_realloc(Sce_VM_Overload_Label, symbol_->label_table_.label_, symbol_->label_table_.size_ + 1);
		if(!new_)  goto Alloc_Label;
		new_[symbol_->label_table_.size_].label_address_ = sce_vm_context->vm_ctx_->inst_;
		smart_memset_0(&(new_+symbol_->label_table_.size_)->label_expect, Sce_VM_Label_Expect, 0);

		new_[symbol_->label_table_.size_++].count_ = 1;
		symbol_->label_table_.label_ = new_;
		
		
		
		
	}

	return;

	Alloc_Label:
	
	access_vm_ctx_for_throw(
        ctx_memory_allocation_failed,
            *sce_vm_context);

	/*
	ctx_built_in_redefine_failed(
		sce_vm_context->ctx_status.vm_error_status,
		sce_vm_context->vm_symbol_->module_name_,
		sce_vm_context->vm_ctx_->inst_->scope2
	);
	*/
}

void set_ope_label_sce_vm(Sce_Run_VM_Context* sce_vm_context) {
	uint32_t ope1 = sce_vm_context->vm_ctx_->inst_->ope1;
	uint8_t * ope2 = acs_run_ctx_cbyte_to_inst(*sce_vm_context);
	Sce_VM_Symbol_Table * symbol_ = sce_vm_context->vm_symbol_;
	Sce_VM_Overload_Label * ol_ = get_label_address(&acs_run_ctx_to_cbytes(*sce_vm_context),&symbol_->label_table_, ope2);
	Sce_Binary_Machine_Instructions * offset_ = resolve_sce_override_label(ol_, 2);
	if(!offset_) return;
	Sce_Override_Operator_Label_Table * ool_ = smart_malloc(Sce_Override_Operator_Label_Table, 1);
	if(!ool_) return;
	ool_->label_address_ = offset_;
	ool_->ope_ = ope1;
	ool_->next_ = symbol_->ope_label_table_;
	symbol_->ope_label_table_ = ool_;
}

void set_module_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) {

	Sce_VM_Symbol_Table* vm_module = search_module_name(
		sce_vm_context->vm_symbol_, 
		acs_run_ctx_cbyte_to_inst(*sce_vm_context)
		//sce_vm_context->vm_ctx_->inst_->scope2
		);
	if (!vm_module) {
		Sce_VM_Symbol_Table* new_vm_module = smart_calloc(
			Sce_VM_Symbol_Table,
			1
		);
		if (!new_vm_module)return;
		new_vm_module->module_name_ = acs_run_ctx_cbyte_to_inst(*sce_vm_context);//sce_vm_context->vm_ctx_->inst_->scope2;
		if (!new_vm_module->module_name_) {
			s_free(new_vm_module);
					
			
			access_vm_ctx_for_throw(
				ctx_memory_allocation_failed,
					*sce_vm_context);


			return;
		}

		new_vm_module->next_ = sce_vm_context->vm_symbol_;
		sce_vm_context->vm_symbol_ = new_vm_module;
	}
	else {
		
			access_vm_ctx_for_throw(
				ctx_event_name_failed,
					*sce_vm_context,
		acs_run_ctx_cbyte_to_inst(*sce_vm_context));

	}
}

Sce_Binary_Machine_Instructions* set_start_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_VM_Symbol_Table* module_) {
	if (!module_->label_table_.size_) return NULL;
	if (module_->u_label_address_) {
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_ = smart_malloc(Sce_VM_Label_Table_Context, 1);
		if(!acs_ctx_to_ctx_status(*sce_vm_context).label_context_) return NULL;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_->label_address_ = module_->u_label_address_;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_->next_ = NULL;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_->stack_point = 0;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_->stack_point_ = 0;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_->name_ = acs_run_ctx_cbyte_ext_inst(*sce_vm_context, *module_->u_label_address_);
		return module_->u_label_address_ + 1;
	}
	ctx_error_t res_ = false;
	Sce_Binary_Machine_Instructions* label_ = resolve_phase_label_instructions(get_label_address(&acs_run_ctx_to_cbytes(*sce_vm_context),&module_->label_table_,cast_to_sce_str_prefix start_label));

	if (!label_ && !res_) return NULL;
	
	Sce_VM_Label_Table_Context* table_ctx = smart_malloc(Sce_VM_Label_Table_Context, 1);
	if (!table_ctx) return NULL;
	table_ctx->next_ = acs_ctx_to_ctx_status(*sce_vm_context).label_context_;

	table_ctx->label_address_ = label_;
	table_ctx->stack_point = 0;

	table_ctx->stack_point_ = 0;
	table_ctx->name_ = acs_run_ctx_cbyte_ext_inst(*sce_vm_context, *label_);
	acs_ctx_to_ctx_status(*sce_vm_context).label_context_ = table_ctx;
	sce_vm_context->now_vm_symbol_ = module_;
	
	return label_ + 1;
}
