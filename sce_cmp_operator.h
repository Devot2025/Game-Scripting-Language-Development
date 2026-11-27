#ifndef SCE_CMP_OPERATOR_H_
#define SCE_CMP_OPERATOR_H_
#include "sce_run_vm_helper.h"

void eq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void neq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void leq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void ls_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void geq_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void gt_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_);
void test_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* inst_) ;
void bitwise_not_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst_) ;
bool get_bitwise_integer_operand(
	Sce_Run_VM_Context* vm_context,
	uint32_t register_index,
	int64_t* value
) ;
void logical_not_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst_) ;
void bitwise_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* inst) ;
#endif 
