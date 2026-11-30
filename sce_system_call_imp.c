#include "sce_system_call_imp.h"
#include "sce_run_error_func.h"
#include "sce_ctx_heap.h"
#include "sce_system_file.h"
#include "sce_os_name.h"
#define SYSTEM_CALL_IDX_ARGC_REGISTER 1
static ctx_error_t new_file_ptr(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, Sce_FILE sf){
	Sce_File_Objects * sce_fo = smart_malloc(Sce_File_Objects, 1);
	if(!sce_fo) return - 1;
	sce_fo->sf = sf;
	setting_object_gc_status(sce_fo->object_status);
	if(!set_new_heap_memory_table(&heap_->heap_, &heap_->size_, sce_fo, E_Sce_Run_File_Obj_Value)) return -2;
	if(!mem) return 1;
	access_svr_fovalue(*mem) = sce_fo;
	mem->sce_run_value.value_type = E_Sce_Run_File_Obj_Value;
	return 1;
}
static Sce_FILE get_svr_file_object(Sce_Virtual_Register* svr, ctx_error_t* error_check) {
	if (svr->sce_run_value.value_type == E_Sce_Run_File_Obj_Value) return access_svr_fovalue(*svr)->sf;
	*error_check = -1;
	return (Sce_FILE){0};
}

static void set_vm_context_svr_file(Sce_Run_VM_Context* vm_context, FILE* fp) {
	if(!set_new_heap_memory_table(&access_vm_ctx_label_heap_(*vm_context), &access_vm_ctx_label_heaps_(*vm_context).size_, fp, E_Sce_Run_File_Obj_Value))
	access_vm_ctx_for_throw(ctx_memory_allocation_failed,
			*vm_context);
}
static int sce_separator_read(uint8_t * buf, size_t size_, bool *error_check_) {
	if(size_ == 1){
		return (int32_t)*buf;
	}
	*error_check_ = false;
}


void sce_rflush(FILE * fp){
	int r = 0;

	if(feof(fp)) return;
	while ((r = getc(fp)) != '\n' && r != EOF);
}
static bool sce_rflush_system_call(FILE * fp) {
	sce_rflush(fp);
	return feof(fp);
}

static bool sce_wflush_system_call(FILE * fp) {
	int r = 0;
	return fflush(fp) != EOF;
}

