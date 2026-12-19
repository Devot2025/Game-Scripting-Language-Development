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
#define SCE_CALC_LOCK_TYPE_ERROR "%s is a locked memory type and cannot be calculated."
#define SCE_TEST_FOO_ERROR "FOO"
#define SCE_FATAL_TERMINATION_ERROR "VM EXECUTION CANNOT CONTINUE."
#define set_runtime_errors(dst, level, i_db, format, ...)\
do{GET_ERROR_STRING(dst,format, ##__VA_ARGS__); i_db = set_debug_information(0, NULL, level);}while(0)
#define calc_numeric_type_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_CALC_NUMERIC_TYPE_ERROR,\
str1\
)
#define calc_lock_type_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_CALC_LOCK_TYPE_ERROR,\
str1\
)

typedef char error_char_t ;
#define cast_error_string  (error_char_t*)
#include "sce_os_dl.hint"
sce_dl_strap Sce_Status_Base_Objects construct_vm_basic_status(char * fatal_err_str, const char * error_str, ...);
sce_dl_strap Sce_Stack_Trace * new_stack_trace(Sce_VM_Label_Table_Context * lc_);
sce_dl_strap Sce_Stack_Trace * delete_stack_trace(Sce_Stack_Trace * src_);
sce_dl_strap ctx_error_t new_vm_basic_status(Sce_Virtual_Register *const svrr, Sce_Status_Base_Objects sbo_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_, Sce_Run_Value_Type vt_child_type);
sce_dl_strap ctx_error_t new_vm_critical_error(Sce_Virtual_Register *const svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_,Sce_Run_Value_Type vt_child_type);
sce_dl_strap ctx_error_t new_vm_fatal_error(Sce_Virtual_Register * svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_, Sce_Run_Value_Type vt_child_type);
sce_dl_strap ctx_error_t set_vm_fatal_error_object(Sce_Virtual_Register * svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_);
sce_dl_strap ctx_error_t new_vm_error(Sce_Virtual_Register * const svrr, Sce_Error_Objects sbo_, Sce_Internal_Debugger dbg_, Sce_Context_Heap_Table * hp_, Sce_Stack_Trace * st_,Sce_Run_Value_Type vt_child_type);

