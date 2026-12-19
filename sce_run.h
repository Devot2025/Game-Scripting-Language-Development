#ifndef _SCE_RUN_H_
#define _SCE_RUN_H_
#include "sce_ir.h"
#include "sce_run_vm_helper.h"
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
void update_sce_vm_context(Sce_Run_VM_Context* sce_vm_inst, const uint8_t* name_);
Sce_Virtual_Memory sce_owner_mov_memory(const Sce_Virtual_Memory * src_, Sce_Run_VM_Context * cxt_);
Sce_Virtual_Memory sce_owner_mov_memory_basic(const Sce_Virtual_Memory * src_ sce_no_used_attribute, Sce_Run_VM_Context * cxt_ sce_no_used_attribute) ;
const Sce_Virtual_Memory* sce_direct_name_var_name_symbol(Sce_VM_Symbol_Table * sy_, const uint8_t * var_name_);

ctx_error_t sce_direct_virtual_memory_to_bool(const Sce_Virtual_Memory * mem_, bool * const dst_);
ctx_error_t sce_direct_virtual_memory_to_char(const Sce_Virtual_Memory * mem_, uint8_t * const dst_);
ctx_error_t sce_direct_virtual_memory_to_int(const Sce_Virtual_Memory* mem_, int64_t * const dst_);
ctx_error_t sce_direct_virtual_memory_to_float(const Sce_Virtual_Memory * mem_, float * const dst_);
ctx_error_t sce_direct_virtual_memory_to_double(const Sce_Virtual_Memory * mem_, float * const dst_);

#endif 