#define OPEN_CHECK_PROCESS 0
#define OPEN_CHECK_ARGC1_VALUE -1
#define OPEN_CHECK_ARGC1_TYPE -2
#define OPEN_CHECK_ARGC2_TYPE -3
static Sce_FILE sce_system_call_open(Sce_Virtual_Register* offset_svr, ctx_error_t* open_check) {
	if (!is_svr_value_type(*offset_svr, E_Sce_Run_Int_Value)) {
		*open_check = OPEN_CHECK_ARGC1_TYPE;
		return (Sce_FILE){0};
	}
	int64_t id = access_svr_ivalue(*offset_svr);
	switch (id){
	case SCE_SYSTEM_STDOUT:
		*open_check = OPEN_CHECK_PROCESS;
		return sce_open_system_file(stdout);	
	case SCE_SYSTEM_STDERR:
		*open_check = OPEN_CHECK_PROCESS;
		return sce_open_system_file(stderr);
	case SCE_SYSTEM_STDIN:
		*open_check = OPEN_CHECK_PROCESS;
		return sce_open_system_file(stdin);
	default:
		*open_check = OPEN_CHECK_ARGC1_VALUE;
	}
	return (Sce_FILE){0};
}
static Sce_FILE sce_system_call_usr_open(Sce_Virtual_Register* offset_svr, ctx_error_t* open_check) {
	if (is_svr_value_type(*offset_svr, E_Sce_Run_String_Value)) {
		Sce_Virtual_Register * svr2 = offset_svr + 1;
		svr2 = sce_resolve_register_type(svr2);
		if (is_svr_value_type(*svr2, E_Sce_Run_String_Value)) {
			*open_check = OPEN_CHECK_PROCESS;
			return sce_open_file(access_svr_ssvalue(*offset_svr).str__, access_svr_ssvalue(*svr2).str__);
		}
		*open_check =  OPEN_CHECK_ARGC1_TYPE;
		return (Sce_FILE){0};
	}
	*open_check = OPEN_CHECK_ARGC2_TYPE;
	return (Sce_FILE){0};
}
static void sce_system_call_open_process(Sce_Run_VM_Context* vm_context) {
	Sce_Virtual_Register* args1 = get_svr(vm_context, 2);
	args1 = sce_resolve_register_type(args1);
	ctx_error_t open_check = 0;
	Sce_FILE fp = sce_system_call_open(args1, &open_check);
	switch (open_check){
	case OPEN_CHECK_ARGC1_VALUE:
		access_vm_ctx_for_throw(
			file_value_value_failed,
			*vm_context,
			access_svr_ivalue(*args1)
		);
		break;
	case OPEN_CHECK_ARGC1_TYPE:
		args1 = sce_resolve_register_type(args1);
		
		access_vm_ctx_for_throw(ctx_argc_type_failed,
			*vm_context, 1,
			run_value_type_str[E_Sce_Run_Int_Value],
			run_value_type_str[args1->sce_run_value.value_type]);
		break;
	case OPEN_CHECK_PROCESS:
		if(new_file_ptr(&access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), vm_context->c_heap.h_table_, fp) < 0) 
			access_vm_ctx_for_throw(ctx_memory_allocation_failed, *vm_context);
		break;
	default:
		assert(false);
	}
}
static void sce_system_call_open_usr_process(Sce_Run_VM_Context* vm_context) {
	Sce_Virtual_Register* args1 =
	get_svr(vm_context, 2);
	ctx_error_t open_check = 0;
	args1 = sce_resolve_register_type(args1);
	Sce_FILE fp = sce_system_call_usr_open(args1, &open_check);
	switch (open_check){
		case OPEN_CHECK_ARGC1_TYPE:
		access_vm_ctx_for_throw(ctx_argc_type_failed,
				*vm_context,
				1,
				run_value_type_str[E_Sce_Run_String_Value],
				run_value_type_str[args1->sce_run_value.value_type]
			);
			break;
		case OPEN_CHECK_ARGC2_TYPE:
			args1 = sce_resolve_register_type((args1 + 1));
			access_vm_ctx_for_throw(ctx_argc_type_failed,
				*vm_context,
				2,
				run_value_type_str[E_Sce_Run_String_Value],
				run_value_type_str[args1->sce_run_value.value_type]
			);
			break;
		case OPEN_CHECK_PROCESS:
			if(!fp.fp) {
				access_vm_ctx_for_throw(test_foo_failed, *vm_context);

			}
			else {
				if(new_file_ptr(&access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), vm_context->c_heap.h_table_, fp) < 0) 
				access_vm_ctx_for_throw(ctx_memory_allocation_failed, *vm_context);

			}
		break;
		default:
		assert(false);
	}
}

