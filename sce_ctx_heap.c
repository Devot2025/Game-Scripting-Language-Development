#include "sce_ctx_heap.h"
#include "sce_ctx_os_thread.h"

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

void is_object_memory(Sce_Virtual_Memory * v_memory){

	switch(v_memory->sce_run_value.value_type){
		case E_Sce_Run_Obj_Value:
		break;
		case E_Sce_Run_Mem_Value:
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
			setting_object_act_status(access_svr_sbovalue(*v_memory)->object_status);
			break;
		case E_Sce_Run_VM_Error_Objects_Value:
		case E_Sce_Run_Invalid_Register_Error_Value:
			setting_object_act_status(access_svr_vevalue(*v_memory)->error_object.object_status);
		break;
		
			case E_Sce_Run_Critical_Error_Objects_Value:
			setting_object_act_status(access_svr_ceovalue(*v_memory)->error_object.object_status);
		break;
			case E_Sce_Run_Fatal_Error_Objects_Value:
			case E_Sce_Run_Memory_Error_Value:
			setting_object_act_status(access_svr_feovalue(*v_memory)->error_object.object_status);
		break;

		case E_Sce_Run_Byte_Value:
			setting_object_act_status(access_svr_byvalue(*v_memory)->object_status);
		break;
		case E_Sce_Run_Vector3_Value:
			setting_object_act_status(access_svr_v3value(*v_memory)->object_status);
		break;
		case E_Sce_Run_Function_Object_Value:
			setting_object_act_status(access_svr_ffvalue(*v_memory)->object_status);
		break;
		case E_Sce_Run_File_Obj_Value:
			setting_object_act_status(access_svr_fovalue(*v_memory)->object_status);
		break;
		case E_Sce_Run_Stack_Value:
		
		if(access_svr_stvalue(*v_memory)->obj_status.ctx_status != IS_ACTIVE){
			setting_object_act_status(access_svr_stvalue(*v_memory)->obj_status);
			for(size_t i = 0; i < access_svr_stvalue(*v_memory)->size_; ++i){
				is_object_memory(&access_stack_memory(*access_svr_stvalue(*v_memory), i));
			}
		}
		
		break;
		
		case E_Sce_Run_Array_Value:

		if(access_svr_lavalue(*v_memory)->obj_status.ctx_status != IS_ACTIVE){
			setting_object_act_status(access_svr_lavalue(*v_memory)->obj_status);
			for(size_t i = 0; i < access_svr_lavalue(*v_memory)->size_; ++i){
				is_object_memory(&access_list_array_memory(*access_svr_lavalue(*v_memory), i));
			}
		}
		break;
		case E_Sce_Run_String_Value:
			setting_object_act_status(access_svr_sssvalue(*v_memory)->object_status);
		break;
		default:
		
			break;
	}
}
static bool save_sce_heap_memory(Sce_Label_Context_Heap_Table * memory_, Sce_Context_Heap_Table ** next_){
	if((*next_) == NULL) {
		Sce_Context_Heap_Table * new_ = smart_calloc(Sce_Context_Heap_Table, 1);
		if(!new_) return false;
		*next_ = new_;
		Sce_Label_Context_Heap_Table * newh_ = smart_realloc(Sce_Label_Context_Heap_Table, (*next_)->heap_, (*next_)->size_ + 1);
		if(!newh_) {
			s_free(new_);
			*next_ = NULL;
			return false;
		}
		newh_[(*next_)->size_++] = *memory_;
		(*next_)->heap_ = newh_;
	}
	else{
		Sce_Label_Context_Heap_Table * new_ = smart_realloc(Sce_Label_Context_Heap_Table, (*next_)->heap_, (*next_)->size_ + 1);
		if(!new_) 
			return false;
		
		new_[(*next_)->size_++] = *memory_;
		(*next_)->heap_ = new_;
	}
	return true;
}

