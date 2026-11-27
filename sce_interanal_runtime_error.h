#ifndef SCE_INTERNAL_RUNTIME_ERROR_H_
#define SCE_INTERNAL_RUNTIME_ERROR_H_
#define S_INF 0
#define S_LOW 1
#define S_MEDIUM 2
#define S_HIGH 3
#define S_CRITICAL 4
#ifdef SCE_DEBUGGER_
static uint8_t fatal_error_buffer[100];
typedef struct Sce_Error_Status_Basic{
    char * error_handling_buffer_;
    unsigned char is_free_; 
}Sce_Error_Status_Basic;

typedef struct Sce_Error_Fatal{
    Sce_Error_Status_Basic esb_;
}Sce_Error_Fatal;
typedef struct Sce_Errors{
    long error_level_;
}Sce_Errors;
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
#endif //SCE_INTERNAL_RUNTIME_ERROR_H_