static void sce_system_call_open_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 < system_call_open_args_min__ || system_call_open_args_max__ < sce_inst->ope1) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'open' ",
			system_call_open_args_min__,
			system_call_open_args_max__,
			sce_inst->ope1
		);
		return;
	}
	if(system_call_open_args_min__ == sce_inst->ope1) sce_system_call_open_process(vm_context);
	else sce_system_call_open_usr_process(vm_context);
}
static void system_call_write_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 < system_call_write_args_min__ || system_call_write_args_max__ < sce_inst->ope1) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'write' ",
			system_call_write_args_min__,
			system_call_write_args_max__,
			sce_inst->ope1
		);
		return;
	}
	Sce_Virtual_Register* args1 =
		get_svr(vm_context, 2);
	Sce_Virtual_Register* args2 =
		get_svr(vm_context, 3);
	args1 = sce_resolve_register_type(args1);
	args2 = sce_resolve_register_type(args2);
	bool is_bin = false;
	/**
	 * WRITE(stdout, 1.48, OUT);
	 * WRITE(stdout, 1.58, BIN);
	 * fp = fopen("text.txt", "w");
	 * stdout = fopen(1);
	 **/

	if(system_call_write_args_min__ + 1 == sce_inst->ope1){
		Sce_Virtual_Register* args3 =
		get_svr(vm_context, 4);
		if(!is_svr_value_type(*args3, E_Sce_Run_Bool_Value)) return;
		args3 = sce_resolve_register_type(args3);
		is_bin = access_svr_bvalue(*args3);
	}
	uint32_t size_ = 0;
	bool is_ref = false;
	ctx_error_t check_ = 0;
	Sce_FILE arg_file_obj = get_svr_file_object(args1, &check_);
	if (check_ < 0) {
			access_vm_ctx_for_throw(ctx_argc_type_failed,
			*vm_context,
			2,
			run_value_type_str[E_Sce_Run_File_Obj_Value],
			run_value_type_str[args1->sce_run_value.value_type]
		);
		return;
	}
	if (!arg_file_obj.fp) {
		access_vm_ctx_for_throw(ctx_heap_null_found_failed,
			*vm_context,
			run_value_type_str[E_Sce_Run_File_Obj_Value]
		);
		return;
	}
	Sce_Run_Value_Type v_ty_;
	uint64_t res = 0;
	is_bin = IS_FILE(arg_file_obj.file, IS_BINARY_FILE);
	
	if(!is_bin){
		uint8_t* arg_buf = get_svr_value_to_str(&is_ref, &size_, args2);
		
		if (!arg_buf) {
			args2 = sce_resolve_register_type(args2);
			access_vm_ctx_for_throw(invalid_out_value_failed,
			*vm_context,
			run_value_type_str[args2->sce_run_value.value_type]);
		}
		else res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, uint8_t, arg_buf, size_);
		if (!is_ref) s_free(arg_buf);
	}
	else{
		args2 = sce_resolve_register_type(args2);
	switch (args2->sce_run_value.value_type){
		case E_Sce_Run_Null_Value:break;
		case E_Sce_Run_Bool_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, bool, &access_svr_bvalue(*args2), 1);
		break;
		
		case E_Sce_Run_Char_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, uint8_t, &access_svr_cvalue(*args2), 1);
		break;
		
		case E_Sce_Run_Int_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, uint64_t, &access_svr_ivalue(*args2), 1);
		break;
		case E_Sce_Run_Float_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, float, &access_svr_fvalue(*args2), 1);
		break;
		case E_Sce_Run_Double_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, double, &access_svr_dvalue(*args2), 1);
		break;
		case E_Sce_Run_String_Value:
		res = SYSTEM_CALL_WRITE__(arg_file_obj.fp, uint8_t, access_svr_sssvalue(*args2)->string_object.str__, access_svr_sssvalue(*args2)->string_object.size__);
		break;
		default:
			args2 = sce_resolve_register_type(args2);
			access_vm_ctx_for_throw(invalid_out_value_failed,
			*vm_context,
			run_value_type_str[args2->sce_run_value.value_type]
			);
			return;
		}
	}

	access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Int_Value;
	access_svr_ivalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = res;
}
static void system_call_close_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_close_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'close' ",
			system_call_close_args__,
			system_call_close_args__,
			sce_inst->ope1
		);
		return;
	}
	
	Sce_Virtual_Register* args1 =
	get_svr(vm_context, 2);
	args1= sce_resolve_register_type(args1);
	ctx_error_t check_ = 0;
	Sce_FILE arg_file_obj = get_svr_file_object(args1, &check_);
	if (check_ < 0) {
			access_vm_ctx_for_throw(ctx_argc_type_failed,
			*vm_context,
			2,
			run_value_type_str[E_Sce_Run_File_Obj_Value],
			run_value_type_str[args1->sce_run_value.value_type]
		);
		return;
	}
	sce_close_file(&arg_file_obj);
	arg_file_obj.fp = NULL;
	access_svr_fovalue(*args1)->sf = arg_file_obj;
	access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Int_Value;
	access_svr_ivalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = 0;
	
}
static void system_call_thread_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_thread_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'thread' ",
			system_call_thread_args__,
			system_call_thread_args__,
			sce_inst->ope2
		);
		return;
	}
	Sce_Virtual_Register * svr1 = get_svr(vm_context, 2);
	if(!is_svr_type(svr1, E_Sce_Run_Function_Object_Value)){
		access_vm_ctx_for_throw(ctx_value_type_failed, *vm_context, run_value_type_str[svr1->sce_run_value.value_type]);
		return;
	}
	void * st_ = access_svr_ffvalue(*svr1)->rv.nvalue;
	void * lt_ = access_svr_ffvalue(*svr1)->lvalue;
	switch (access_svr_ffvalue(*svr1)->type){
	case E_Sce_Run_Name:
		Sce_VM_OS_Thread * th_ = new_sce_os_thread(&acs_ctx_to_thread(*vm_context), vm_context, st_, lt_);
		access_svr_thvalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = th_;
		access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Thread_Value;

		break;
	case E_Sce_Run_Obj_Value:
		break;
	case E_Sce_Run_Stack_Value:
		break;
	case E_Sce_Run_Array_Value:
		break;
	case E_Sce_Run_String_Value:
		break;
	default:
		access_vm_ctx_for_throw(ctx_value_type_failed, *vm_context, run_value_type_str[access_svr_ffvalue(*svr1)->type]);

	}
}
static void system_call_os_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_os_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'os' ",
			system_call_os_args__,
			system_call_os_args__,
			sce_inst->ope1
		);
		return;
	}
	const uint8_t * os_ = sce_compiler_os_strings;
	U8_String_Buffers u8;
	size_t i = strlen(os_);
	init_u8_string_buffers(&u8, i);
	append_u8_byte_u8_string_basic(&u8, os_, i);
	new_sce_string_heap(&access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), vm_context->c_heap.h_table_ + vm_context->c_heap.size_ - 1, &u8);
}
static void system_call_rflush_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_rflush_args__) {
			access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
				"'rflush' ",
				system_call_rflush_args__,
				system_call_rflush_args__,
				sce_inst->ope1
			);
			return;
		}
		Sce_Virtual_Register* args1 =
			get_svr(vm_context, 2);
		args1= sce_resolve_register_type(args1);
	if(!is_svr_type(args1, E_Sce_Run_File_Obj_Value)){
		access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
				2,
				run_value_type_str[E_Sce_Run_File_Obj_Value],
				run_value_type_str[args1->sce_run_value.value_type]
			);
	}	
	if (!access_svr_fovalue(*args1)->sf.fp) {
		access_vm_ctx_for_throw(ctx_heap_null_found_failed,
			*vm_context,
				run_value_type_str[E_Sce_Run_File_Obj_Value]
		);
		return;
	}
	bool is_ = sce_rflush_system_call(access_svr_fovalue(*args1)->sf.fp);
	set_register_bool_value(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), is_);
}
static void system_call_wflush_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_wflush_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'wflush' ",
			system_call_wflush_args__,
			system_call_wflush_args__,
			sce_inst->ope1
		);
		return;
	}
	Sce_Virtual_Register* args1 =
		get_svr(vm_context, 2);
	args1= sce_resolve_register_type(args1);
	if(!is_svr_type(args1, E_Sce_Run_File_Obj_Value)){
		access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
			2,
			run_value_type_str[E_Sce_Run_File_Obj_Value],
			run_value_type_str[args1->sce_run_value.value_type]
		);
	}
	if (!access_svr_fovalue(*args1)->sf.fp) {
		access_vm_ctx_for_throw(ctx_heap_null_found_failed,
			*vm_context,
			run_value_type_str[E_Sce_Run_File_Obj_Value]
		);
		return;
	}
	bool is_ = sce_wflush_system_call(access_svr_fovalue(*args1)->sf.fp);

	set_register_bool_value(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), is_);

}