bool delete_sce_object_memory(Sce_Label_Context_Heap_Table * memory_, Sce_Context_Heap_Table ** next_){
	switch (memory_->value_type){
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
			{
				Sce_Status_Base_Objects * se_ = (Sce_Status_Base_Objects *)memory_->heap_memory_;
				if(se_->object_status.ctx_status == IS_GC_TARGET){
					if(is_sce_error_str_free((*se_))) s_free(se_->status_str_);
		        delete_stack_trace(se_->st_);
					sce_speed_free(memory_->heap_memory_);
				}
				else {
					if(!save_sce_heap_memory(memory_, next_)) return false;
					setting_object_gc_status(se_->object_status);
				}
			}
			break;
			case E_Sce_Run_VM_Error_Objects_Value:
			case E_Sce_Run_Invalid_Register_Error_Value:
			{
				Sce_VM_Error_Objects *sbo = (Sce_VM_Error_Objects*)memory_->heap_memory_;
				if(sbo->error_object.object_status.ctx_status == IS_GC_TARGET){
					if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
			        delete_stack_trace(sbo->error_object.st_);

					sce_speed_free(memory_->heap_memory_);
				}
				else{
					if(!save_sce_heap_memory(memory_, next_)) return false;
					setting_object_gc_status(sbo->error_object.object_status);
				}
			}
			break;

			case E_Sce_Run_Critical_Error_Objects_Value:
			{
				Sce_Critical_Error_Objects *sbo = (Sce_Critical_Error_Objects*)memory_->heap_memory_;
				if(sbo->error_object.object_status.ctx_status == IS_GC_TARGET){
					if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
			        delete_stack_trace(sbo->error_object.st_);
					sce_speed_free(memory_->heap_memory_);
				}
				else{
					if(!save_sce_heap_memory(memory_, next_)) return false;
					setting_object_gc_status(sbo->error_object.object_status);
				}

			}
			break;
			
			case E_Sce_Run_Fatal_Error_Objects_Value:
			case E_Sce_Run_Memory_Error_Value:
			{
				Sce_Fatal_Error_Objects *sbo = (Sce_Fatal_Error_Objects*)memory_->heap_memory_;

				if(sbo->error_object.object_status.ctx_status == IS_GC_TARGET){

					if(is_sce_error_str_free((sbo->error_object))) s_free(sbo->error_object.status_str_);
			        delete_stack_trace(sbo->error_object.st_);
					sce_speed_free(memory_->heap_memory_);
				}
				else{
					if(!save_sce_heap_memory(memory_, next_)) return false;
					setting_object_gc_status(sbo->error_object.object_status);
				}
			}
			break;

		case E_Sce_Run_Obj_Value:
		break;
		case E_Sce_Run_Byte_Value:
			{
				Sce_Bytes * by_ = (Sce_Bytes *)memory_->heap_memory_;
				if(by_->object_status.ctx_status == IS_GC_TARGET){
					delete_sce_run_bytes(by_);
					sce_speed_free(by_);
				}
				else {
					if(!save_sce_heap_memory(memory_, next_)) return false;
					setting_object_gc_status(by_->object_status);
				}
			}
		break;
		case E_Sce_Run_Vector3_Value:
			Sce_Vector3_Object * vc_ = (Sce_Vector3_Object *)memory_->heap_memory_;
			if(vc_->object_status.ctx_status == IS_GC_TARGET){
				sce_speed_free(vc_);
			}
			else {
				if(!save_sce_heap_memory(memory_, next_)) return false;

				setting_object_gc_status(vc_->object_status);
			}
		break;
		case E_Sce_Run_Function_Object_Value:
			Sce_Function_Objects * ff_ = (Sce_Function_Objects *)memory_->heap_memory_;
			if(ff_->object_status.ctx_status == IS_GC_TARGET){
				s_free(ff_);
			}
			else {
				if(!save_sce_heap_memory(memory_, next_)) return false;

				setting_object_gc_status(ff_->object_status);
			}
		break;
		case E_Sce_Run_File_Obj_Value:
			Sce_File_Objects * fo_ = (Sce_File_Objects *)memory_->heap_memory_;
			if(fo_->object_status.ctx_status == IS_GC_TARGET){
				sce_close_file(&fo_->sf);
				s_free(fo_);

			}
			else {
				if(!save_sce_heap_memory(memory_, next_)) return false;

				setting_object_gc_status(fo_->object_status);
			}
		break;
		case E_Sce_Run_Stack_Value:
		Sce_Stacks_Object * stk_ = (Sce_Stacks_Object *)memory_->heap_memory_;
		if(stk_->obj_status.ctx_status == IS_GC_TARGET){
			delete_stack_objects(*stk_);
			s_free(stk_);
		}
		else {
			if(!save_sce_heap_memory(memory_, next_)) return false;

			setting_object_gc_status(stk_->obj_status);
		}
		break;
		case E_Sce_Run_Array_Value:
			Sce_List_Array * list_ = (Sce_List_Array *)memory_->heap_memory_;

			if(list_->obj_status.ctx_status == IS_GC_TARGET){
				delete_sce_run_array(list_);
				s_free(list_);

			}
			else {
				if(!save_sce_heap_memory(memory_, next_)) return false;
				
				setting_object_gc_status(list_->obj_status);

			}
		break;
		case E_Sce_Run_String_Value:
		Sce_Strings* string_ = (Sce_Strings*)memory_->heap_memory_;
		if(string_->object_status.ctx_status == IS_GC_TARGET){
			delete_u8_string_buffers(&string_->string_object);
			s_free(string_);
		}
		else {
			if(!save_sce_heap_memory(memory_, next_)) return false;

			setting_object_gc_status(string_->object_status);
		}
		break;
	default:
    	printf("NOT SUPPORT HEAP OBJECT>>%s\n", run_value_type_str[memory_->value_type]);
		assert(false);
	}
	return true;
}

