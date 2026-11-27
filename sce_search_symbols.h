#ifndef SCE_SEARCH_SYMBOLS_H_
#define SCE_SEARCH_SYMBOLS_H_
#include "sce_run_vm.h"
#include "sce_built_in_functions.h"
static Sce_VM_Object_Table* search_object_symbol(Sce_VM_Object_Table* obj_table, const uint8_t* name_) {

	while (obj_table) {
		if (simple_strcmp(obj_table->obj_name_, name_)) {
			return obj_table;
		}
		obj_table = obj_table->next_;
	}
	return NULL;
}

static Sce_VM_Symbol_Table* search_module_name(Sce_VM_Symbol_Table * vm_modules, const uint8_t * name_) {
	while (vm_modules) {

		if (simple_strcmp(vm_modules->module_name_, name_)) return vm_modules;
		vm_modules = vm_modules->next_;
	}
	return NULL;
}

static Sce_Built_In_Label* search_built_in_label_name(Sce_Built_In_Label_Table * built_in, const uint8_t* name_) {
	for (uint32_t i = 0; i < built_in->size_; ++i) {
		if (simple_strcmp((*(built_in->label_ + i)).label_name, name_)) return (built_in->label_ + i);
	}
	return NULL;
}



static Sce_Binary_Machine_Instructions * resolve_sce_override_label(Sce_VM_Overload_Label * ol_, size_t req_argc){
	size_t i_ = 0;
	while(i_ < ol_->count_){if(ol_[i_].label_address_->ope1 == req_argc) return ol_[i_].label_address_;++i_;}
	return NULL;
}

static bool override_search_label_name(Sce_VM_Overload_Label * vm_label, const uint8_t * name_) {
	
	if(simple_strcmp((*vm_label).label_address_->scope2, name_)) return true;
	return false;
}

static size_t search_label_name(Sce_VM_Label_Table * vm_label, const uint8_t * name_, ctx_error_t * res_) {
	size_t i = 0;
	while(i < vm_label->size_){
		if(override_search_label_name((vm_label->label_ + i), name_)) {
			*res_ = true;
			return i;
		}
		if((vm_label->label_ + i)->count_ == 0) {
			*res_ = false;
			return SIZE_MAX;
		}
		i += (vm_label->label_ + i)->count_;
	}
	*res_ = true;
	return SIZE_MAX;
}
static Sce_VM_Overload_Label * get_label_address(Sce_VM_Label_Table * vm_label, const uint8_t * name_) {
	ctx_error_t res_ = false;
	size_t l_off_ = search_label_name(vm_label, name_, &res_);
	if(l_off_ == SIZE_MAX || !res_) return NULL;
	return &vm_label->label_[l_off_];
}

#endif 