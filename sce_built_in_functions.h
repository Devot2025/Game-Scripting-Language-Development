#ifndef SCE_BUILT_IN_FUNCTION_H_
#define SCE_BUILT_IN_FUNCTION_H_

#include "sce_ctx_vm_error.h"
#include "sce_run_vm_helper.h"
#include "sce_os_dl.hint"




#define sce_built_in_prefix(func_name) sce_##func_name
#define sce_built_in_basic_define(func_name) void sce_built_in_prefix(func_name)(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_,Sce_Run_VM_Error_Status* dst_)
#define SCE_DMP_DEVELOPMENT_VM_SERIOUS_ERROR(fptr1_)\
do{\
fwrite("The sce VM has serious error!.", 1, 31, fptr1_);\
assert(false);\
exit(1);\
}while(0)

#define sce_len_argc_num 1u
typedef struct Sce_Built_In_Label {
	const char *label_name;
	sce_built_in_func_api label_address;
}Sce_Built_In_Label;
#endif