void delete_sce_context_thread_heap_memory(Sce_Run_VM_Context* vm_context, Sce_VM_Label_Table_Context * ctx_label_){
	is_object_memory(vm_context->svrs_.svr + SCE_VIRTUAL_REGISTER_RETURN);
	while(ctx_label_){
		for(size_t i = ctx_label_->stack_point_; i < ctx_label_->stack_point; ++i){
			is_object_memory(vm_context->sce_stack_.stack_mem_ + i);
		}
		ctx_label_ = ctx_label_->next_;
	}
	Sce_VM_Object_Table * ot_ = acs_ctx_to_root(*vm_context).obj_table_;
	while (ot_)	{
		is_object_memory(&ot_->svm);
		ot_ = ot_->next_;
	}
}
void delete_sce_context_heap_memory(Sce_Run_VM_Context* vm_context){
	Sce_VM_Context_Thread * th_ = &acs_ctx_to_thread(*vm_context);
	if(th_->os_thread_){
		sce_thread_idle_lock(th_->gc_lock_);
		th_->wait_count++;
		while(th_->gc_res_){
			sce_thread_wait(th_->gc_lock_, th_->cond_);
		}
		atomic_store(&th_->gc_res_, true);
		th_->wait_count--;

		while (th_->wait_count < th_->thread_count){
			sce_thread_wait(th_->gc_lock_, th_->cond_);
		}
		if(vm_context != &vm_context->vm_ctx_->ctx_) delete_sce_context_thread_heap_memory(vm_context, acs_ctx_to_ctx_status(*vm_context).label_context_);
		for(Sce_VM_OS_Thread * t_ = th_->os_thread_; t_; t_ = t_->next_){
			if(vm_context = &t_->ctx_) continue;

			delete_sce_context_thread_heap_memory(&t_->ctx_, acs_ctx_to_ctx_status(t_->ctx_).label_context_->next_);
		}
	}
	Sce_Context_Heap_Table * ctx_heap_ = vm_context->c_heap.h_table_ + vm_context->c_heap.size_ - 1;
	Sce_VM_Symbol_Table * cxt_symbol_ = vm_context->now_vm_symbol_;
	Sce_VM_Label_Table_Context * ctx_label_ = acs_ctx_to_ctx_status(*vm_context).label_context_->next_;
	if(!vm_context->c_heap.size_) return;
	
	is_object_memory(vm_context->svrs_.svr + SCE_VIRTUAL_REGISTER_RETURN);
	while(ctx_label_){
		assert(ctx_label_->stack_point <= ctx_label_->stack_point_);
		for(size_t i = ctx_label_->stack_point; i < ctx_label_->stack_point_; ++i){
			is_object_memory(vm_context->sce_stack_.stack_mem_ + i);
		}
		ctx_label_ = ctx_label_->next_;
	}

	Sce_VM_Object_Table * ot_ = acs_ctx_to_root(*vm_context).obj_table_;
	while (ot_)	{
		is_object_memory(&ot_->svm);
		ot_ = ot_->next_;
	}
	Sce_VM_Symbol_Table * st_ = vm_context->vm_symbol_;
	while (st_){
		ot_ = st_->obj_table_;
		while (ot_)	{
			is_object_memory(&ot_->svm);
			ot_ = ot_->next_;
		}
		st_ = st_->next_;
	}
	if(vm_context->c_heap.size_ != 1){
		Sce_Context_Heap_Table * ctx_ = ctx_heap_ - 1;
		delete_sce_context_heap_memory_basic(ctx_heap_, &ctx_);
		Sce_Context_Heap_Table * heap_ = smart_realloc(Sce_Context_Heap_Table, vm_context->c_heap.h_table_, vm_context->c_heap.size_--);
		if(!heap_) return;
		vm_context->c_heap.h_table_ = heap_;
	}
	else{
		Sce_Context_Heap_Table * ctx_ = smart_calloc(Sce_Context_Heap_Table, 1);
		if(!ctx_) return;
		delete_sce_context_heap_memory_basic(ctx_heap_, &ctx_);
		s_free(ctx_heap_);
		vm_context->c_heap.h_table_ = ctx_;
	}
	if(th_){
		atomic_store(&th_->gc_res_, false);
		sce_cond_broadcast(th_->cond_);
		sce_thread_idle_unlock(th_->gc_lock_);
	}
}
void delete_sce_context_heap_memory_basic(Sce_Context_Heap_Table * heap_, Sce_Context_Heap_Table ** next_){
	if(!heap_) return;
	for(size_t i = 0; i < heap_->size_; ++i){
		delete_sce_object_memory(&heap_->heap_[i], next_);
	}

	s_free(heap_->heap_);
	
}

