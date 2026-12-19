#ifndef SCE_DYNAMIC_LINK_H_
#define SCE_DYNAMIC_LINK_H_
#include "sce_built_in_functions.h"
#include "sce_run_vm.h"
#include "sce_run_vm_helper.h"

typedef struct sce_dl_t sce_dl_t;
#define IS_DYNAMIC_LINK_OPEN_ERROR 1
#define IS_DYNAMIC_LINK_ALLOC_ERROR (1 << 2)
#define IS_DYNAMIC_LINK_ERROR(src_, is_error_) src_ & is_error_
Sce_Ctx_Dynamic_Links new_dynamic_link(size_t size_, Sce_Dynamic_Link * links_, Sce_Resolve_Path * rpath_);
sce_built_in_func_api load_sce_dl_func(sce_dl_t* h_, const uint8_t* name) ;
void delete_ctx_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list);
sce_dl_t * get_name_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list, const char * name_);

void symbol_ctx_link_function(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst);

void access_ctx_dynamic_symbols(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst);

#endif