#define set_status_basic_object_setter(vm_status_, svr, hp_,  format, ...)\
do{ctx_error_t check = new_vm_basic_status(svr,construct_vm_basic_status(NULL, cast_error_string format, ##__VA_ARGS__), hp_, new_stack_trace(vm_status_.label_context_), E_Sce_Run_Status_Basic_Object_Value);\
if(check == -1){check = set_vm_fatal_error_object(svr, construct_vm_basic_status(&sce_fatal_buffer[0], cast_error_string SCE_FATAL_TERMINATION_ERROR), set_debug_information(0, NULL, 0));}vm_status_.vm_error_status.unwind_ = check;}\
while(0);

#define set_status_basic_child_object_setter(vm_status_,svr, hp_, child_type_,  format, ...)\
do{ctx_error_t check = new_vm_basic_status(svr,construct_vm_basic_status(NULL, cast_error_string format, ##__VA_ARGS__), hp_, new_stack_trace(vm_status_.label_context_), child_type_); \
if(check == -1){check = set_vm_fatal_error_object(svr, construct_vm_basic_status(&sce_fatal_buffer[0], cast_error_string SCE_FATAL_TERMINATION_ERROR), set_debug_information(0, NULL, 0));}vm_status_.vm_error_status.unwind_ = check;}\
while(0);

#define set_fatal_error_object_setter(vm_status_,svr, hp_, child_type_,  format, ...)\
do{ctx_error_t check = new_vm_fatal_error(svr,construct_vm_basic_status(&sce_fatal_buffer[0],cast_error_string format, ##__VA_ARGS__), set_debug_information(0, NULL, 0),hp_, new_stack_trace(vm_status_.label_context_), child_type_); \
if(check == -1){check = set_vm_fatal_error_object(svr, construct_vm_basic_status(&sce_fatal_buffer[0], cast_error_string SCE_FATAL_TERMINATION_ERROR), set_debug_information(0, NULL, 0));}vm_status_.vm_error_status.unwind_ = check;}\
while(0);

#define set_critical_error_object_setter(vm_status_,svr, hp_, child_type_,  format, ...)\
do{ctx_error_t check = new_vm_critical_error(svr,construct_vm_basic_status(NULL, cast_error_string format, ##__VA_ARGS__), set_debug_information(0, NULL, 0),hp_, new_stack_trace(vm_status_.label_context_), child_type_); \
if(check == -1){check = set_vm_fatal_error_object(svr, construct_vm_basic_status(&sce_fatal_buffer[0], cast_error_string SCE_FATAL_TERMINATION_ERROR), set_debug_information(0, NULL, 0));}vm_status_.vm_error_status.unwind_ = check;}\
while(0);

#define set_vm_error_child_object_setter(vm_status_,svr, hp_, child_type_,  format, ...)\
do{ctx_error_t check = new_vm_error(svr,construct_vm_basic_status(NULL, cast_error_string format, ##__VA_ARGS__), set_debug_information(0, NULL, 0),hp_, new_stack_trace(vm_status_.label_context_), child_type_); \
if(check == -1){check = set_vm_fatal_error_object(svr, construct_vm_basic_status(&sce_fatal_buffer[0], cast_error_string SCE_FATAL_TERMINATION_ERROR), set_debug_information(0, NULL, 0));}vm_status_.vm_error_status.unwind_ = check;}\
while(0);

#define test_foo_failed(vm_status_, dst_, hp_) \
do{\
set_status_basic_object_setter(\
(vm_status_),\
(dst_),\
(hp_),\
SCE_TEST_FOO_ERROR\
)\
}while(0)

#define system_call_type_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_System_Call_Argc_Exception_Value,\
SCE_SYSTEM_CALL_TYPE_ERROR,\
run_value_type_str[E_Sce_Run_Int_Value]\
)
#define system_call_failed(vm_error_status, dst_, hp_, idx_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_System_Call_Argc_Exception_Value,\
SCE_SYSTEM_CALL_ERROR,\
idx_\
)

#define file_value_value_failed(vm_error_status, dst_, hp_, idx_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_IO_Exception_Value,\
SCE_FILE_VALUE_ERROR,\
idx_\
)

#define invalid_out_value_failed(vm_error_status,  dst_, hp_, type_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_IO_Exception_Value,\
SCE_INVALID_OUT_VALUE_ERROR,\
type_\
)

#define system_call_overload_found_failed(vm_error_status, dst_, hp_, name, argc1, argc2, nargc) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_System_Call_Argc_Exception_Value,\
SCE_OVERLOAD_ARRAY_RANGE_ERROR,\
"System Call " name,\
argc1,\
argc2,\
nargc\
)

#define ctx_heap_null_found_failed(vm_error_status,  dst_, hp_,type1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Null_Value_Exception_Value,\
SCE_HEAP_ADDRESS_NULL,\
type1\
)

#define ctx_event_name_found_failed(vm_error_status,  dst_, hp_,event_name) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Name_Exception_Value,\
SCE_EVENT_NAME_FOUND_ERROR,\
event_name\
)

#define ctx_event_name_failed(vm_error_status, dst_, hp_, event_name) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Name_Exception_Value,\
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


#define ctx_shift_between_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_SHIFT_BETWEEN_ERROR\
)


#define ctx_bitwise_integer_failed(vm_error_status,  dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_BITWISE_INTEGER_ERROR\
)


#define ctx_bitwise_not_integer_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_BITWISE_NOT_INTEGER\
)

#define ctx_logical_unsupported_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_LOGICAL_UNSUPPORTED\
)


#define ctx_logical_null_failed(vm_error_status,  dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_LOGICAL_NULL\
)



#define ctx_for_in_evaluate_failed(vm_error_status,  dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_FOR_IN_EVALUATE\
)

#define ctx_modulo_integer_failed(vm_error_status,  dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_MODULO_INTERGERS_ERROR\
)
#define ctx_modulo_using_failed(vm_error_status,  dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Modulo",\
str1\
)
#define ctx_division_using_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Division",\
str1\
)

#define ctx_multiplication_using_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Multiplication",\
str1\
)


#define ctx_subtraction_using_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Subtraction",\
str1\
)

#define ctx_addition_using_failed(vm_error_status, dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_USING_POSSIBLE_ERROR,\
"Addition",\
str1\
)

#define ctx_modulo_zero_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Zero_Division_Exception_Value,\
SCE_DIVISION_ZERO_ERROR,\
"Modulo"\
)
#define ctx_divided_zero_failed(vm_error_status, dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Zero_Division_Exception_Value,\
SCE_DIVISION_ZERO_ERROR,\
"Divided"\
)

#define ctx_modulo_together_failed(vm_error_status,dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_MOD_OPERATOR_TOGETHER_ERROR,\
str1\
)

#define ctx_divided_together_failed(vm_error_status,  dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"divided"\
)
#define ctx_multiplied_together_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"multiplied"\
)

