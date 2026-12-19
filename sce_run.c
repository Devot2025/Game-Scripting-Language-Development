#include "sce_run.h"

#include "sce_runtuime_gc.h"
#include "sce_built_in_functions.h"
#include "sce_run_vm_helper.h"
#include "sce_built_in_functions.h"
#include "sce_cmp_operator.h"
#include "sce_operator_process.h"
#include "sce_mov_process.h"
#include "sce_ir_helper.h"
#include "sce_search_symbols.h"
#include "sce_ctx_heap.h"
#include "sce_system_call_imp.h"
#include "sce_ctx_allocation.h"
#include "sce_ctx_setter_symbols.h"
#include "sce_register_func.h"
#include "sce_module_call.h"
#include "sce_dynamic_link.h"
#include "sce_vector.h"
#include "sce_ctx_os_thread.h"
#include "sce_stack_alloc.h"
#include "sce_ctx_exception.h"

static Sce_Run_VM_Context gen_sce_vm_context(void) {
	return (Sce_Run_VM_Context) { 0 };
}

static void new_sce_vm_context(Sce_VM_Context * vm_ctx, Sce_Binary_Section inst_){
	vm_ctx->bytecode_ = inst_;
	vm_ctx->inst_ = inst_.instructions;
	//valloc()
	vm_ctx->thread_ = NULL;
	smart_memset_0(&vm_ctx->root_symbol_, Sce_VM_Symbol_Table, 1);
	//sce_thread_cond_dynamic_initalized(vm_ctx->thread_.cond_);
	//sce_thread_lock_dynamic_initalized(vm_ctx->thread_.gc_lock_);
	//sce_thread_lock_dynamic_initalized(vm_ctx->thread_.lock_fld_);
	//sce_atomic_store(&vm_ctx->thread_.gc_res_, false);
	//vm_ctx->thread_.os_thread_ = NULL;
	//vm_ctx->thread_.thread_count = vm_ctx->thread_.wait_count = 0;
	smart_memset_0(&vm_ctx->ctx_, Sce_Run_VM_Context, 1);
	vm_ctx->ctx_.vm_ctx_ = vm_ctx;
	acs_ctx_to_ctx_status(vm_ctx->ctx_).vm_error_status.throw_reg_ = &access_vm_ctx_svrr(vm_ctx->ctx_);
}

static Sce_Binary_Machine_Instructions* get_name_init_label_vm_context(Sce_Run_VM_Context* sce_vm_context) {
	return sce_vm_context->now_vm_symbol_->init_label_;
}
static void end_test_stack_memory_valid(Sce_Run_VM_Context * vm_){
	if(acs_ctx_to_ctx_status(*vm_).vm_error_status.unwind_ != 0) return;
	if(vm_->sce_stack_.stack_mem_ || vm_->sce_stack_.stack_point_ || vm_->sce_stack_.stack_size_) {
		printf("\nDETECTED INVALID STACK MEMORY...\n\n");
		printf("\nADDRESS%p SP %"PRIu32" SZ %"PRIu32"\n\n", (void *)vm_->sce_stack_.stack_mem_, vm_->sce_stack_.stack_point_, vm_->sce_stack_.stack_size_);
		abort();
	}
}


