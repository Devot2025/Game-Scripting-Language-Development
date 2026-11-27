#ifndef SCE_CTX_VM_ERROR_H_
#define SCE_CTX_VM_ERROR_H_
#include "sce_run_error_func.h"
#include "sce_run_vm.h"
#include "sce_run_vm_helper.h"


#define MEMORY_ALLOCATION_FAILED "Memory Allocated Failed."
#define FUNCTION_DEFINE_FAILED "%s function is not defined."
#define STACK_UNDERFLOW_FAILED "stack underflow."
#define STACK_MEMORY_ALLOCATION_FAILED "failed to stack alloc memory."
#define INSTANCE_OBJ_MODULE_FAILED "%s instance obj not has %s module."
#define TYPE_CALLABLE_FAILED "%s type is not callabel."
#define TYPE_IS_NOT_OBJ_FAILED "%s type is not obj."
#define TYPE_IS_ANOTHER_TYPE_FAILED "%s type is not %s."
static const char sce_function_argc_error[] = "call '%s' expected %" PRIu32 " arguments, but got %" PRIu32 ".";
static const char sce_value_type_error[] = "Invalid memory type : %s";
#define SCE_VALUE_TYPE_ERROR "Invalid memory type : %s"
#define SCE_FUNCTION_ARGC_ERROR "call '%s' expected %"PRIu32" arguments, but got %" PRIu32 "."
#define SCE_CAST_TYPE_ERROR "The %s type can't cast to %s."
#define SCE_INVALID_REGISTER_ADDRESS "The %"PRIu32"SVR is invalid register."
#define SCE_CLASS_MODULE_SUPPORT "%s function not support the %s type."
#define SCE_ARRAY_SUM_ERRORS "%s type can'not able to sum."
#define SCE_ARRAY_INDEX_BOUNDS "%s index out of bounds."
#define SCE_NUMERIC_ERROR "%s index must be numeric."
#define SCE_DEFINE_OBJECT_SYMBOLS "Variable %s not defined."
#define SCE_ARRAY_RANGE_ERROR "array %"PRIu64" index out of %"PRId64" range.",
#define SCE_OVERLOAD_ARRAY_RANGE_ERROR "%s expected %"PRIu32" or %"PRIu32" arguments, but got %"PRIu32"."
#define SCE_OPERATOR_NULL_ERROR "%s value is %s"
#define SCE_LABEL_DEFINE_ERROR "%"PRIu32" Label is not defined."
#define SCE_USED_INVALID_VALUE_ERROR "An invalid value is being used."
#define SCE_ARGC_TYPE_ERROR "%"PRIu32" arg expected %s type but got %" PRIu32 " is %s type."
#define SCE_INDEX_RANGE_ERROR "%s Index Out of Bounds: %"PRId64
#define SCE_OPERATOR_TOGETHER_ERROR "%s cannot be %s together."
#define SCE_MOD_OPERATOR_TOGETHER_ERROR "%s cannot be used with modulo."
#define SCE_DIVISION_ZERO_ERROR "%s by zero."
#define SCE_OPERATOR_USING_POSSIBLE_ERROR "%s using %s is not possible"
#define SCE_MODULO_INTERGERS_ERROR "Modulo operands must be integers."
#define SCE_FOR_IN_EVALUATE "for-in expression must evaluate to an array."
#define SCE_LOGICAL_NULL "logical not cannot be applied to a null value."
#define SCE_LOGICAL_UNSUPPORTED "logical not received an unsupported value."
#define SCE_BITWISE_NOT_INTEGER "bitwise not requires an integer value."
#define SCE_BITWISE_INTEGER_ERROR "bitwise operations require integer operands."
#define SCE_SHIFT_BETWEEN_ERROR "shift count must be between 0 and 63."
#define SCE_BUILT_IN_MODULE_REDEFINED "Label %s redefined at %s."
#define SCE_EVENT_NAME_REDEFINED "Module %s redefined."
#define SCE_EVENT_NAME_FOUND_ERROR "Don't Found %s name event"
#define SCE_HEAP_ADDRESS_NULL "%s memory is null object."
#define SCE_INVALID_OUT_VALUE_ERROR "Out value %s is invalid object type."
#define SCE_FILE_VALUE_ERROR "No such %"PRIu64" file Value or directory"
#define SCE_SYSTEM_CALL_ERROR "%"PRId64" don't exit system call idx."
#define SCE_SYSTEM_CALL_TYPE_ERROR "system call idx can'nt able to %s type ."
#define SCE_CALC_NUMERIC_TYPE_ERROR "%s is not numeric type."
#define SCE_TEST_FOO_ERROR "FOO"

