#ifndef SCE_REGISTER_FUNC_H_
#define SCE_REGISTER_FUNC_H_
#include "sce_run_vm.h"
#include "sce_ctx_vm_error.h"
#include "sce_stack_alloc.h"
static inline void sce_save_register_to_tail_register(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	memcpy(&vm_context->svrs_.svr[sce_inst->ope2 + 1], &vm_context->svrs_.svr[1], sizeof(Sce_Virtual_Register) * sce_inst->ope1);
}

static inline void sce_load_register_to_tail_register(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	memcpy(&vm_context->svrs_.svr[1], &vm_context->svrs_.svr[sce_inst->ope1 + 1], sizeof(Sce_Virtual_Register) * sce_inst->ope2);
}

static void sce_save_register_to_stack(Sce_Virtual_Register* svrs, Sce_Virtual_Stacks* stacks, Sce_Binary_Machine_Instructions* sce_inst, Sce_Run_VM_Context* vm_context) {
	size_t offset_ = sce_inst->ope2;
	if(sce_inst->ope2 == UINT32_MAX) offset_ = stacks->stack_size_;
	Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1);
	//convert -> smart_realloc(Sce_Virtual_Memory, stacks->stack_mem_, stacks->stack_size_ + sce_inst->ope1);
	ctx_error_t st_ = get_sp_return_address_process(stacks_);
	if(st_ == 0){
		access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
		return;
	}
	if (st_ == -1) {
		access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
		return;
	}
	stacks->stack_mem_ = stacks_;
	smart_memcpy_p(stacks->stack_mem_ + stacks->stack_point_ + offset_, svrs_access_begin(svrs), Sce_Virtual_Memory, sce_inst->ope1);
	stacks->stack_size_  += sce_inst->ope1;
}

static void sce_load_register_to_stack(Sce_Virtual_Register* svrs, Sce_Virtual_Stacks* stacks, Sce_Binary_Machine_Instructions* sce_inst, Sce_Run_VM_Context* vm_context) {
	size_t offset_ = sce_inst->ope2;
	if(sce_inst->ope2 == UINT32_MAX) offset_ = stacks->stack_size_;
	if (stacks->stack_size_ < sce_inst->ope1) {
		 access_vm_ctx_for_throw(ctx_stack_underflow_failed,
		*vm_context);
		return;
	}
	smart_memcpy_p(svrs_access_begin(svrs), stacks->stack_mem_ + stacks->stack_point_ + offset_, Sce_Virtual_Memory, sce_inst->ope1);
	
	if (stacks->stack_size_ - sce_inst->ope1) {
		Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sce_inst->ope1);
		//convert -> smart_realloc(Sce_Virtual_Memory, stacks->stack_mem_, stacks->stack_size_ - sce_inst->ope1);
		if (!stacks_) {
			access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
			return;
		}
		stacks->stack_mem_ = stacks_;
	}
	else sce_type_stack_point_free(stacks->stack_mem_);
	stacks->stack_size_  -= sce_inst->ope1;
}
static void add_sstack_points_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {

	acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ += sce_inst->ope1;
}

static void sub_sstack_points_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point_ -= sce_inst->ope1;
}

static void add_stack_points_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	vm_context->sce_stack_.stack_point_ += sce_inst->ope1;
	acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;
}
static void sub_stack_points_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	vm_context->sce_stack_.stack_point_ -= sce_inst->ope1;
	acs_ctx_to_ctx_status(*vm_context).label_context_->stack_point = vm_context->sce_stack_.stack_point_;

}

static void add_stack_point_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1);
	//smart_realloc(
	//	Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ + sce_inst->ope1);

	ctx_error_t st_ = get_sp_return_address_process(stacks_);
	if(st_ == 0){
		access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
		return;
	}
	if (st_ == -1) {
		access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
		return;
	}
	vm_context->sce_stack_.stack_mem_ = stacks_;
	vm_context->sce_stack_.stack_size_ += sce_inst->ope1;
}

static void sub_stack_point_sce_vm_context(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	if (vm_context->sce_stack_.stack_size_ < sce_inst->ope1) {
		 access_vm_ctx_for_throw(ctx_stack_underflow_failed,
		*vm_context);
		return;
	}

	if (vm_context->sce_stack_.stack_size_ - sce_inst->ope1) {
		Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sce_inst->ope1);

		//Sce_Virtual_Memory* stacks_ = smart_realloc(
		//	Sce_Virtual_Memory, vm_context->sce_stack_.stack_mem_, vm_context->sce_stack_.stack_size_ - sce_inst->ope1);
		if (!stacks_) {
			access_vm_ctx_for_throw(stack_memory_allocation_failed,
			*vm_context);
			return;
		}
		vm_context->sce_stack_.stack_mem_ = stacks_;
	}
	else sce_type_stack_point_free(vm_context->sce_stack_.stack_mem_);//s_free(vm_context->sce_stack_.stack_mem_);
	vm_context->sce_stack_.stack_size_ -= sce_inst->ope1;
}

#endif 