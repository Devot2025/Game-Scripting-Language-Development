#include "sce_stack_object.h"
#include "sce_run_vm_helper.h"
#include "sce_run_error_func.h"
#include "sce_ctx_vm_error.h"
struct Sce_Virtual_Memory;

Sce_Stacks_Object* new_stack_objects(struct Sce_Virtual_Memory * mem, size_t size_){
    Sce_Stacks_Object * sce_stack_ = smart_malloc(Sce_Stacks_Object, 1);
    if(!sce_stack_) return NULL;
    sce_stack_->mem = mem;
    sce_stack_->size_ = size_;
    setting_object_gc_status(sce_stack_->obj_status);
    return sce_stack_;
}

void sce_stack_remove(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* svrr = 
		get_svr(vm_context, sce_inst->ope1);
	Sce_Virtual_Register* svr1 =
		get_svr(vm_context, sce_inst->ope1);
	svr1 = sce_resolve_register_type(svr1);
	if (is_svr_value_type(*svr1, E_Sce_Run_Stack_Value)) {
        if(access_svr_stvalue(*svr1)->size_ != 0){
            size_t i = --access_svr_stvalue(*svr1)->size_;
            svrr->sce_run_value.value_type = E_Sce_Run_Mem_Value;
            access_svr_mvalue(*svrr) = &access_stack_memory(*access_svr_stvalue(*svr1), i);
        }
        else{
            memset(svrr, 0, sizeof(Sce_Virtual_Register));
            svrr->sce_run_value.value_type = E_Sce_Run_Virtual_Value;            
        }
        return;
	}
    access_vm_ctx_for_throw(ctx_type_another_type_failed,
		*vm_context,
		run_value_type_str[E_Sce_Run_Stack_Value],  
		run_value_type_str[vm_context->svrs_.svr[sce_inst->ope1].sce_run_value.value_type]
	);
}