#define set_runtime_errors(dst, level, i_db, format, ...)\
do{GET_ERROR_STRING(dst,format, ##__VA_ARGS__); i_db = set_debug_information(0, NULL, level);}while(0)
#define calc_numeric_type_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_CALC_NUMERIC_TYPE_ERROR,\
str1\
)

#define test_foo_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_TEST_FOO_ERROR\
)
#define system_call_type_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_SYSTEM_CALL_TYPE_ERROR,\
run_value_type_str[E_Sce_Run_Int_Value]\
)
#define system_call_failed(vm_error_status, idx_) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_SYSTEM_CALL_ERROR,\
idx_\
)

#define file_value_value_failed(vm_error_status, idx_) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_FILE_VALUE_ERROR,\
idx_\
)

#define invalid_out_value_failed(vm_error_status, type_) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_INVALID_OUT_VALUE_ERROR,\
type_\
)

#define system_call_overload_found_failed(vm_error_status, name, argc1, argc2, nargc) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_OVERLOAD_ARRAY_RANGE_ERROR,\
"System Call " name,\
argc1,\
argc2,\
nargc\
)


#define ctx_heap_null_found_failed(vm_error_status, type1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_HEAP_ADDRESS_NULL,\
type1\
)

#define ctx_event_name_found_failed(vm_error_status, event_name) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_EVENT_NAME_FOUND_ERROR,\
event_name\
)

#define ctx_event_name_failed(vm_error_status, event_name) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_EVENT_NAME_REDEFINED,\
event_name\
)
#define ctx_built_in_redefine_failed(vm_error_status, obj_name, func_name) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_MEDIUM,\
(vm_error_status).i_dbg,\
SCE_BUILT_IN_MODULE_REDEFINED,\
obj_name,\
func_name\
)


#define ctx_shift_between_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_SHIFT_BETWEEN_ERROR\
)


#define ctx_bitwise_integer_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_BITWISE_INTEGER_ERROR\
)


#define ctx_bitwise_not_integer_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_BITWISE_NOT_INTEGER\
)

#define ctx_logical_unsupported_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_LOGICAL_UNSUPPORTED\
)


#define ctx_logical_null_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
SCE_LOGICAL_NULL\
)



#define ctx_for_in_evaluate_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_FOR_IN_EVALUATE\
)

#define ctx_modulo_integer_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_MODULO_INTERGERS_ERROR\
)
#define ctx_modulo_using_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Modulo",\
str1\
)
#define ctx_division_using_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Division",\
str1\
)

#define ctx_multiplication_using_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Multiplication",\
str1\
)


#define ctx_subtraction_using_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Subtraction",\
str1\
)

#define ctx_addition_using_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Addition",\
str1\
)

#define ctx_modulo_zero_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_MEDIUM,\
(vm_error_status).i_dbg,\
SCE_DIVISION_ZERO_ERROR,\
"Modulo"\
)
#define ctx_divided_zero_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_MEDIUM,\
(vm_error_status).i_dbg,\
SCE_DIVISION_ZERO_ERROR,\
"Divided"\
)

#define ctx_modulo_together_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_MOD_OPERATOR_TOGETHER_ERROR,\
str1\
)

#define ctx_divided_together_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"divided"\
)
#define ctx_multiplied_together_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"multiplied"\
)

#define ctx_subtracted_together_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"subtracted"\
)

#define ctx_added_together_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"added"\
)


#define ctx_index_range_failed(vm_error_status, str1, idx) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_INDEX_RANGE_ERROR,\
str1,\
idx\
)


#define ctx_invalid_value_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
SCE_USED_INVALID_VALUE_ERROR\
)

#define ctx_label_define_failed(vm_error_status, idx) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
SCE_LABEL_DEFINE_ERROR,\
idx\
)


#define ctx_operator_null_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
SCE_OPERATOR_NULL_ERROR,\
str1,\
run_value_type_str[E_Sce_Run_Null_Value]\
)


#define ctx_argc_type_failed(vm_error_status, arg1, str1, str2) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_ARGC_TYPE_ERROR,\
arg1,\
str1,\
arg1,\
str2\
)



#define ctx_define_object_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_DEFINE_OBJECT_SYMBOLS,\
str1\
)

#define ctx_numeric_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_ARRAY_INDEX_BOUNDS,\
str1\
)

#define ctx_array_index_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_ARRAY_INDEX_BOUNDS,\
str1\
)
#define ctx_value_type_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_VALUE_TYPE_ERROR,\
str1\
)

#define ctx_array_sum_failed(vm_error_status, str1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_ARRAY_SUM_ERRORS,\
str1\
)