static void run_collect_label_sce_vm_context(Sce_Run_VM_Context* sce_vm_context) {
	if (!sce_vm_context->vm_ctx_->bytecode_.instructions || !sce_vm_context->vm_ctx_->bytecode_.count) return;
	uint8_t is_label_mode = 0x0;
	Sce_Binary_Machine_Instructions* end =
		sce_vm_context->vm_ctx_->bytecode_.instructions + sce_vm_context->vm_ctx_->bytecode_.count;
	while (sce_vm_context->vm_ctx_->inst_ &&
		sce_vm_context->vm_ctx_->inst_ >= sce_vm_context->vm_ctx_->bytecode_.instructions &&
		sce_vm_context->vm_ctx_->inst_ < end) {
		switch (sce_vm_context->vm_ctx_->inst_->sce_bmr_code) {
		case E_SCE_BINARY_INST_NAME__:
			if (check_global_module_name(access_inst_symbol_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *sce_vm_context->vm_ctx_->inst_))) {

				is_label_mode = GLOBAL_LABEL;
				break;
			}
			is_label_mode = LOCAL_LABEL;

			set_module_name_sce_vm(
				sce_vm_context
			);
			break;
		case E_SCE_BINARY_INST_OPE_LINK_FUNCTION__:
			set_ope_label_sce_vm(sce_vm_context);
			break;
		case E_SCE_BINARY_INST_LABEL__:

			if (is_label_mode & GLOBAL_LABEL) {
				set_global_label_name_sce_vm(
					sce_vm_context
				);
			}
			else if (is_label_mode & LOCAL_LABEL) {

				set_label_name_sce_vm(
					sce_vm_context
				);

			}
			is_label_mode |= INIT_FINISHED;

			break;
		default:
			if (is_label_mode == GLOBAL_LABEL) {
				set_global_init_label_name_isce_vm(sce_vm_context);

				is_label_mode |= INIT_FINISHED;
			}
			else if (is_label_mode == LOCAL_LABEL) {
				set_init_label_name_isce_vm(sce_vm_context);

				is_label_mode |= INIT_FINISHED;
			}
		}
		sce_vm_context->vm_ctx_->inst_++;
	}
}

