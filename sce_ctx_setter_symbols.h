#ifndef SCE_CTX_SETTER_SYMBOLS_H_
#define SCE_CTX_SETTER_SYMBOLS_H_
#include "sce_ctx_allocation.h"
#include "sce_search_symbols.h"
#include "sce_run_vm.h"
#include "sce_array_list.h"
#include "sce_stack_object.h"
#include "sce_strings.h"
void set_global_built_in_function(Sce_Run_VM_Context* sce_vm_context) ;
void set_global_label_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) ;
Sce_VM_Symbol_Table* get_module_symbol_table(Sce_Run_VM_Context* sce_vm_context, const uint8_t* name_) ;
Sce_VM_Label_Table* set_new_label_address_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* label_) ;
int set_new_local_label_vm_context(
	Sce_Run_VM_Context* vm_context,
	Sce_Binary_Machine_Instructions** sce_inst
) ;
void set_ope_label_sce_vm(Sce_Run_VM_Context* sce_vm_context) ;
ctx_error_t set_new_label_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) ;
void set_init_label_name_isce_vm(Sce_Run_VM_Context* sce_vm_context) ;
void set_global_init_label_name_isce_vm(Sce_Run_VM_Context* sce_vm_context) ;
Sce_Binary_Machine_Instructions *  set_new_label_vm_context_table(Sce_VM_Label_Table_Context **module_, Sce_Binary_Machine_Instructions*label_) ;
void set_label_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) ;
void set_module_name_sce_vm(Sce_Run_VM_Context* sce_vm_context) ;
Sce_Binary_Machine_Instructions* set_start_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_VM_Symbol_Table* module_) ;
Sce_Binary_Machine_Instructions *  set_new_init_label_vm_context_table(Sce_VM_Label_Table_Context **module_, Sce_Binary_Machine_Instructions*label_) ;
#endif 
