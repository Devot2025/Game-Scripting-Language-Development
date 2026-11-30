#ifndef SCE_RUNTIME_GC_H_
#define SCE_RUNTIME_GC_H_

#include "sce_ctx_heap.h"
#include "sce_system_file.h"
#include "sce_dynamic_link.h"




static inline void delete_sce_run_symbol_obj(Sce_VM_Object_Table* ob) { 
    while(ob){
        Sce_VM_Object_Table * ob_ = ob->next_;
        
        s_free(ob);
        ob = ob_;
		
    }
}

static inline void delete_sce_run_override_ope_label(Sce_Override_Operator_Label_Table* ol) { 
    while(ol){
        Sce_Override_Operator_Label_Table * ol_ = ol->next_;
        s_free(ol);
        ol = ol_;
		
    }
}

static void delete_sce_run_label_heap_table(Sce_Label_Context_Heap_Table* mem) {

    switch (mem->value_type){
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
        Sce_Status_Base_Objects *sbo = (Sce_Status_Base_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((*sbo))) s_free(sbo->status_str_);
        delete_stack_trace(sbo->st_);
        sce_speed_free(mem->heap_memory_);
        break;
        {


        }
    case E_Sce_Run_VM_Error_Objects_Value:
    case E_Sce_Run_Invalid_Register_Error_Value:
    {
        Sce_VM_Error_Objects *sbo = (Sce_VM_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);
        sce_speed_free(mem->heap_memory_);
    }
    case E_Sce_Run_Critical_Error_Objects_Value:
     {
        Sce_Critical_Error_Objects *sbo = (Sce_Critical_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);
        sce_speed_free(mem->heap_memory_);

    }
    case E_Sce_Run_Fatal_Error_Objects_Value:
    {
         Sce_Fatal_Error_Objects *sbo = (Sce_Fatal_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);

        sce_speed_free(mem->heap_memory_);

    }
    case E_Sce_Run_Memory_Error_Value:

    {
            Sce_Fatal_Error_Objects *sbo = (Sce_Fatal_Error_Objects*)mem->heap_memory_;
            if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
            delete_stack_trace(sbo->error_object.st_);
            sce_speed_free(mem->heap_memory_);
    }
    break;
       
        
    break;
    case E_Sce_Run_Byte_Value:
	    Sce_Bytes * by_ = (Sce_Bytes *)mem->heap_memory_;
        delete_sce_run_bytes(by_);
        sce_speed_free(mem->heap_memory_);
    break;
    case E_Sce_Run_Vector3_Value:
        sce_speed_free(mem->heap_memory_);
    break;
    case E_Sce_Run_Function_Object_Value:
        Sce_Function_Objects * ff_ = (Sce_Function_Objects *)mem->heap_memory_;
        s_free(ff_);
        break;

    case E_Sce_Run_File_Obj_Value:
	    Sce_File_Objects * fo_ = (Sce_File_Objects *)mem->heap_memory_;
        sce_close_file(&fo_->sf);
        s_free(fo_);
        break;
    case E_Sce_Run_String_Value:

        Sce_Strings * str_ = (Sce_Strings *)mem->heap_memory_;
        delete_u8_string_buffers(&str_->string_object);
        s_free(str_);

        break;
    case E_Sce_Run_Array_Value:

        Sce_List_Array * arr_ = (Sce_List_Array *)mem->heap_memory_;

        delete_sce_run_array(arr_);
        
        s_free(arr_);

        break;
	case E_Sce_Run_Stack_Value:
		Sce_Stacks_Object * stk_ = (Sce_Stacks_Object *)mem->heap_memory_;
		delete_stack_objects(*stk_);
		s_free(stk_);
    default:
    assert(false);
        break;
    }

}
static void delete_sce_run_heap_table(Sce_Context_Heap_Table* mem) {
    for(size_t i = 0; i < mem->size_; ++i){

        delete_sce_run_label_heap_table(&mem->heap_[i]);
    }
    s_free(mem->heap_);
}
static void delete_sce_run_heap(Sce_Context_Heap* mem) {
    for(size_t i = 0; i < mem->size_; ++i){
        delete_sce_run_heap_table(&mem->h_table_[i]);
    }
    s_free(mem->h_table_);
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

static void delete_run_vm_ctx(Sce_Run_VM_Context * ctx_){
    Sce_VM_Symbol_Table * symbols = ctx_->vm_symbol_;
    //delete_sce_run_dynamic_link(ctx_->bytecode_.d_count, ctx_->bytecode_.os_dy_link);
    delete_ctx_dynamic_link(&ctx_->ctx_dy_link);
    delete_run_vm_symbols(symbols, false);
    
	delete_sce_run_heap(&ctx_->c_heap);

    delete_run_vm_symbols(&acs_ctx_to_root(*ctx_), true);


    Sce_VM_Label_Table_Context * st_ = ctx_->ctx_status.label_context_;
    while(st_){
        Sce_VM_Label_Table_Context * st1_ = st_->next_;
        s_free(st_);
        st_ = st1_;
    }

}

static bool delete_sce_context_stack_memory(Sce_Run_VM_Context* vm_context){
	Sce_VM_Symbol_Table * cxt_symbol_ = vm_context->now_vm_symbol_;
	Sce_VM_Label_Table_Context * ctx_label_ = vm_context->ctx_status.label_context_;	/*
	Sce_VM_Object_Table * obj_ = ctx_label_->obj_table_;
	while(obj_){
		Sce_VM_Object_Table * obj1_ = obj_->next_;
		s_free(obj_);
		obj_ = obj1_;
	}
	ctx_label_->obj_table_ = NULL;
	*/
	return true;

}

static void delete_sce_label_context_basic(Sce_Run_VM_Context* vm_context){

	delete_sce_context_heap_memory(vm_context);
	Sce_VM_Symbol_Table * cxt_symbol_ = vm_context->now_vm_symbol_;


	s_free(vm_context->ctx_status.label_context_);
}

static void run_vm_context_symbol(Sce_Run_VM_Context* vm_context) {
    
	Sce_VM_Label_Table_Context* label_table_ctx_ = vm_context->ctx_status.label_context_;
	if (!label_table_ctx_) return;
	Sce_VM_Label_Table_Context* next_ = label_table_ctx_->next_;
	delete_sce_label_context_basic(vm_context);
	acs_ctx_to_ctx_status(*vm_context).label_context_ = next_;
}

static void runtime_error_gc_general_register(Sce_Run_VM_Context* sce_vm_context) {
	Sce_Virtual_Stacks* sm = &sce_vm_context->sce_stack_;
    s_free(sm->stack_mem_);
    sm->stack_point_ = sm->stack_size_ = 0;
    
    Sce_VM_Label_Table_Context * st_ = sce_vm_context->ctx_status.label_context_;
    while(st_){
        Sce_VM_Label_Table_Context * st1_ = st_->next_;
        s_free(st_);
        st_ = st1_;
    }
    sce_vm_context->ctx_status.label_context_ = NULL;
}

static void runtime_root_exception_process(Sce_Run_VM_Context * ctx_, FILE * fp){
    Sce_Virtual_Register * svrt_ = acs_ctx_to_ctx_status(*ctx_).vm_error_status.throw_reg_;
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

    }
    putc('.', fp);
    putc('\n', fp);
}

