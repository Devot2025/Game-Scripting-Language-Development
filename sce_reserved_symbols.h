#include "sce_ir_helper.h"
char call_write_string__[]    = "__write__";
char call_read_string__[]     = "__read__";
char call_open_string__[]     = "__open__";
char call_close_string__[]    = "__close__";
char call_sizeof_string__[]   = "__in_id__";
char call_rflush_string__[]   = "__rflush__";
char call_wflush_string__[]   = "__wflush__";
char call_thread_string__[]   = "__thread__";
char call_os_string__[]       = "__os__";
char call_sp_string__[]       = "__sp__";
char call_sp_size_string__[]  = "__sp_size__";
char call_register_string__[] = "__register__";
char call_sys_proc_string__[] = "__sys_proc__";
char global_label[]           = "%global";
char start_label[]            = "%start";
char main_label[]             = "%main";
char end_label[]              = "%end";
char exit_label[]             = "%exit";
char next_label[]             = "%next";

const char *call_override_string[]={
    "+", "-", "*", "/", "%", "++", "--"
};
