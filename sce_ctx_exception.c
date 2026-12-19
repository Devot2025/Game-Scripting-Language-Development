#include "sce_run_vm_helper.h"
#include "sce_stack_alloc.h"
static void runtime_error_gc_general_register(Sce_Run_VM_Context* sce_vm_context) {
    delete_sce_context_stack_memory(sce_vm_context);
    Sce_VM_Label_Table_Context * st_ = sce_vm_context->ctx_status.label_context_;
    while(st_){
        Sce_VM_Label_Table_Context * st1_ = st_->next_;
        s_free(st_);
        st_ = st1_;
    }
    sce_vm_context->ctx_status.label_context_ = NULL;
    sce_vm_context->ctx_status.vm_error_status.unwind_ = SCE_OS_EXCEPTION;
    smart_memset_0(sce_vm_context->ctx_status.vm_error_status.throw_reg_, Sce_Virtual_Register, 1);
}
static void runtime_root_exception_process(Sce_Run_VM_Context * ctx_, FILE * fp){
    const Sce_Virtual_Register * svrt_ = acs_ctx_to_ctx_status(*ctx_).vm_error_status.throw_reg_;
    if(!svrt_){
        fprintf(fp, ">> FATAL ERROR : THROW REGISTER IS NULL.\n");
        fprintf(fp, ">> TERMINATE PROGRAM.\n");
        abort();
        return;
    }
    fprintf(fp, ">> Unhandled exception at %s in root.\n", ctx_->now_vm_symbol_->module_name_);
    fprintf(fp, ">> Type : %s", run_value_type_str[svrt_->sce_run_value.value_type]);
    switch(svrt_->sce_run_value.value_type){
        case E_Sce_Run_Bool_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%s", access_svr_bvalue(*svrt_) ? bool_true_string : bool_false_string);
        break;
        case E_Sce_Run_Char_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%c", access_svr_cvalue(*svrt_));
        break;
        case E_Sce_Run_Int_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%" PRId64, access_svr_ivalue(*svrt_));
        break;
        case E_Sce_Run_Float_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%f", access_svr_fvalue(*svrt_));
        break;
        case E_Sce_Run_Double_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%lf", access_svr_dvalue(*svrt_));
        break;
        case E_Sce_Run_String_Value:
        fprintf(fp, ", Value : ");
        fprintf(fp, "%s", access_svr_ssvalue(*svrt_).str__);
        break;
        case E_Sce_Run_Status_Basic_Object_Value:
        case E_Sce_Run_Error_Objects_Value:
        case E_Sce_Run_Exception_Object_Value:
        case E_Sce_Run_Zero_Division_Exception_Value:
        case E_Sce_Run_Null_Value_Exception_Value:
        case E_Sce_Run_Type_Value_Exception_Value:
        case E_Sce_Run_Undefined_Function_Exception_Value:
        case E_Sce_Run_Undefined_Var_Exception_Value:
        case E_Sce_Run_Undefined_Name_Exception_Value:
        case E_Sce_Run_Invalid_System_Call_Argc_Exception_Value:
        case E_Sce_Run_Invalid_Call_Argc_Exception_Value:
        case E_Sce_Run_Value_Exception_Value:
        case E_Sce_Run_Argument_Exception_Value:
        case E_Sce_Run_Index_Exception_Value:
        case E_Sce_Run_Definition_Error_Value:
        case E_Sce_Run_Runtime_Error_Value:
        case E_Sce_Run_IO_Exception_Value:
        /*Override*/
        fprintf(fp, ", %s\n", access_svr_sbovalue(*svrt_)->status_str_);
        fprintf(fp, ">> Sce Stack Trace...\n");
        for(Sce_Stack_Trace * st_ = access_svr_sbovalue(*svrt_)->st_; st_; st_ = st_->next_) 
        fprintf(fp, ">> %s\n", st_->stack_);

        break;
        case E_Sce_Run_VM_Error_Objects_Value:
        case E_Sce_Run_Invalid_Register_Error_Value:
        fprintf(fp, ", %s\n", access_svr_vevalue(*svrt_)->error_object.status_str_);
        fprintf(fp, ">> Sce Stack Trace...\n");
        
        for(Sce_Stack_Trace * st_ = access_svr_vevalue(*svrt_)->error_object.st_; st_; st_ = st_->next_) 
        fprintf(fp, ">> %s\n", st_->stack_);

        break;
        case E_Sce_Run_Critical_Error_Objects_Value:
        fprintf(fp, ", %s\n", access_svr_ceovalue(*svrt_)->error_object.status_str_);
        fprintf(fp, ">> Sce Stack Trace...\n");
        
        for(Sce_Stack_Trace * st_ = access_svr_ceovalue(*svrt_)->error_object.st_; st_; st_ = st_->next_) 
        fprintf(fp, ">> %s\n", st_->stack_);

        break;
        case E_Sce_Run_Memory_Error_Value:
        case E_Sce_Run_Fatal_Error_Objects_Value:
        fprintf(fp, ", %s\n", access_svr_feovalue(*svrt_)->error_object.status_str_);
        fprintf(fp, ">> Sce Stack Trace...\n");
        for(Sce_Stack_Trace * st_ = access_svr_feovalue(*svrt_)->error_object.st_; st_; st_ = st_->next_) 
        fprintf(fp, ">> %s\n", st_->stack_);

        break;
        default:;
    }
    putc('.', fp);
    putc('\n', fp);
}

