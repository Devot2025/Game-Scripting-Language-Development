#include "sce_run_vm.h"
#include "sce_dynamic_link.h"
#include "sce_ctx_heap.h"
#include "sce_stack_alloc.h"
#include "sce_runtuime_gc.h"
static void delete_sce_run_labels(Sce_VM_Label_Table* lb) { s_free(lb->label_);}
/*
#define sce_to_stack_idx(idx___, sp___) (idx___ - SCE_VIRTUAL_REGISTER_MAX_) + sp___
Sce_Virtual_Register* get_svr(Sce_Run_VM_Context* sce_vm_context, uint32_t idx){
	if (idx >= SCE_VIRTUAL_REGISTER_MAX_) {
		idx = sce_to_stack_idx(idx, sce_vm_context->sce_stack_.stack_point_);
		if(idx >= sce_vm_context->sce_stack_.stack_size_) return NULL;
		return
			sce_vm_context->sce_stack_.stack_mem_ + idx;
	}
	if(!idx) return NULL;
	return &sce_vm_context->svrs_.svr[idx];
}
*/

static void delete_sce_run_symbol_obj(Sce_VM_Object_Table* ob){
    while(ob){
        Sce_VM_Object_Table * ob_ = ob->next_;
        s_free(ob);
        ob = ob_;
    }
}

static void delete_sce_run_override_ope_label(Sce_Override_Operator_Label_Table* ol) { 
    while(ol){
        Sce_Override_Operator_Label_Table * ol_ = ol->next_;
        s_free(ol);
        ol = ol_;
		
    }
}

static void delete_run_vm_symbols(Sce_VM_Symbol_Table * ctx_, bool is_root){
    while(ctx_){
        Sce_VM_Symbol_Table * ctx__ = ctx_->next_;
        delete_sce_run_labels(&ctx_->label_table_);
        if(!is_root)
        s_free(ctx_->built_in_table.label_);
        delete_sce_run_symbol_obj(ctx_->obj_table_);		
        delete_sce_run_override_ope_label(ctx_->ope_label_table_);
		if(!is_root) s_free(ctx_);

        ctx_ = ctx__;
    }
}
Sce_VM_Label_Table_Context *delete_label_table_context(Sce_VM_Label_Table_Context * st_){
	while(st_){
    	Sce_VM_Label_Table_Context * st1_ = st_->next_;
    	s_free(st_);
    	st_ = st1_;
	}
	return st_;
}
void delete_run_vm_ctx(Sce_Run_VM_Context * ctx_){
    Sce_VM_Symbol_Table * symbols = ctx_->vm_symbol_;
    delete_ctx_dynamic_link(&ctx_->ctx_dy_link);
    delete_run_vm_symbols(symbols, false);
	delete_sce_run_heap(&ctx_->c_heap);
    delete_run_vm_symbols(&acs_ctx_to_root(*ctx_), true);
    s_free(ctx_->vm_ctx_->thread_);
	ctx_->ctx_status.label_context_ = delete_label_table_context(ctx_->ctx_status.label_context_);
}

void delete_sce_context_stack_memory(Sce_Run_VM_Context* vm_context){
    Sce_Virtual_Stacks* sm = &vm_context->sce_stack_;
    sce_type_stack_point_free(sm->stack_mem_);
    sm->stack_point_ = sm->stack_size_ = 0;
}
void delete_sce_label_context_basic(Sce_Run_VM_Context* vm_context){
	delete_sce_context_heap_memory(vm_context);
	s_free(vm_context->ctx_status.label_context_);
}

void run_vm_context_symbol(Sce_Run_VM_Context* vm_context) {
    
	Sce_VM_Label_Table_Context* label_table_ctx_ = vm_context->ctx_status.label_context_;
	if (!label_table_ctx_) return;
	Sce_VM_Label_Table_Context* next_ = label_table_ctx_->next_;
	delete_sce_label_context_basic(vm_context);
	acs_ctx_to_ctx_status(*vm_context).label_context_ = next_;
}
