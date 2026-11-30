#ifndef SCE_INTERNAL_RUNTIME_ERROR_H_
#define SCE_INTERNAL_RUNTIME_ERROR_H_
#define S_INF 0
#define S_LOW 1
#define S_MEDIUM 2
#define S_HIGH 3
#define S_CRITICAL 4
#ifdef SCE_DEBUGGER_

#include "sce_run_vm.h"
static uint8_t fatal_error_buffer[100];
typedef struct Sce_Internal_Debugger{
    size_t db_lines__;
    long db_code__;
    const char * db_file_name__;
    const char * db_func_name__;
    const char * db_usr_str__;
    long   db_level__;
}Sce_Internal_Debugger;

#define set_debug_information(out_code, out_str, out_level) \
(Sce_Internal_Debugger){.db_lines__ = __LINE__, .db_code__ = out_code, .db_file_name__ = __FILE__, .db_func_name__ = __func__, .db_usr_str__ = out_str, .db_level__ = out_level}

static int dp_puts_ln(Sce_Internal_Debugger * edp, long out_base){
    /*error code.*/
    if(edp->db_code__ < out_base){
        tmp_printf_e("[ERROR]\n");
        tmp_printf_e("* file name : %s\n", edp->db_file_name__);
        tmp_printf_e("* lines     : %lu\n", edp->db_lines__);
        tmp_printf_e("* func name : %s\n", edp->db_func_name__);
        tmp_printf_e("* out code  : %ld ", edp->db_code__);
        tmp_printf_e("* log str   : %s\n", edp->db_usr_str__);
    }
    else{
        tmp_printf_e("[OUT]\n");
        tmp_printf_e("* file name : %s\n", edp->db_file_name__);
        tmp_printf_e("* lines     : %lu \n", edp->db_lines__);
        tmp_printf_e("* func name : %s\n", edp->db_func_name__);
        tmp_printf_e("* out code  : %ld\n", edp->db_code__);
        tmp_printf_e("* log str   : %s\n", edp->db_usr_str__);
    }
    putc('\n', stderr);
    return 0;
}
#else
#define set_debug_information(out_code, out_str, out_level)
typedef void* Sce_Internal_Debugger;
static int dp_puts_ln(Sce_Internal_Debugger * edp, long out_base){}
#endif //SCE_DEBUGGER_

typedef struct Sce_Status_Base_Objects{
    uint8_t * status_str_;
    struct Sce_Stack_Trace * st_;
    Sce_Object_Status object_status;
}Sce_Status_Base_Objects;
typedef Sce_Status_Base_Objects Sce_Error_Objects;
typedef Sce_Status_Base_Objects Sce_Exception_Object;
typedef Sce_Exception_Object Sce_Zero_Division_Exception;
typedef Sce_Exception_Object Sce_Null_Value_Exception;
typedef Sce_Exception_Object Sce_Type_Value_Exception;
typedef Sce_Exception_Object Sce_Undefined_Function_Exception;
typedef Sce_Exception_Object Sce_Undefined_Var_Exception;
typedef Sce_Exception_Object Sce_Undefined_Name_Exception;
typedef Sce_Exception_Object Sce_Value_Exception;
typedef Sce_Exception_Object Sce_Argument_Exception;
typedef Sce_Exception_Object Sce_Index_Exception;
typedef Sce_Exception_Object Sce_Definition_Exception;
typedef Sce_Exception_Object Sce_Runtime_Exception;
typedef Sce_Exception_Object Sce_IO_Exception;
typedef Sce_Exception_Object Sce_Invalid_System_Call_Argc_Exception;
typedef Sce_Exception_Object Sce_Invalid_Call_Argc_Exception;
typedef struct Sce_VM_Error_Objects{
    Sce_Error_Objects error_object;
    Sce_Internal_Debugger deb_;
}Sce_VM_Error_Objects;
typedef struct Sce_Critical_Error_Objects{
    Sce_Error_Objects error_object;
    Sce_Internal_Debugger deb_;
}Sce_Critical_Error_Objects;
typedef struct Sce_Fatal_Error_Objects{
    Sce_Error_Objects error_object;
    Sce_Internal_Debugger deb_;
    uint8_t break_catch;
}Sce_Fatal_Error_Objects;
typedef Sce_VM_Error_Objects Sce_Invalid_Register_Error;
typedef Sce_Fatal_Error_Objects Sce_Memory_Error;
static uint8_t sce_fatal_buffer[100]={0};
static Sce_Fatal_Error_Objects sce_fatal_object = {0};

#define is_sce_error_str_free(sbo___) (&sce_fatal_buffer[0] != sbo___.status_str_)

/**
 * 
*/
/**
 * >> TEST()
 * >> TESTT()
 * >> TEST1()
 * >> TEST2()
 * >> TEST3()
 * >> TEST4()
 * >> TEST5()
 * >> TEST6()
 * >> TEST7()
 * 
*/
typedef struct Sce_Stack_Trace{
    const uint8_t * stack_;
    struct Sce_Stack_Trace* next_;
}Sce_Stack_Trace;

#endif //SCE_INTERNAL_RUNTIME_ERROR_H_