static void system_call_read_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_read_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'read' ",
			system_call_read_args__,
			system_call_read_args__,
			sce_inst->ope1
		);
		return;
	}
	Sce_Virtual_Register* args1 =
		get_svr(vm_context, 2);
	args1= sce_resolve_register_type(args1);

	ctx_error_t check_ = 0;
	Sce_FILE arg_file_obj = get_svr_file_object(args1, &check_);
	if (check_ < 0) {

		args1 = sce_resolve_register_type(args1);
		access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
			2,
			run_value_type_str[E_Sce_Run_File_Obj_Value],
			run_value_type_str[args1->sce_run_value.value_type]
		);
		return;
	}
	else {
		if (!arg_file_obj.fp) {
			access_vm_ctx_for_throw(ctx_heap_null_found_failed,
				*vm_context,
				run_value_type_str[E_Sce_Run_File_Obj_Value]
			);
			return;
		}
	}
	Sce_Virtual_Register * args2 = 
	get_svr(vm_context, 3);
	args2 = sce_resolve_register_type(args2);
	int64_t read_len_ = -1;
	/*
	if (!is_svr_type(args2, E_Sce_Run_Int_Value)) {
		ctx_argc_type_failed(
			vm_context->vm_error_status,
			3,
			run_value_type_str[E_Sce_Run_Int_Value],
			run_value_type_str[args2->sce_run_value.value_type]
		);
		return;
	}
	*/
	//Sce_Virtual_Register * args3 = 
	//get_svr(vm_context, 4);
	//args3 = sce_resolve_register_type(args3);
	int sep_v_ = EOF;
	
	if (is_svr_type(args2, E_Sce_Run_Char_Value)) {
		sep_v_ = sce_separator_read(&access_svr_cvalue(*args2),  1, &check_);
	}
	else if (is_svr_type(args2, E_Sce_Run_String_Value)) {
		bool check_ = true;
		sep_v_ = sce_separator_read(access_svr_ssvalue(*args2).str__,  access_svr_ssvalue(*args2).index__, &check_);
		if(!check_){
			access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
				4,
				run_value_type_str[E_Sce_Run_String_Value],
				run_value_type_str[args2->sce_run_value.value_type]
			);
			return;
		}
	}
	else if (is_svr_type(args2, E_Sce_Run_Int_Value)) {
		read_len_ = access_svr_ivalue(*args2);

	}
	else{
		access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
			4,
			run_value_type_str[E_Sce_Run_String_Value],
			run_value_type_str[args2->sce_run_value.value_type]
		);
		return;
	}
	bool is_bin = IS_FILE(arg_file_obj.file, IS_BINARY_FILE);
	if(!is_bin) sce_read_system_call(vm_context, &access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), arg_file_obj.fp, read_len_, sep_v_);
	else sce_binary_read_system_call(vm_context, &access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN), arg_file_obj.fp, read_len_, sep_v_);
}

