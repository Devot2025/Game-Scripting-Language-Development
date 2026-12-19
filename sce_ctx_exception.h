#ifndef SCE_CTX_EXCEPTION_H_
#define SCE_CTX_EXCEPTION_H_
#include "sce_run_vm.h"
void runtime_serious_error_process(Sce_Run_VM_Context* sce_vm_context);
bool exception_unwind_process(Sce_Run_VM_Context * ctx_, Sce_Binary_Machine_Instructions ** sce_inst);
#endif// SCE_CTX_EXCEPTION_H_