static void runtime_serious_error_process(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
    runtime_root_exception_process(sce_vm_context, stderr);
	runtime_error_gc_general_register(sce_vm_context);
}

static bool exception_unwind_process(Sce_Run_VM_Context * ctx_, Sce_Binary_Machine_Instructions ** sce_inst) {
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
            size_t sub_size_ = inst->ope1 + i_ + 1;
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
                Sce_Virtual_Memory* stacks_ = smart_realloc(Sce_Virtual_Memory, ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_ - sub_size_);
                if (!stacks_) {                
                    return false;
                }
                ctx_->sce_stack_.stack_mem_ = stacks_;
            }
            else s_free(ctx_->sce_stack_.stack_mem_);
            ctx_->sce_stack_.stack_size_  -= sub_size_;
        }
        else{
            ctx_->sce_stack_.stack_point_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_->stack_point;
            run_vm_context_symbol(ctx_);
            uint32_t ope1 = 0;
            if((*sce_inst)->ope1 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope1 - 1;
            if((*sce_inst)->ope2 < SCE_VIRTUAL_REGISTER_RETURN) ope1 = (*sce_inst)->ope2 - 1;
            if(ope1){
                stack_size_t load_size_ = ope1;
                acs_ctx_to_ctx_status(*ctx_).label_context_->stack_point_ -= load_size_;
                ctx_->sce_stack_.stack_size_  -= load_size_;
                smart_memcpy_p(svrs_access_begin(ctx_->svrs_.svr), ctx_->sce_stack_.stack_mem_ + acs_ctx_to_ctx_status(*ctx_).label_context_->stack_point_, Sce_Virtual_Memory, load_size_);
                Sce_Virtual_Memory* stacks_ = smart_realloc(Sce_Virtual_Memory, ctx_->sce_stack_.stack_mem_, ctx_->sce_stack_.stack_size_);
                ctx_->sce_stack_.stack_mem_ = stacks_;
            }
            Sce_Virtual_Register * svr1 = get_svr(ctx_, (*sce_inst)->ope1);
            *svr1 = access_vm_ctx_svr(*ctx_, SCE_VIRTUAL_REGISTER_RETURN);
        }
        lt_ = acs_ctx_to_ctx_status(*ctx_).label_context_->next_;
    }
    return false;
}

#endif 