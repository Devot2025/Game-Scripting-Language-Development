#include "sce_ctx_heap.h"
//#include "sce_ctx_os_thread.h"
#include "sce_array_list.h"

static void delete_sce_run_heap_table(Sce_Context_Heap_Table* mem) {
    for(size_t i = 0; i < mem->size_; ++i){

        delete_sce_run_label_heap_table(&mem->heap_[i]);
    }
    s_free(mem->heap_);
}
void delete_sce_run_heap(Sce_Context_Heap* mem) {
    for(size_t i = 0; i < mem->size_; ++i){
        delete_sce_run_heap_table(&mem->h_table_[i]);
    }
    s_free(mem->h_table_);
}

void delete_sce_run_label_heap_table(Sce_Label_Context_Heap_Table* mem) {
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
    case E_Sce_Run_IO_Exception_Value:{
        Sce_Status_Base_Objects *sbo = (Sce_Status_Base_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((*sbo))) s_free(sbo->status_str_);
        delete_stack_trace(sbo->st_);
        sce_speed_free(mem->heap_memory_);
        break;
    }
    case E_Sce_Run_VM_Error_Objects_Value:
    case E_Sce_Run_Invalid_Register_Error_Value:
    {
        Sce_VM_Error_Objects *sbo = (Sce_VM_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);
        sce_speed_free(mem->heap_memory_);
        break;
        
    }
    case E_Sce_Run_Critical_Error_Objects_Value:
     {
        Sce_Critical_Error_Objects *sbo = (Sce_Critical_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);
        sce_speed_free(mem->heap_memory_);
        break;

    }
    case E_Sce_Run_Fatal_Error_Objects_Value:
    {
         Sce_Fatal_Error_Objects *sbo = (Sce_Fatal_Error_Objects*)mem->heap_memory_;
        if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
        delete_stack_trace(sbo->error_object.st_);

        sce_speed_free(mem->heap_memory_);
        break;

    }
    case E_Sce_Run_Memory_Error_Value:{
            Sce_Fatal_Error_Objects *sbo = (Sce_Fatal_Error_Objects*)mem->heap_memory_;
            if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
            delete_stack_trace(sbo->error_object.st_);
            sce_speed_free(mem->heap_memory_);
    }
    break;
    case E_Sce_Run_Byte_Value:
    {
	    Sce_Bytes * by_ = (Sce_Bytes *)mem->heap_memory_;
        delete_sce_run_bytes(by_);
        sce_speed_free(mem->heap_memory_);
    }
    break;
    case E_Sce_Run_Vector3_Value:
    {
        sce_speed_free(mem->heap_memory_);
    }
    break;
    case E_Sce_Run_Function_Object_Value:
    {
        Sce_Function_Objects * ff_ = (Sce_Function_Objects *)mem->heap_memory_;
        s_free(ff_);
        break;
    }
    case E_Sce_Run_File_Obj_Value:
    {
	    Sce_File_Objects * fo_ = (Sce_File_Objects *)mem->heap_memory_;
        sce_close_file(&fo_->sf);
        s_free(fo_);
        break;
    }

    case E_Sce_Run_String_Value:
    {
        Sce_Strings * str_ = (Sce_Strings *)mem->heap_memory_;
        delete_u8_string_buffers(&str_->string_object);
        s_free(str_);
    }
        break;
    case E_Sce_Run_Array_Value:
    {
        Sce_List_Array * arr_ = (Sce_List_Array *)mem->heap_memory_;

        delete_sce_run_array(arr_);
        
        s_free(arr_);
    }
        break;
	case E_Sce_Run_Stack_Value:
    {
		Sce_Stacks_Object * stk_ = (Sce_Stacks_Object *)mem->heap_memory_;
		delete_stack_objects(*stk_);
		s_free(stk_);
        break;
    }
    default:
        assert(false);
    }
}

ctx_error_t new_sce_string_heap(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, U8_String_Buffers * u8_str_){
	Sce_Strings * sce_strings = smart_malloc(Sce_Strings, 1);

	if(!sce_strings) return - 1;

	sce_strings->string_object = *u8_str_;
	setting_object_gc_status(sce_strings->object_status);

	if(!set_new_heap_memory_table(&heap_->heap_, &heap_->size_, sce_strings, E_Sce_Run_String_Value)) return -2;

	if(!mem) return 1;
	access_svr_sssvalue(*mem) = sce_strings;
	mem->sce_run_value.value_type = E_Sce_Run_String_Value;
	return 1;
}
bool set_new_heap_memory_table(Sce_Label_Context_Heap_Table ** now_, size_t *size_ , void * memory_, Sce_Run_Value_Type type_){
	Sce_Label_Context_Heap_Table * now__ = smart_realloc(Sce_Label_Context_Heap_Table, *now_, *size_ + 1);
	if(!now__) return false;
	now__[*size_].heap_memory_ = memory_;
	now__[*size_].value_type = type_;
	*now_ = now__;
	(*size_)++;
	return true;
}
Sce_Context_Heap_Table * new_sce_context_heap_table(Sce_Context_Heap_Table * heap_table, size_t size_){
	
	Sce_Context_Heap_Table * table_ = smart_realloc(Sce_Context_Heap_Table, heap_table, size_ + 1);
	if(!table_) return heap_table;
	table_[size_].heap_ = NULL;
	table_[size_].size_ = 0;
	return table_;
}