#define ctx_subtracted_together_failed(vm_error_status,dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"subtracted"\
)

#define ctx_added_together_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_TOGETHER_ERROR,\
str1,\
"added"\
)


#define ctx_index_range_failed(vm_error_status, dst_, hp_,str1, idx) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Index_Exception_Value,\
SCE_INDEX_RANGE_ERROR,\
str1,\
idx\
)


#define ctx_invalid_value_failed(vm_error_status,dst_, hp_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_USED_INVALID_VALUE_ERROR\
)

#define ctx_label_define_failed(vm_error_status, dst_, hp_,idx) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Function_Exception_Value,\
SCE_LABEL_DEFINE_ERROR,\
idx\
)


#define ctx_operator_null_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_OPERATOR_NULL_ERROR,\
str1,\
run_value_type_str[E_Sce_Run_Null_Value]\
)


#define ctx_argc_type_failed(vm_error_status, dst_, hp_,arg1, str1, str2) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_Call_Argc_Exception_Value,\
SCE_ARGC_TYPE_ERROR,\
arg1,\
str1,\
arg1,\
str2\
)



#define ctx_define_object_failed(vm_error_status,dst_, hp_, str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Var_Exception_Value,\
SCE_DEFINE_OBJECT_SYMBOLS,\
str1\
)

#define ctx_numeric_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Index_Exception_Value,\
SCE_ARRAY_INDEX_BOUNDS,\
str1\
)

#define ctx_array_index_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Index_Exception_Value,\
SCE_ARRAY_INDEX_BOUNDS,\
str1\
)
#define ctx_value_type_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Var_Exception_Value,\
SCE_VALUE_TYPE_ERROR,\
str1\
)

#define ctx_array_sum_failed(vm_error_status, dst_, hp_,str1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Runtime_Error_Value,\
SCE_ARRAY_SUM_ERRORS,\
str1\
)

#define ctx_class_module_support_failed(vm_error_status, dst_, hp_,type1, type2) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Runtime_Error_Value,\
SCE_CLASS_MODULE_SUPPORT,\
type1,\
type2\
)

#define ctx_invalid_register_failed(vm_error_status, dst_, hp_,idx) \
set_vm_error_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_Register_Error_Value,\
SCE_INVALID_REGISTER_ADDRESS,\
idx\
)

#define ctx_memory_allocation_failed(vm_error_status, dst_, hp_) \
set_fatal_error_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Memory_Error_Value,\
MEMORY_ALLOCATION_FAILED\
)

#define ctx_function_argc_failed(vm_error_status,dst_, hp_, name_, req_argc_, argc1) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Invalid_Call_Argc_Exception_Value,\
SCE_FUNCTION_ARGC_ERROR,\
name_,\
req_argc_,\
argc1\
);
#define ctx_function_defined_failed(vm_error_status,dst_, hp_, str_)\
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Function_Exception_Value,\
FUNCTION_DEFINE_FAILED,\
str_\
);
#define stack_memory_allocation_failed(vm_error_status, dst_, hp_)\
set_fatal_error_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Memory_Error_Value,\
STACK_MEMORY_ALLOCATION_FAILED\
);

#define ctx_stack_underflow_failed(vm_error_status, dst_, hp_)\
set_fatal_error_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Memory_Error_Value,\
STACK_UNDERFLOW_FAILED\
);
#define ctx_instance_obj_modules_failed(vm_error_status, dst_, hp_, type_, str_)\
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Undefined_Function_Exception_Value,\
INSTANCE_OBJ_MODULE_FAILED,\
run_value_type_str[type_],\
str_\
);

#define ctx_type_callabel_failed(vm_error_status,dst_, hp_,  str_)\
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Runtime_Error_Value,\
TYPE_CALLABLE_FAILED,\
str_\
);

#define ctx_type_obj_failed(vm_error_status, dst_, hp_, str_)\
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
TYPE_IS_NOT_OBJ_FAILED,\
str_\
);

#define ctx_type_another_type_failed(vm_error_status,dst_, hp_,  str_, str1_)\
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
TYPE_IS_ANOTHER_TYPE_FAILED,\
str_,\
str1_\
);

#define ctx_cast_type_failed(vm_error_status, dst_, hp_, str_, str1_) \
set_status_basic_child_object_setter(\
(vm_error_status),\
dst_,\
(hp_),\
E_Sce_Run_Type_Value_Exception_Value,\
SCE_CAST_TYPE_ERROR,\
str_,\
str1_\
);
#endif 