void delete_approximate_sce_context_heap_memory(Sce_Run_VM_Context* vm_context){
	Sce_Context_Heap_Table * ctx_heap_ = vm_context->c_heap.h_table_;
	Sce_VM_Symbol_Table * cxt_symbol_ = vm_context->now_vm_symbol_;
	if(!ctx_heap_) return;
	
	is_object_memory(vm_context->svrs_.svr + SCE_VIRTUAL_REGISTER_RETURN);
	while(ctx_heap_){
		Sce_Label_Context_Heap_Table * heap_ = ctx_heap_->heap_;
		while(heap_){
			check_face_member_object_memory(heap_->value_type, heap_->heap_memory_);
			heap_ = heap_;
		}
		ctx_heap_ = ctx_heap_;
	}
	ctx_heap_ = vm_context->c_heap.h_table_;
	if(cxt_symbol_ == &acs_ctx_to_root(*vm_context)) goto ROOT_GLOBAL_FILED_LABEL;
	Sce_VM_Object_Table * o_table;// = ctx_label_->obj_table_;
	while(o_table){
		check_memory_face_member_object_memory(&o_table->svm);
		o_table = o_table->next_;
	}
	cxt_symbol_ = &acs_ctx_to_root(*vm_context);
	//ctx_label_ = acs_ctx_to_ctx_status(*vm_context).label_context_;
	ROOT_GLOBAL_FILED_LABEL:
	//o_table = ctx_label_->obj_table_;
	while(o_table){
		check_memory_face_member_object_memory(&o_table->svm);
		o_table = o_table->next_;
	}
	if(ctx_heap_->size_ != 1){
		Sce_Context_Heap_Table * ctx_ = ctx_heap_ - 1;

		delete_sce_context_heap_memory_basic(ctx_heap_, &ctx_);
		
		s_free(ctx_heap_);
	}
	else{
		Sce_Context_Heap_Table * ctx_ = NULL;
		delete_sce_context_heap_memory_basic(ctx_heap_, &ctx_);
	}
}

void check_face_member_object_memory(Sce_Run_Value_Type type_, void * memory_){
	switch(type_){
		case E_Sce_Run_Obj_Value:
		break;
		case E_Sce_Run_Mem_Value:
		break;
		case E_Sce_Run_Array_Value:
		break;
		case E_Sce_Run_String_Value:
		break;
		default:
		break;
	}
}
void check_memory_face_member_object_memory(Sce_Virtual_Memory * v_memory){
	
	switch(v_memory->sce_run_value.value_type){
		case E_Sce_Run_Obj_Value:
		break;
		case E_Sce_Run_Mem_Value:
		break;
		case E_Sce_Run_Array_Value:
		break;
		case E_Sce_Run_String_Value:
			access_svr_sssvalue(*v_memory)->object_status.ctx_status = IS_GC_TARGET;
		break;
		default:
		break;
	}
}