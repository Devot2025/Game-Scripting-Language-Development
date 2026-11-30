#ifndef SCE_CTX_OS_THREAD_H_
#define SCE_CTX_OS_THREAD_H_
#include "sce_os_thread.h"
#include "sce_run_vm.h"
#include "sce_run.h"
#include "sce_search_symbols.h"
#include "stdatomic.h"

typedef struct Sce_Thread_Buffer_Interface{
    union{
        struct{
            Sce_Run_VM_Context * vm_;
            Sce_Binary_Machine_Instructions * inst_;
            sce_os_thread_t * dst_th_;
        }new_thread_;
        void * buffer_;
    }i_;
}Sce_Thread_Buffer_Interface;
typedef struct Sce_VM_OS_Thread{
    Sce_Run_VM_Context ctx_;
	Sce_Binary_Machine_Instructions* inst_;
    sce_os_thread_t handle_;
    Sce_Object_Status object_status_;
	struct Sce_VM_OS_Thread *next_;
}Sce_VM_OS_Thread;

typedef struct Sce_VM_Context_Thread_{
	Sce_VM_OS_Thread *os_thread_;
    const Sce_Run_VM_Context * root_const_ctx_;
    sce_thread_lock_t lock_;
    sce_thread_lock_t gc_lock_;
    atomic_bool gc_res_;
    sce_thread_cond_t cond_;
    size_t wait_count;
    size_t thread_count;
    sce_thread_lock_t lock_fld_;
    Sce_VM_Symbol_Table * sy_;
    Sce_Binary_Machine_Instructions* last_inst_;
    Sce_Run_VM_Context * lock_ctx_;
}Sce_VM_Context_Thread_;

void * run_sce_vm_context_thread(void * argc);
typedef size_t thread_id_t;
#define SCE_INVALID_THREAD_ID SIZE_MAX
static void new_sce_os_thread_memory(Sce_Run_VM_Context * dst_, Sce_VM_Symbol_Table * sy_, Sce_Virtual_Register * argc_){
    
    access_svr_nvalue(access_vm_ctx_svr(*dst_, 1)) = sy_;
    access_vm_ctx_svr(*dst_, 1).sce_run_value.value_type = E_Sce_Run_Name;
    access_vm_ctx_svr(*dst_, 2) = *argc_;

}

static Sce_VM_OS_Thread * new_sce_os_thread(Sce_VM_Context_Thread * th_, Sce_Run_VM_Context * vm_, Sce_VM_Symbol_Table * sy_, Sce_VM_Overload_Label * overload_){
    sce_thread_idle_lock(th_->lock_);
    Sce_Binary_Machine_Instructions * inst_ = resolve_sce_override_label(overload_, 2);
    if(!inst_) {
        sce_thread_idle_unlock(th_->lock_);
        return NULL;
    }
    Sce_VM_OS_Thread * ths_ = smart_calloc(Sce_VM_OS_Thread, 1);
    if(!ths_) {
        sce_thread_idle_unlock(th_->lock_);
        return NULL;
    }
    Sce_Run_VM_Context * vm_ctx_ = &ths_->ctx_;
    new_sce_os_thread_memory(vm_ctx_, sy_, &access_vm_ctx_svr(*vm_, 3));
    th_->thread_count++;
    vm_ctx_->ctx_dy_link = vm_->ctx_dy_link;
    vm_ctx_->vm_symbol_ = vm_->vm_symbol_;
    vm_ctx_->now_vm_symbol_ = vm_->now_vm_symbol_;
    ths_->inst_ = inst_;
    setting_object_gc_status(ths_->object_status_);
    if(th_->os_thread_) ths_->next_ = th_->os_thread_;
    th_->os_thread_ = ths_;
    if(sce_thread_create(ths_->handle_, run_sce_vm_context_thread, ths_)) {
        th_->os_thread_ = th_->os_thread_->next_;
        s_free(ths_);
    }
    sce_thread_idle_unlock(th_->lock_);
    return ths_;
}

static void sce_vm_thread_vm_ctx_delete(Sce_VM_OS_Thread * th_){
    s_free(th_->ctx_.sce_stack_.stack_mem_);
	delete_sce_run_heap(&th_->ctx_.c_heap);
    Sce_VM_Label_Table_Context * st_ = acs_ctx_to_ctx_status(th_->ctx_).label_context_;
    while(st_){
        Sce_VM_Label_Table_Context * st1_ = st_->next_;
        s_free(st_);
        st_ = st1_;
    }
}
static void sce_vm_thread_delete(Sce_VM_Context_Thread_ * th_){
    for(Sce_VM_OS_Thread * t_ = th_->os_thread_; t_; t_ = t_->next_){
        
    }
}
static void sce_vm_thread_wait(Sce_Run_VM_Context * ctx_){
    
    if(atomic_load(&acs_ctx_to_thread(*ctx_).gc_res_)){
    	sce_thread_idle_lock(acs_ctx_to_thread(*ctx_).gc_lock_);
    	if(acs_ctx_to_thread(*ctx_).gc_res_){
    		acs_ctx_to_thread(*ctx_).wait_count++;
    		sce_cond_broadcast(acs_ctx_to_thread(*ctx_).cond_);
    		while(acs_ctx_to_thread(*ctx_).gc_res_){
    			sce_thread_wait(acs_ctx_to_thread(*ctx_).gc_lock_, acs_ctx_to_thread(*ctx_).cond_);
    		}
    		acs_ctx_to_thread(*ctx_).wait_count--;
    
	}
	sce_thread_idle_unlock(acs_ctx_to_thread(*ctx_).gc_lock_);
    }
}

static Sce_VM_OS_Thread * new_sce_os_thread_basic(Sce_VM_Context_Thread * th_, Sce_Run_VM_Context * vm_, Sce_Binary_Machine_Instructions* inst_){
    //Sce_VM_OS_Thread * ths_ = new_sce_os_thread(th_, vm_, inst_, NULL);
    //..return ths_;
}

static void join_status_os_thread(Sce_VM_Context_Thread * th_){
    for(Sce_VM_OS_Thread * t_ = th_->os_thread_; t_; t_ = t_->next_){
        sce_thread_join(t_->handle_, NULL);
    }
}

static void* update_status_new_thread(Sce_VM_Context_Thread * ths_){
    while(1){
        sce_thread_idle_lock(ths_->lock_);

        //while(ths_->res_ == 0) sce_thread_wait(ths_->th_, ths_->send_);
        if(ths_) {
            //Sce_VM_OS_Thread * th_ = new_sce_os_thread(ths_, ths_->buf_.i_.new_thread_.vm_, ths_->buf_.i_.new_thread_.inst_);
        }
        else {
            sce_thread_idle_unlock(ths_->lock_);
            break;
        }
        sce_thread_idle_unlock(ths_->lock_);
        
    }
}
static void send_status_new_thread(Sce_VM_Context_Thread_ * const th_){
    sce_thread_idle_lock(th_->lock_);
    //th_->res_ = 1;
    sce_thread_idle_unlock(th_->lock_);
}

#endif