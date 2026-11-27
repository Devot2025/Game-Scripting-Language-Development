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
    s_free(ctx_->vm_error_status.error_str);
    Sce_VM_Symbol_Table * symbols = ctx_->vm_symbol_;
    //delete_sce_run_dynamic_link(ctx_->bytecode_.d_count, ctx_->bytecode_.os_dy_link);
    delete_ctx_dynamic_link(&ctx_->ctx_dy_link);
    delete_run_vm_symbols(symbols, false);
    
	delete_sce_run_heap(&ctx_->c_heap);

    delete_run_vm_symbols(&acs_ctx_to_root(*ctx_), true);


    Sce_VM_Label_Table_Context * st_ = ctx_->label_context_;
    while(st_){
        Sce_VM_Label_Table_Context * st1_ = st_->next_;
        s_free(st_);
        st_ = st1_;
    }

}

static bool delete_sce_context_stack_memory(Sce_Run_VM_Context* vm_context){
	Sce_VM_Symbol_Table * cxt_symbol_ = vm_context->now_vm_symbol_;
	Sce_VM_Label_Table_Context * ctx_label_ = vm_context->label_context_;	/*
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


	s_free(vm_context->label_context_);
}

static void run_vm_context_symbol(Sce_Run_VM_Context* vm_context) {
    
	Sce_VM_Label_Table_Context* label_table_ctx_ = vm_context->label_context_;
	if (!label_table_ctx_) return;
	Sce_VM_Label_Table_Context* next_ = label_table_ctx_->next_;
	delete_sce_label_context_basic(vm_context);
	vm_context->label_context_ = next_;
}

static void runtime_error_gc_general_register(Sce_Run_VM_Context* sce_vm_context) {
	Sce_Virtual_Register* svr = &sce_vm_context->svrs_.svr[0];
	printf("gc runtime register...\n");
	printf("gc runtime stack...\n");
	Sce_Virtual_Stacks* sm = &sce_vm_context->sce_stack_;
    s_free(sm->stack_mem_);
    printf("gc runtime heap\n");
    delete_sce_run_heap(&sce_vm_context->c_heap);
    sce_vm_context->c_heap.size_ = 0;
    //printf("gc runtime ctx\n");
	printf("gc runtime local memory...\n");
    
}
static void runtime_serious_error_process(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	printf("sce language runtime serious error\n");
	printf("%s\n", sce_vm_context->vm_error_status.error_str);
	if(sce_inst) printf("bytecode instruction is _%s\n", GET_SCE_IR_STRING(sce_inst));
    dp_puts_ln(&sce_vm_context->vm_error_status.i_dbg, 0);
	runtime_error_gc_general_register(sce_vm_context);
	printf("Terminate the program.\n");
}

#endif 