static void system_call_sp_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_sp_size_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'sp' ",
			system_call_sp_size_args__,
			system_call_sp_size_args__,
			sce_inst->ope1
		);
		return;
	}
	access_svr_ivalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = vm_context->sce_stack_.stack_point_;
	access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Int_Value;
}

static void system_call_sp_size_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_sp_size_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'sp_size' ",
			system_call_sp_size_args__,
			system_call_sp_size_args__,
			sce_inst->ope1
		);
		return;
	}
	
	access_svr_ivalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = vm_context->sce_stack_.stack_size_;
	access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Int_Value;
}

static void system_call_sys_proc_basic(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
	if (sce_inst->ope1 != system_call_sys_proc_args__) {
		access_vm_ctx_for_throw(system_call_overload_found_failed,
			*vm_context,
			"'sys_proc' ",
			system_call_sys_proc_args__,
			system_call_sys_proc_args__,
			sce_inst->ope1
		);
		return;
	}
	Sce_Virtual_Register * args2 = 
	get_svr(vm_context, 2);
	args2 = sce_resolve_register_type(args2);
	int res_ = 0;
	if (is_svr_type(args2, E_Sce_Run_String_Value)) {
		res_ = system(access_svr_ssvalue(*args2).str__);
	}
	else{
		access_vm_ctx_for_throw(
			ctx_argc_type_failed,
				*vm_context,
			2,
			run_value_type_str[E_Sce_Run_String_Value],
			run_value_type_str[args2->sce_run_value.value_type]
		);
		return;
	}
	access_svr_ivalue(access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN)) = res_;
	access_vm_ctx_svr(*vm_context, SCE_VIRTUAL_REGISTER_RETURN).sce_run_value.value_type = E_Sce_Run_Int_Value;
}

