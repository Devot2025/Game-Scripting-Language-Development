#ifndef SCE_MODULE_CALL_H_
#define SCE_MODULE_CALL_H_
#include "sce_run_vm_helper.h"
#include "sce_search_symbols.h"
#include "sce_built_in_functions.h"
#include "sce_ctx_setter_symbols.h"
#include "sce_dynamic_link.h"
#include "sce_ctx_vm_error.h"
#include "sce_ctx_os_thread.h"
#include "sce_stack_alloc.h"
void call_sce_label(Sce_Run_VM_Context* vm_context sce_no_used_attribute, Sce_Binary_Machine_Instructions** sce_inst sce_no_used_attribute) ;
Sce_VM_Overload_Label * access_sce_event_label_member(Sce_VM_Symbol_Table * event_table, Sce_Const_Byte * c_byte_, const uint8_t * name_);
void access_sce_member(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) ;
void restoration_check_event_ctx(Sce_Run_VM_Context * vm_context, Sce_Binary_Machine_Instructions ** inst_);
bool access_sce_event_check(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst_) ;
void access_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) ;
bool return_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst);
void indirect_sce_label(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) ;
void sce_access_iter_start(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) ;
void sce_access_iter_nxt(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) ;
void sce_access_iter_end(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions** sce_inst) ;

#endif