#define ctx_class_module_support_failed(vm_error_status, type1, type2) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_CLASS_MODULE_SUPPORT,\
type1,\
type2\
)

#define ctx_invalid_register_failed(vm_error_status, idx) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
SCE_INVALID_REGISTER_ADDRESS,\
idx\
)

#define ctx_memory_allocation_failed(vm_error_status) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
MEMORY_ALLOCATION_FAILED\
)

#define ctx_function_argc_failed(vm_error_status, name_, req_argc_, argc1) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_FUNCTION_ARGC_ERROR,\
name_,\
req_argc_,\
argc1\
);
#define ctx_function_defined_failed(vm_error_status, str_)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
FUNCTION_DEFINE_FAILED,\
str_\
);
#define stack_memory_allocation_failed(vm_error_status)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_HIGH,\
(vm_error_status).i_dbg,\
STACK_MEMORY_ALLOCATION_FAILED\
);
#define ctx_stack_underflow_failed(vm_error_status)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_CRITICAL,\
(vm_error_status).i_dbg,\
STACK_UNDERFLOW_FAILED\
);
#define ctx_instance_obj_modules_failed(vm_error_status, type_, str_)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_MEDIUM,\
(vm_error_status).i_dbg,\
INSTANCE_OBJ_MODULE_FAILED,\
run_value_type_str[type_],\
str_\
);

#define ctx_type_callabel_failed(vm_error_status, str_)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
TYPE_CALLABLE_FAILED,\
str_\
);

#define ctx_type_obj_failed(vm_error_status, str_)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
TYPE_IS_NOT_OBJ_FAILED,\
str_\
);

#define ctx_type_another_type_failed(vm_error_status, str_, str1_)\
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
TYPE_IS_ANOTHER_TYPE_FAILED,\
str_,\
str1_\
);

#define ctx_cast_type_failed(vm_error_status, str_, str1_) \
set_runtime_errors(\
(vm_error_status).error_str,\
S_LOW,\
(vm_error_status).i_dbg,\
SCE_CAST_TYPE_ERROR,\
str_,\
str1_\
);
static void error_virtual_register_value(FILE *fp, Sce_Virtual_Register * svr) {
    fprintf(fp, "type -> %s, ", run_value_type_str[svr->sce_run_value.value_type]);
    switch (svr->sce_run_value.value_type){
    case E_Sce_Run_Bool_Value:
        fprintf(fp, "value [%s].", access_svr_bvalue(*svr) ? "true" : "false");
        break;
    case E_Sce_Run_Char_Value:
        fprintf(fp, "value [%c].",  access_svr_cvalue(*svr));
        break;

    case E_Sce_Run_Int_Value:
        fprintf(fp, "value %"PRIu64".",  access_svr_ivalue(*svr));
        break;
    case E_Sce_Run_Float_Value:
        fprintf(fp, "value [%f].", access_svr_fvalue(*svr));
        break;
    case E_Sce_Run_Double_Value:
        fprintf(fp, "value [%lf].", access_svr_fvalue(*svr));
        break;

    case E_Sce_Run_String_Value:
        fprintf(fp, "value [%s].", access_svr_ssvalue(*svr).str__);

        break;    
    default:
        fprintf(fp, "value [%p].", svr->sce_run_value.bv_.vvalue);
        break;
    }
    putc('\n', fp);
}

static void error_ctx_stack_dmp_(FILE *fp, Sce_Run_VM_Context *vm_ctx) {
    Sce_VM_Label_Table_Context *lt_ctx_ = vm_ctx->label_context_;

    fputs("=== VM Stack Dump ===\n", fp);

    fprintf(fp, "An error occurred in module: %s\n",
            vm_ctx->now_vm_symbol_->module_name_);

    fputs("Stack trace:\n", fp);
    for(size_t i = 0; i < SCE_VIRTUAL_REGISTER_MAX_; ++i){
        fprintf(fp, "sce virtual register [%zu] ", i);
        error_virtual_register_value(fp, vm_ctx->svrs_.svr + i);
    }
    while (lt_ctx_) {
        fprintf(fp, "  -> %s\n", lt_ctx_->name_);
        lt_ctx_ = lt_ctx_->next_;
    }
    fputs("=== End of Stack Dump ===\n", fp);
}
static bool check_initalized_event_field(FILE * fp, Sce_VM_Symbol_Table * ctx_){
    if(ctx_->init_label_) {
        fprintf(fp, "Error: Event field in module '%s' is not initialized.\n", ctx_->module_name_);
        return true;
    }
    return false;
}

#endif 