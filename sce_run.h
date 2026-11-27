#ifndef _SCE_RUN_H_
#define _SCE_RUN_H_
#include "sce_ir.h"
#include "sce_run_vm.h"
#include "sce_runtuime_gc.h"

#define auto_struct(Name, Implemenet) typedef struct Name{Implemenet}Name
#define GET_VM_CONTEXT_INST_NAME(inst_) (inst_).scope2
#define is_memory_idx_register(idx) idx < SCE_VIRTUAL_REGISTER_MAX_
#define is_memory_idx_general_register(idx) idx < SCE_VIRTUAL_GENERAL_REGISTER_MAX
#define now_stack_idx(idx_, ctx_) (idx_ - SCE_VIRTUAL_REGISTER_MAX_) + (sce_vm_context).->sce_stack_.stack_point_
#define now_stack_mem(idx_, ctx_) (ctx_).sce_stack_.stack_mem_ + (ctx_).sce_stack_.stack_point_
void start_sce_vm_context(Sce_VM_Context * vm_ctx_, Sce_Binary_Section sce_vm_inst) ;
void run_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, const uint8_t* name_);
sce_vm_ope_min_t direct_name_modules_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, uint8_t* symbols, Sce_Virtual_Memory * arg, size_t argc) ;
void set_label_name_sce_vm(Sce_Run_VM_Context* sce_vm_context);
void set_module_name_sce_vm(Sce_Run_VM_Context* sce_vm_context);

#endif 