void runtime_serious_error_process(Sce_Run_VM_Context* sce_vm_context) {
    runtime_root_exception_process(sce_vm_context, stderr);
	runtime_error_gc_general_register(sce_vm_context);
}
bool exception_unwind_process(Sce_Run_VM_Context * ctx_, Sce_Binary_Machine_Instructions ** sce_inst) {
    /**
     * sp = ADD_SUB_CONTEXT:
     * try{
     *      try{
     *          
     *      }
     * }
     * STACK += 10
     * TRY:
     * 
     * TRY:
     * 
     * 
     * CATCH:
     * STACK = 10;
     * SP = 10
     * R0 = R128
     * CATCH:
    */

   if(!acs_ctx_to_ctx_status(*ctx_).label_context_->next_){
        run_vm_context_symbol(ctx_);
        return false;
   }
   Sce_VM_Label_Table_Context*
    lt_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_;

    while(lt_){

        *sce_inst = acs_ctx_to_ctx_status(*ctx_).label_context_->next_->label_address_;
        if((*sce_inst)->sce_bmr_code == E_SCE_BINARY_INST_INDIRECT_CALL__ || (*sce_inst)->sce_bmr_code == E_SCE_BINARY_INST_CALL__){
            ctx_->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_->stack_point;
            run_vm_context_symbol(ctx_);
        }
        else if((*sce_inst)->sce_bmr_code == E_SCE_BINARY_INST_FILED_CHECKER__){
            Sce_VM_Label_Table_Context * ctx_label_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_;
            ctx_->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_->stack_point;
            acs_ctx_to_ctx_status(*ctx_).label_context_->next_ = NULL;
            s_free(acs_ctx_to_ctx_status(*ctx_).label_context_);
            acs_ctx_to_ctx_status(*ctx_).label_context_ = ctx_label_;
            Sce_Binary_Machine_Instructions* inst = ctx_label_->label_address_;
            uint32_t i_ = 0;
            if(inst->ope1 < inst->ope2) i_++;
            uint32_t sub_size_ = inst->ope1 + i_ + 1;
            smart_memcpy_p(svrs_access_begin(ctx_->svrs_.svr), ctx_->sce_stack_.stack_mem_ + ctx_->sce_stack_.stack_size_ - sub_size_, Sce_Virtual_Memory, inst->ope1);
            if(i_){
            
                Sce_Virtual_Register * svr_ = get_svr(ctx_, inst->ope2);
                smart_memcpy_p(svr_, ctx_->sce_stack_.stack_mem_ + ctx_->sce_stack_.stack_size_ - i_ - 1, Sce_Virtual_Memory, i_);
            }
            Sce_Virtual_Memory vm_;
            smart_memcpy_p(&vm_, ctx_->sce_stack_.stack_mem_ + ctx_->sce_stack_.stack_size_ - 1, Sce_Virtual_Memory, 1);
            assert(vm_.sce_run_value.value_type == E_Sce_Run_Name);
            ctx_->now_vm_symbol_ = access_svr_nvalue(vm_);
            if (ctx_->sce_stack_.stack_size_ - sub_size_) {
                Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_ - sub_size_);
                //smart_realloc(Sce_Virtual_Memory, ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_ - sub_size_);
                if (!stacks_) {                
                    return false;
                }
                ctx_->sce_stack_.stack_mem_ = stacks_;
            }
            else sce_type_stack_point_free(ctx_->sce_stack_.stack_mem_);
            ctx_->sce_stack_.stack_size_  -= sub_size_;
        }
        else{
            ctx_->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_->stack_point;
            run_vm_context_symbol(ctx_);
            uint32_t ope1 = 0;
            if((*sce_inst)->ope1 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope1 - 1;
            if((*sce_inst)->ope2 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope2 - 1;
            if(ope1){
                uint32_t load_size_ = ope1;
                acs_ctx_to_ctx_status(*ctx_).label_context_->stack_point_ -= load_size_;
                ctx_->sce_stack_.stack_size_  -= load_size_;
                smart_memcpy_p(svrs_access_begin(ctx_->svrs_.svr), ctx_->sce_stack_.stack_mem_ + acs_ctx_to_ctx_status(*ctx_).label_context_->stack_point_, Sce_Virtual_Memory, load_size_);
                Sce_Virtual_Memory* stacks_ = sce_type_stack_point_memory_alloc(ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_);
                ///smart_realloc(Sce_Virtual_Memory, ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_);
                ctx_->sce_stack_.stack_mem_ = stacks_;
            }
            Sce_Virtual_Register * svr1 = get_svr(ctx_, (*sce_inst)->ope1);
            *svr1 = access_vm_ctx_svr(*ctx_, SCE_VIRTUAL_REGISTER_RETURN);
        }
        lt_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_;
    }
    return false;
}
