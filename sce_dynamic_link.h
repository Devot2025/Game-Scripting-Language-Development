#ifndef SCE_DYNAMIC_LINK_H_
#define SCE_DYNAMIC_LINK_H_
#include "sce_built_in_functions.h"
#include "sce_run_vm.h"
#include "sce_run_vm_helper.h"

typedef struct sce_dl_t sce_dl_t;
#define IS_DYNAMIC_LINK_OPEN_ERROR 1
#define IS_DYNAMIC_LINK_ALLOC_ERROR (1 << 2)
#define IS_DYNAMIC_LINK_ERROR(src_, is_error_) src_ & is_error_





Sce_Ctx_Dynamic_Links new_dynamic_link(size_t size_, Sce_Dynamic_Link * links_);
sce_built_in_func_api load_sce_dl_func(sce_dl_t* h_, const char* name) ;
void delete_ctx_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list);
sce_dl_t * get_name_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list, const char * name_);
static void symbol_ctx_link_function(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
    Sce_Virtual_Register * svr = get_svr(vm_context, sce_inst->ope1);
    if(!svr){
        access_vm_ctx_for_throw(
        ctx_invalid_register_failed,
            *vm_context,
            sce_inst->ope1
        );
        return;
    }
    svr = sce_resolve_register_type(svr);
    if(!svr->sce_run_value.value_type == E_Sce_Run_Built_In_Function_Value){
        access_vm_ctx_for_throw(
        ctx_type_another_type_failed,
            *vm_context,
            run_value_type_str[E_Sce_Run_Built_In_Function_Value],
            run_value_type_str[svr->sce_run_value.value_type]
        );
    }
    vm_context->now_vm_symbol_->built_in_table.label_ = smart_realloc(Sce_Built_In_Label, vm_context->now_vm_symbol_->built_in_table.label_,vm_context->now_vm_symbol_->built_in_table.size_ + 1);
    if(!vm_context->now_vm_symbol_->built_in_table.label_){
        access_vm_ctx_for_throw(
        ctx_memory_allocation_failed,
            *vm_context);
        return;
    }
    vm_context->now_vm_symbol_->built_in_table.label_[vm_context->now_vm_symbol_->built_in_table.size_].label_address = access_svr_blvalue(*svr);
    vm_context->now_vm_symbol_->built_in_table.label_[vm_context->now_vm_symbol_->built_in_table.size_++].label_name = sce_inst->scope2;
    
}
static void symbol_ctx_link_function_test(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
}

static void access_ctx_dynamic_symbols(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
    Sce_Ctx_Dynamic_Links * links = &vm_context->ctx_dy_link;
    sce_dl_t * dl_ = get_name_dynamic_link(links, sce_inst->scope2);
    if(!dl_){
        
        access_vm_ctx_for_throw(
        ctx_define_object_failed,
            *vm_context,
            sce_inst->scope2
            
            );
        return;
    }
    Sce_Virtual_Register * svr = get_svr(vm_context, sce_inst->ope1);
    if(!svr){

        access_vm_ctx_for_throw(
        ctx_invalid_register_failed,
            *vm_context,
            sce_inst->ope1
        );
        return;
    }
    access_svr_dlvalue(*svr) = dl_;
    svr->sce_run_value.value_type = E_Sce_Run_Dynamic_Link_Value;

}
#endif