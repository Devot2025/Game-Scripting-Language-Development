#include "sce_ctx_heap.h"
#include "sce_interanal_runtime_error.h"
#include "sce_speed_alloc.h"

Sce_Status_Base_Objects construct_vm_basic_status(uint8_t * fatal_err_str, const uint8_t * error_str, ...){
    Sce_Status_Base_Objects sb ={.st_=0, .status_str_ = NULL};
    if(fatal_err_str) {
        sb.status_str_ = fatal_err_str;
        strcat(sb.status_str_, error_str);
    }
    else{
        va_list va_;
        va_start(va_, error_str);
        int len_ = vsnprintf(NULL, 0, (char*)error_str, va_);
        if (len_ < 0) { 
            va_end(va_);
            return sb;
        }
        va_end(va_);

        uint8_t * dst =
        smart_malloc(uint8_t, len_ + 1);
        if(!dst) {
            return sb;
        }
        va_start(va_, error_str);
        
        len_ = vsnprintf(dst, len_ + 1, error_str, va_);
        if (len_ < 0) { 
            va_end(va_);
            s_free(dst);
            return sb;
        }
        sb.status_str_ = dst;
        va_end(va_);

    }
    return sb;
}
Sce_Stack_Trace * delete_stack_trace(Sce_Stack_Trace * src_){
    
    while(src_){
        Sce_Stack_Trace * st_ = src_->next_;
        sce_speed_free(src_);
        src_ = st_;
    }
    return NULL;
}
Sce_Stack_Trace * new_stack_trace(Sce_VM_Label_Table_Context * lc_){
    if(!lc_) return NULL;
    Sce_VM_Label_Table_Context * ltc_ = lc_;
    Sce_Stack_Trace * dst_ = NULL;
    while (ltc_){
        Sce_Stack_Trace * st_ = sce_speed_type_alloc(Sce_Stack_Trace);
        if(!st_){
            return NULL;
        }
        st_->stack_ = ltc_->name_;
        if(!dst_) dst_ = st_;
        else{
            st_->next_ = dst_;
            dst_ = st_;
        }
        ltc_ = ltc_->next_;    
    }
    return dst_;
}
ctx_error_t new_vm_basic_status(Sce_Virtual_Register * const svrr, Sce_Status_Base_Objects sbo_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_, Sce_Run_Value_Type vt_child_type){
    if(!sbo_.status_str_) {
        delete_stack_trace(st_);
        return -1;
    }
    Sce_Status_Base_Objects * sbo = sce_speed_type_alloc(Sce_Status_Base_Objects);
    if(!sbo) {
        delete_stack_trace(st_);
        return -1;
    }
    sbo_.st_ = st_;
    *sbo = sbo_;
    
    setting_object_gc_status(sbo->object_status);
    
    if(set_new_heap_memory_table(&hp_->heap_, &hp_->size_, sbo, vt_child_type) < 0){
        sce_speed_free(sbo);
        delete_stack_trace(st_);
        if(is_sce_error_str_free(sbo_)) s_free(sbo_.status_str_);
        return -1;
    }
    if(!svrr) return 1;
    svrr->sce_run_value.value_type = vt_child_type;
    svrr->sce_run_value.sv_.sbovalue = sbo;
    return 1;
}

ctx_error_t new_vm_fatal_error(Sce_Virtual_Register * const svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_,Sce_Stack_Trace * st_, Sce_Run_Value_Type vt_child_type){
    if(!sbo_.status_str_) {
        delete_stack_trace(st_);
        return -1;
    }
    Sce_Fatal_Error_Objects * sbo = sce_speed_type_alloc(Sce_Fatal_Error_Objects);
    if(!sbo) {
        delete_stack_trace(st_);
        return -1;
    }
    sbo_.st_ = st_;
    sbo->error_object = sbo_;
    sbo->deb_ = dbg_;
    setting_object_gc_status(sbo->error_object.object_status);
    if(set_new_heap_memory_table(&hp_->heap_, &hp_->size_, sbo, vt_child_type) < 0){
        sce_speed_free(sbo);
        delete_stack_trace(st_);
        if(is_sce_error_str_free(sbo_)) s_free(sbo_.status_str_);
        return -1;
    }
    if(!svrr) return 1;
    svrr->sce_run_value.value_type = vt_child_type;
    svrr->sce_run_value.sv_.feovalue = sbo;
    return 1;
}



ctx_error_t new_vm_critical_error(Sce_Virtual_Register * const svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_,Sce_Stack_Trace * st_,Sce_Run_Value_Type vt_child_type){
    if(!sbo_.status_str_) {
        delete_stack_trace(st_);
        return -1;
    }
    Sce_Critical_Error_Objects * sbo = sce_speed_type_alloc(Sce_Critical_Error_Objects);
    if(!sbo) {
        delete_stack_trace(st_);
        return -1;
    }
    sbo_.st_ = st_;

    sbo->error_object = sbo_;
    sbo->deb_ = dbg_;
    setting_object_gc_status(sbo->error_object.object_status);
    if(set_new_heap_memory_table(&hp_->heap_, &hp_->size_, sbo, vt_child_type) < 0){
        sce_speed_free(sbo);
        delete_stack_trace(st_);

        if(is_sce_error_str_free(sbo_)) s_free(sbo_.status_str_);
        return -1;
    }
    if(!svrr) return 1;
    svrr->sce_run_value.value_type = vt_child_type;
    svrr->sce_run_value.sv_.ceovalue = sbo;
    return 1;
}

ctx_error_t new_vm_error(Sce_Virtual_Register * const svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_,Sce_Run_Value_Type vt_child_type){
    if(!sbo_.status_str_) {
        delete_stack_trace(st_);
        return -1;
    }
    Sce_VM_Error_Objects * sbo = sce_speed_type_alloc(Sce_VM_Error_Objects);
    if(!sbo) {
        delete_stack_trace(st_);
        return -1;
    }
    sbo_.st_ = st_;

    sbo->error_object = sbo_;
    sbo->deb_ = dbg_;
    setting_object_gc_status(sbo->error_object.object_status);
    if(set_new_heap_memory_table(&hp_->heap_, &hp_->size_, sbo, vt_child_type) < 0){
        sce_speed_free(sbo);
        delete_stack_trace(st_);
        if(is_sce_error_str_free(sbo_)) s_free(sbo_.status_str_);
        return -1;
    }
    if(!svrr) return 1;
    svrr->sce_run_value.value_type = vt_child_type;
    svrr->sce_run_value.sv_.vevalue = sbo;
    return 1;
}
ctx_error_t set_vm_fatal_error_object(Sce_Virtual_Register * svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_){
    if(!sbo_.status_str_) return -1;
    svrr->sce_run_value.value_type = E_Sce_Run_Fatal_Error_Objects_Value;
    svrr->sce_run_value.sv_.feovalue = &sce_fatal_object;
    svrr->sce_run_value.sv_.feovalue->deb_ = dbg_;
    svrr->sce_run_value.sv_.feovalue->break_catch = 1;
    svrr->sce_run_value.sv_.feovalue->error_object = sbo_;
}
