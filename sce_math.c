#include "sce_math.h"
#include "math.h"
#define SQRT_DEFINE_ARGS 2
#define POW_DEFINE_ARGS 3
static int is_get_num_to_double(Sce_Virtual_Memory * src_, double * dst_){
    switch (src_->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
    return 1;
    case E_Sce_Run_Bool_Value:
        *dst_ = (double)access_svr_bvalue(*src_);
    break;
    case E_Sce_Run_Char_Value:
        *dst_ = (double)access_svr_cvalue(*src_);
        break;
    case E_Sce_Run_Int_Value:
        *dst_ = (double)access_svr_ivalue(*src_);
        break;
    case E_Sce_Run_Float_Value:
        *dst_ = (double)access_svr_fvalue(*src_);
        break;
    case E_Sce_Run_Double_Value:
        *dst_ = access_svr_dvalue(*src_);
        break;
    default:
        return 0;
    }
    return 2;
}
sce_built_in_basic_define(sin){
    
    if (SQRT_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_, "sqrt", argc,	SQRT_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
    default:
        calc_numeric_type_failed(*dst_,  dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = sin(ret_);
    set_register_double_value(*svrr, ret_);
}
sce_built_in_basic_define(cos){
        
    if (SQRT_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_,  dst_->vm_error_status.throw_reg_, heap_,"sqrt", argc,	SQRT_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
    default:
        calc_numeric_type_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = cos(ret_);
    set_register_double_value(*svrr, ret_);
}
sce_built_in_basic_define(tan){
    if (SQRT_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"sqrt", argc,	SQRT_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
    default:
        calc_numeric_type_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = tan(ret_);
    set_register_double_value(*svrr, ret_);
}
sce_built_in_basic_define(exp){
        
    if (SQRT_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_, "sqrt", argc,	SQRT_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
    default:
        calc_numeric_type_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = exp(ret_);
    set_register_double_value(*svrr, ret_);
}
sce_built_in_basic_define(log){
        
    if (SQRT_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"sqrt", argc,	SQRT_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
    default:
        calc_numeric_type_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = cos(ret_);
    set_register_double_value(*svrr, ret_);
}

sce_built_in_basic_define(sqrt){
    //printf("BUILTIN FUNCTION\n");

    if (SQRT_DEFINE_ARGS != argc) {
	    ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"sqrt", argc,	SQRT_DEFINE_ARGS);
	    return;
    }

    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    if(!svr1){
        return;
    }
    double ret_ = 0;
    switch (svr1->sce_run_value.value_type){    
    case E_Sce_Run_Virtual_Value:
        set_register_double_value(*svrr, 0.0);
    return;
    case E_Sce_Run_Bool_Value:
        ret_ = (double)access_svr_bvalue(*svr1);
    break;
    case E_Sce_Run_Char_Value:
        ret_ = (double)access_svr_cvalue(*svr1);
        break;
    case E_Sce_Run_Int_Value:
        ret_ = (double)access_svr_ivalue(*svr1);
        break;
    case E_Sce_Run_Float_Value:
        ret_ = (double)access_svr_fvalue(*svr1);
        break;
        
    default:
        calc_numeric_type_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    ret_ = sqrt(ret_);
    set_register_double_value(*svrr, ret_);
}
sce_built_in_basic_define(pow){
    if (POW_DEFINE_ARGS != argc) {
        ctx_function_argc_failed(*dst_, dst_->vm_error_status.throw_reg_, heap_,"pow", argc,	POW_DEFINE_ARGS);
        return;
    }
    Sce_Virtual_Register * svr1 = (svrs_access_begin(svrs) + 1);
    Sce_Virtual_Register * svr2 = (svrs_access_begin(svrs) + 2);
    Sce_Virtual_Register * svrr = svrs + SCE_VIRTUAL_REGISTER_RETURN;
    svr1 = sce_resolve_register_type(svr1);
    svr2 = sce_resolve_register_type(svr2);
    if(!svr1){
        return;
    }
    double x_ = 0.0;
    int res_ = is_get_num_to_double(svr1, &x_);
    if(!res_){
        calc_numeric_type_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[svr1->sce_run_value.value_type]);
        return;
    }
    else if(res_ == 1){
        set_register_double_value(*svrr, 0.0);
        return;
    }
    double y_ = 0.0;
    res_ = is_get_num_to_double(svr2, &y_);
    if(!res_){
        calc_numeric_type_failed(*dst_,dst_->vm_error_status.throw_reg_, heap_, run_value_type_str[svr2->sce_run_value.value_type]);
        return;
    }
    else if(res_ == 1){
        set_register_double_value(*svrr, 0.0);
        return;
    }
    x_ = pow(x_, y_);
    set_register_double_value(*svrr, x_);
}