void system_call_sce_vm(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	Sce_Virtual_Register* system_call_idx =
		get_svr(vm_context, SYSTEM_CALL_IDX_ARGC_REGISTER);
	if (is_svr_value_type(*system_call_idx, E_Sce_Run_Int_Value)) {
		if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_WRITE) system_call_write_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_READ) system_call_read_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_OPEN) sce_system_call_open_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_CLOSE) system_call_close_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_OS) system_call_os_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_RFLUSH) system_call_rflush_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_WFLUSH) system_call_wflush_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_SP) system_call_sp_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_SP_SIZE) system_call_sp_size_basic(vm_context, sce_inst);
		else if (access_svr_ivalue(*system_call_idx) == SYSTEM_CALL_SYS_PROC)  system_call_sys_proc_basic(vm_context, sce_inst);
		else {
			access_vm_ctx_for_throw(
			system_call_failed,*vm_context,
				access_svr_ivalue(*system_call_idx)
			);
		}
	}
	else 
	access_vm_ctx_for_throw(
			system_call_type_failed,*vm_context);
}

static void sce_binary_read_system_call(Sce_Run_VM_Context* vm_context, Sce_Virtual_Register * svrr, FILE * in_fp, int64_t len, int sep_c) {

	size_t len_ = 0;

	if(len <= -1 || sep_c == EOF){
		long tmp_ = ftell(in_fp);
		if(tmp_ < 0)  goto TEST_FOO_LABEL;	
		if(fseek(in_fp, 0, SEEK_END) != 0)goto TEST_FOO_LABEL;	
		long file_size_ = ftell(in_fp);

		if(file_size_ < 0) goto TEST_FOO_LABEL;			
		if(fseek(in_fp, tmp_, SEEK_SET) != 0)goto TEST_FOO_LABEL;
		len_ = (size_t)file_size_ - (size_t)tmp_;

	}
	else len_ = (size_t)len;
	uint8_t * byte_ = smart_malloc(uint8_t, len_);
	if(!byte_ && len_) { 
		access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,*vm_context);
		return;
	}

	size_t res_ = SYSTEM_CALL_READ__(in_fp, byte_, len_);
	if(res_ != len_){
		if(res_){
			uint8_t * byte1_ = smart_realloc(uint8_t, byte_, res_);
			if(!byte1_){
				s_free(byte_);
				access_vm_ctx_for_throw(ctx_memory_allocation_failed, *vm_context);
				return;
			}
			byte_ = byte1_;
		}
		else{
			s_free(byte_);
		}
	}
	new_sce_bytes(svrr, byte_, res_, &access_vm_ctx_label_heap_(*vm_context), &access_vm_ctx_label_heaps_(*vm_context).size_);
	return;
	TEST_FOO_LABEL:
	access_vm_ctx_for_throw(test_foo_failed, *vm_context);
}

static void sce_read_system_call(Sce_Run_VM_Context* vm_context, Sce_Virtual_Register * svr1, FILE * in_fp, int64_t len, int sep_c) {
	svr1->sce_run_value.value_type = E_Sce_Run_String_Value;
	access_svr_sssvalue(*svr1) = smart_malloc(Sce_Strings, 1);
	if (!access_svr_sssvalue(*svr1)) return;
	init_u8_string_buffers(&access_svr_sssvalue(*svr1)->string_object, 20);
	set_new_heap_memory_table(&access_vm_ctx_label_heap_(*vm_context), &access_vm_ctx_label_heaps_(*vm_context).size_, access_svr_sssvalue(*svr1), svr1->sce_run_value.value_type);
	size_t i = 0;
	size_t s = len >= 0 ? (size_t)len : SIZE_MAX;
	int c_;
	while (c_ = sce_putchar_call(in_fp, sep_c)) {
		if(i == s)break;
		append_u8_byte_u8_string_buffer(&access_svr_sssvalue(*svr1)->string_object, c_);
		i++;
	}
}