void run_sce_vm_context_basic(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	if (!sce_vm_context->vm_ctx_->bytecode_.instructions || !sce_vm_context->vm_ctx_->bytecode_.count) return;
	Sce_Binary_Machine_Instructions* end =
		sce_vm_context->vm_ctx_->bytecode_.instructions + sce_vm_context->vm_ctx_->bytecode_.count;
	while (sce_inst && sce_vm_context->vm_ctx_->bytecode_.instructions <= sce_inst && sce_inst < end) {
		switch (
			sce_inst->sce_bmr_code
			) {
				
		case E_SCE_BINARY_INST_INC__:
			inc_sce_vm_context(sce_vm_context, &sce_inst);
		break;
		case E_SCE_BINARY_INST_DEC__:
			dec_sce_vm_context(sce_vm_context, &sce_inst);
		break;
		case E_SCE_BINARY_INST_ADD__:
			add_sce_vm_context(sce_vm_context, &sce_inst);
			break;
		case E_SCE_BINARY_INST_SUB__:
			sub_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_MUL__:
		
			mul_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_DIV__:
			div_sce_vm_context(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_MOD__:
			mod_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_AND__:
		case E_SCE_BINARY_INST_OR__:
		case E_SCE_BINARY_INST_XOR__:
		case E_SCE_BINARY_INST_SHL__:
		case E_SCE_BINARY_INST_SHR__:
			bitwise_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ACCESS_ITER_START__:
			sce_access_iter_start(sce_vm_context, &sce_inst);
		break;
		case E_SCE_BINARY_INST_ACCESS_ITER_END__:
			sce_access_iter_end(sce_vm_context, &sce_inst);
		break;
		case E_SCE_BINARY_INST_ACCESS_ITER_NXT_:
			sce_access_iter_nxt(sce_vm_context, &sce_inst);
		break;
		case E_SCE_BINARY_INST_INDIRECT_CALL__:
			indirect_sce_label(sce_vm_context, &sce_inst);
			break;
		case E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__:
			access_sce_label(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__:
			access_sce_member(sce_vm_context, sce_inst);

			break;
		case E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__:
			sce_access_array(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ARRAY_SIZE__:
			sce_array_size(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__:
			access_ctx_dynamic_symbols(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_LINK_FUNCTION__:
			symbol_ctx_link_function(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_CALL__:
			call_sce_label(sce_vm_context, &sce_inst);
			break;
		case E_SCE_BINARY_INST_RET__:

			if(!return_sce_label(sce_vm_context, &sce_inst)) return;

			break;

		case E_SCE_BINARY_INST_SAVE_REGISTER_STACK__:
			sce_save_register_to_stack(sce_vm_context->svrs_.svr, &sce_vm_context->sce_stack_, sce_inst, sce_vm_context);
			break;
		case E_SCE_BINARY_INST_LOAD_REGISTER_STACK__:
			sce_load_register_to_stack(sce_vm_context->svrs_.svr, &sce_vm_context->sce_stack_, sce_inst, sce_vm_context);
			break;
		case E_SCE_BINARY_INST_ADD_SSTACK_POINT__:
			add_sstack_points_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SUB_SSTACK_POINT__:
			sub_sstack_points_sce_vm_context(sce_vm_context, sce_inst);
				
			break;
		case E_SCE_BINARY_INST_ADD_STACK_POINT__:
			add_stack_points_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SUB_STACK_POINT__:
			sub_stack_points_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ADD_STACK__:
			add_stack_point_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SUB_STACK__:
			sub_stack_point_sce_vm_context(sce_vm_context, sce_inst);

			break;

		case E_SCE_BINARY_INST_TEST__:
			test_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_NOTL__:
			logical_not_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_NOT__:
			bitwise_not_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_EQ__:
			eq_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_NEQ__:
			neq_sce_vm_context(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_LSEQ__:
			leq_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_LS__:
			ls_sce_vm_context(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_GTEQ__:
			geq_sce_vm_context(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_GT__:
			gt_sce_vm_context(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_JMP__: {
			ctx_error_t i;
			i = set_new_label_vm_context(sce_vm_context, &sce_inst);
			if (i == -2) {
				access_vm_ctx_for_throw(
					ctx_label_define_failed, *sce_vm_context, sce_inst->ope1);
			}
			else if (i == -3) {
				access_vm_ctx_for_throw(
				ctx_invalid_value_failed,*sce_vm_context);
			}
			else if (i == -1) {
				access_vm_ctx_for_throw(
				ctx_memory_allocation_failed, *sce_vm_context);
			}
			else if (i == 1) {
				continue;
			}
			else if (i == 2) {
				return;
			}
			else if (i == 3) break;
			else assert(false);
		}
			break;
		case E_SCE_BINARY_INST_SYSTEM_CALL__:
			system_call_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_STKR__:
			sce_stack_remove(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SAVE_REGISTER__:
			sce_save_register_to_tail_register(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_LOAD_REGISTER__:
			sce_load_register_to_tail_register(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_RRALLOC__:
			rralloc_sce_vm_context_local(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_RALLOC__:

			ralloc_sce_vm_context_local(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_ALLOC__:
			alloc_sce_vm_context_memory(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_MOV__:
			mov_sce_vm(sce_vm_context, sce_inst);

			break;
		case E_SCE_BINARY_INST_NMOV__:
			nmov_sce_vm(sce_vm_context, sce_inst);
			break;
			
		case E_SCE_BINARY_INST_MMOV__:

			mmov_sce_vm(sce_vm_context, sce_inst);

			break;
		case E_SCE_BINARY_INST_MRMOV__:
		
			mrov_sce_vm(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_RRMOV__:
			rrmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_RMOV__:
			rmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_VMOV__:
			vmov_sce_vm(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_BMOV__:
			bmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_CMOV__:
			cmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_IMOV__:
			imov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_FMOV__:
			fmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_DMOV__:
			dmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SLT_IDX__:
			select_index_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_SMOV__:
			smov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_STKMOV__:
			stkmov_sce_vm(sce_vm_context, sce_inst);
			break;

		case E_SCE_BINARY_INST_OMOV__:

			omov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_RMMOV__:

			rmmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_RMRMOV__:
			rmrov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_FFMOV__:
			ffmov_sce_vm(sce_vm_context, sce_inst);
		break;
		case E_SCE_BINARY_INST_NFRMOV__:
			nfrmov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_AMOV__:
			amov_sce_vm(sce_vm_context, sce_inst);
			break;
		case E_SCE_BINARY_INST_FILED_CHECKER__:

			if(!access_sce_event_check(sce_vm_context, &sce_inst)) continue;
			
			break;
		break;
		case E_SCE_BINARY_INST_OTMOV__:

		otmov_sce_vm(sce_vm_context, sce_inst);
		break;
		default:
			break;
		}
		if (acs_ctx_to_ctx_status(*sce_vm_context).vm_error_status.unwind_ != 0) {
			if(!exception_unwind_process(sce_vm_context, &sce_inst)){
				runtime_serious_error_process(sce_vm_context);
				break;
			}
			acs_ctx_to_ctx_status(*sce_vm_context).vm_error_status.unwind_ = 0;
		}
		sce_vm_thread_wait(sce_vm_context);
		sce_inst++;
	}

}
static void owner_mov_root_heap(Sce_VM_OS_Thread * th_) {
	//sce_thread_idle_lock(acs_ctx_to_thread(th_->ctx_).lock_);
	const Sce_Run_VM_Context *root_ctx_ = &th_->ctx_.vm_ctx_->ctx_;
	Sce_Run_VM_Context *th_ctx_ = &th_->ctx_;
	if(th_ctx_->c_heap.h_table_->size_){
		Sce_Label_Context_Heap_Table * h_ = smart_realloc(Sce_Label_Context_Heap_Table, root_ctx_->c_heap.h_table_->heap_, root_ctx_->c_heap.h_table_->size_ + th_ctx_->c_heap.h_table_->size_);
		if(!h_){
			access_vm_ctx_for_throw(
			ctx_memory_allocation_failed,*th_ctx_);
		}
		else{
			smart_memcpy_p(h_ + root_ctx_->c_heap.h_table_->size_, th_ctx_->c_heap.h_table_, Sce_Label_Context_Heap_Table, th_ctx_->c_heap.h_table_->size_);
			root_ctx_->c_heap.h_table_->size_ += th_ctx_->c_heap.h_table_->size_;
			root_ctx_->c_heap.h_table_->heap_ = h_;
			th_ctx_->c_heap.h_table_->heap_ = NULL;
			th_ctx_->c_heap.h_table_->size_ = 0;
		}
	}
	//acs_ctx_to_thread(th_->ctx_).thread_count--;
	//sce_thread_idle_unlock(acs_ctx_to_thread(th_->ctx_).lock_);
}

void * run_sce_vm_context_thread(void * argc) {
	Sce_VM_OS_Thread *th_ = (Sce_VM_OS_Thread *)argc;
	Sce_Run_VM_Context* sce_vm_context = &th_->ctx_;
	Sce_Binary_Machine_Instructions* sce_inst = th_->inst_;
	Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(sce_vm_context->c_heap.h_table_, sce_vm_context->c_heap.size_);
	if(!h_){
			access_vm_ctx_for_throw(
		ctx_memory_allocation_failed, *sce_vm_context);
		//sce_thread_idle_lock(acs_ctx_to_thread(*sce_vm_context).lock_);
		//acs_ctx_to_thread(*sce_vm_context).thread_count--;
		//sce_thread_idle_unlock(acs_ctx_to_thread(*sce_vm_context).lock_);

		return NULL;
	}
	
	Sce_Binary_Machine_Instructions* next_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*sce_vm_context).label_context_, &access_run_vm_ctx_to_bytecode(*sce_vm_context).bytes, sce_inst);
	run_sce_vm_context_basic(sce_vm_context, next_);
	owner_mov_root_heap(th_);
	
	//sce_vm_context->thread_->thread_count--;
	return NULL;
}

/**
 * 
void run_sce_vm_context_create_thread(Sce_VM_Context_Thread_ * th_, Sce_Run_VM_Context * ctx_) {
	
}
*/
static void run_sce_vm_context_thread_basic(Sce_Run_VM_Context* sce_vm_context, Sce_Binary_Machine_Instructions* sce_inst) {
	
	run_sce_vm_context_basic(sce_vm_context, sce_inst);
	end_test_stack_memory_valid(sce_vm_context);
}

#define check_init_label_(ctx__) (ctx__).now_vm_symbol_->init_label_ = NULL
static void global_start_sce_vm_context(Sce_Run_VM_Context* sce_vm_context) {
	Sce_VM_Symbol_Table* global_module_ = get_global_module_symbol_table(*sce_vm_context);
	sce_vm_context->now_vm_symbol_ = global_module_;
	(void)set_new_init_label_vm_context_table(&acs_ctx_to_ctx_status(*sce_vm_context).label_context_, sce_vm_context->now_vm_symbol_->init_label_);
	sce_vm_context->c_heap.h_table_ = new_sce_context_heap_table(NULL, 0);
	sce_vm_context->c_heap.size_++;
	sce_vm_context->c_heap.heap_sum_heap_ = 0;
	
	run_sce_vm_context_thread_basic(sce_vm_context, global_module_->init_label_);

	check_init_label_(*sce_vm_context);
	acs_ctx_to_ctx_status(*sce_vm_context).label_context_ = NULL;
}
static void set_vm_ctx_dy_link(Sce_Run_VM_Context * sce_vm_ctx){
	sce_vm_ctx->ctx_dy_link = new_dynamic_link(sce_vm_ctx->vm_ctx_->bytecode_.d_count, sce_vm_ctx->vm_ctx_->bytecode_.os_dy_link, &sce_vm_ctx->vm_ctx_->bytecode_.rpath);
	if(IS_DYNAMIC_LINK_ERROR(sce_vm_ctx->ctx_dy_link.status_, IS_DYNAMIC_LINK_ALLOC_ERROR)){
		tmp_printf_e(
			"error : Memory allocation failed.\n"
		);
	}
	if(IS_DYNAMIC_LINK_ERROR(sce_vm_ctx->ctx_dy_link.status_, IS_DYNAMIC_LINK_OPEN_ERROR)){
		tmp_printf_e(
			"error : dynamic link open failed.\n"
		);
	}
}
void start_sce_vm_context(Sce_VM_Context * vm_ctx_, Sce_Binary_Section sce_vm_inst) {
	new_sce_vm_context(vm_ctx_, sce_vm_inst);	

	set_vm_ctx_dy_link(&vm_ctx_->ctx_);	
	run_collect_label_sce_vm_context(&vm_ctx_->ctx_);
	global_start_sce_vm_context(&vm_ctx_->ctx_);
	set_global_built_in_function(&vm_ctx_->ctx_);
	
}

void run_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, const uint8_t* name_) {

	Sce_VM_Symbol_Table* module_ = get_module_symbol_table(sce_vm_context, name_);
	sce_vm_context->c_heap.heap_sum_heap_ = 0;
	if (!module_) return;
	Sce_Binary_Machine_Instructions* sce_name_init_inst = module_->init_label_;
	if (sce_name_init_inst) {
		sce_vm_context->now_vm_symbol_ = module_;
		(void)set_new_init_label_vm_context_table(&acs_ctx_to_ctx_status(*sce_vm_context).label_context_, sce_vm_context->now_vm_symbol_->init_label_);
		run_sce_vm_context_thread_basic(sce_vm_context, sce_name_init_inst);
		sce_vm_context->now_vm_symbol_->init_label_ = NULL;
		acs_ctx_to_ctx_status(*sce_vm_context).label_context_ = NULL;
	}

	sce_vm_context->c_heap.heap_sum_heap_ = 0;
	Sce_Binary_Machine_Instructions* sce_inst = set_start_vm_context(sce_vm_context, module_);
	run_sce_vm_context_thread_basic(sce_vm_context, sce_inst);
}
static Sce_VM_Symbol_Table* search_direct_ctx_symbols(Sce_VM_Symbol_Table * s_tbl, uint8_t * beg_, size_t len_){

	while(s_tbl){

		uint32_t n_len_ = u8strlen_u32(s_tbl->module_name_);
		if(n_len_ == len_) {
			if(smart_memsame(beg_, s_tbl->module_name_, uint8_t, len_)) return s_tbl;
		}
		s_tbl = s_tbl->next_;
	}
	return NULL;
}
static Sce_Binary_Machine_Instructions* search_direct_ctx_label(Sce_VM_Symbol_Table * s_tbl sce_no_used_attribute, uint8_t * beg_ sce_no_used_attribute, size_t len_ sce_no_used_attribute){
	/*
	if(*beg_ == '%') return NULL;
	for(size_t i = 0; i < s_tbl->label_table_.size_; ++i){
		size_t n_len_ = strlen(s_tbl->label_table_.label_address_[i]->scope2);
		if(n_len_ == len_) {
			
			if(smart_memsame(beg_, s_tbl->label_table_.label_address_[i]->scope2, uint8_t, len_)) {
				return *(s_tbl->label_table_.label_address_ + i);
			}
		}
	}
	*/
	return NULL;
}
const Sce_Virtual_Memory* sce_direct_name_var_name_symbol(Sce_VM_Symbol_Table * sy_, const uint8_t * var_name_) {
	const Sce_VM_Object_Table * src_ = search_object_symbol(sy_->obj_table_, var_name_);
	return &src_->svm;
}



Sce_Virtual_Memory sce_owner_mov_memory_basic(const Sce_Virtual_Memory * src_ sce_no_used_attribute, Sce_Run_VM_Context * cxt_ sce_no_used_attribute) {
	return (Sce_Virtual_Memory){0};
}

Sce_Virtual_Memory sce_owner_mov_memory(const Sce_Virtual_Memory * src_, Sce_Run_VM_Context * cxt_) {
	Sce_Virtual_Memory dst_ = *src_;
	Sce_Context_Heap_Table * ht_ = cxt_->c_heap.h_table_;
	is_object_memory(&dst_);
	
	for(size_t i = 0;i < ht_->size_; ++i){
		//Sce_Label_Context_Heap_Table * lht_  = ht_->heap_;
	}
	return dst_;	
}


sce_vm_ope_min_t direct_name_modules_sce_vm_context(Sce_Run_VM_Context* sce_vm_context, uint8_t* symbols, Sce_Virtual_Memory * arg, size_t argc) {
	uint8_t * start_ = symbols;
	uint8_t * end_ = symbols;
	Sce_VM_Symbol_Table * s_tbl_ = NULL;
	bool is_=false;
	while(*end_){
		if(*end_ == ':'){
			if(!is_){
				is_ = true;
			}
			else{

				size_t region_ = (size_t)end_ - (size_t)start_ - 1;
				if(!region_) break;
				s_tbl_ = search_direct_ctx_symbols(sce_vm_context->vm_symbol_, start_, region_);
				if(!s_tbl_)break;
				
				
				start_ = ++end_;


				goto Process_Label;
			}
		}
		end_++;
	}
	return -1;
	Process_Label:

	while(*end_)end_++;

	size_t region_ = (size_t)end_ - (size_t)start_;

	if(!region_) return -1;
	
	Sce_Binary_Machine_Instructions* ins = search_direct_ctx_label(s_tbl_, start_, region_);

	if(!ins) return -2;

	if (ins->ope1 != argc + 1) {
		access_vm_ctx_for_throw(
		ctx_function_argc_failed, *sce_vm_context,
			access_inst_symbol_type(sce_vm_context->vm_ctx_->bytecode_.bytes.c_bytes_, *ins),
			(uint32_t)argc,
			ins->ope1
		);
		return -4;
	}

	Sce_Context_Heap_Table * h_ = new_sce_context_heap_table(sce_vm_context->c_heap.h_table_, sce_vm_context->c_heap.size_);
	if(!h_){		
		access_vm_ctx_for_throw(
		ctx_memory_allocation_failed, *sce_vm_context);
		return -5;
	}


	sce_vm_context->c_heap.h_table_ = h_;
	sce_vm_context->c_heap.size_++;
	Sce_Binary_Machine_Instructions* next_ = set_new_label_vm_context_table(&acs_ctx_to_ctx_status(*sce_vm_context).label_context_, &access_run_vm_ctx_to_bytecode(*sce_vm_context).bytes, ins);
	if(!next_) return -6;
	if(SCE_VIRTUAL_GENERAL_REGISTER_MAX >= 2 + argc){
		
		smart_memcpy_p(sce_vm_context->svrs_.svr + 2, arg, Sce_Virtual_Memory, argc);
	}
	else{
		
		size_t idx_ = argc - SCE_VIRTUAL_GENERAL_REGISTER_MAX - 1;
		Sce_Virtual_Memory * stacks_ = sce_type_stack_point_memory_alloc(sce_vm_context->sce_stack_.stack_mem_,idx_);
		//smart_realloc(Sce_Virtual_Memory, sce_vm_context->sce_stack_.stack_mem_, idx_);
		ctx_error_t st_ = get_sp_return_address_process(stacks_);
		if(st_ == 0){
			return -8;
		}
		else if(st_ == -1){
			return -7;

		}
		sce_vm_context->sce_stack_.stack_mem_ = stacks_;

		smart_memcpy_p(sce_vm_context->svrs_.svr + 2, arg, Sce_Virtual_Memory, SCE_VIRTUAL_GENERAL_REGISTER_MAX - 1);
		smart_memcpy_p(sce_vm_context->sce_stack_.stack_mem_, arg + SCE_VIRTUAL_GENERAL_REGISTER_MAX, Sce_Virtual_Memory, idx_);
		
	}

	run_sce_vm_context_basic(sce_vm_context, next_);

	return 1;
}

void update_sce_vm_context(Sce_Run_VM_Context* sce_vm_inst, const uint8_t* name_) {
	run_sce_vm_context(sce_vm_inst, name_);
}
