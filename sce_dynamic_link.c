#include "sce_dynamic_link.h"
#include "sce_os_native_links.h"
#include "sce_built_in_functions.h"
#define load_sce_os_dl_func(id, name) (sce_built_in_func_api)load_sce_dl_func_os(id, name)
sce_built_in_func_api load_sce_dl_func(sce_dl_t *h_, const uint8_t* name) {
	return load_sce_os_dl_func(h_->d_acc, (char *)name);
}
Sce_Ctx_Dynamic_Links new_dynamic_link(size_t size_, Sce_Dynamic_Link * links_,  Sce_Resolve_Path * rpath_){
	//char local_buffer_path[100] = {0};
	U8_String_Buffers alloc_buffer_path;
	init_u8_string_buffers(&alloc_buffer_path, 10 + rpath_->resolve_len);
    Sce_Ctx_Dynamic_Links dl_list =  {0};
	if(!size_){
		delete_u8_string_buffers(&alloc_buffer_path);
		return dl_list;
	}
    dl_list.dl_ = s_malloc(sce_dl_t, size_);
	if(!dl_list.dl_){
		dl_list.status_ |= IS_DYNAMIC_LINK_ALLOC_ERROR;
		delete_u8_string_buffers(&alloc_buffer_path);
		return dl_list;
	}
	
	dl_list.size_ = size_;
	append_cchar_u8_string_basic(&alloc_buffer_path, rpath_->resolve_path, (uint32_t)rpath_->resolve_len);
    for(size_t i = 0; i < size_; ++i){
		append_u8_byte_u8_string_basic(&alloc_buffer_path, links_[i].path_, u8strlen_u32(links_[i].path_));
		append_u8_byte_u8_string_basic(&alloc_buffer_path, (const uint8_t *)os_dy_link_format, sizeof(os_dy_link_format));
		void * dst_ = NULL;
		utf8_to_wide(dst_, alloc_buffer_path.str__);
		if (!dst_) {
			memset(&dl_list.dl_[i], 0, sizeof(sce_dl_t));
    		dl_list.status_ |= IS_DYNAMIC_LINK_OPEN_ERROR;
    		empty_u8_byte_u8_string_bufferr(&alloc_buffer_path);
    		continue;
		}
		uint8_t * tmp = links_[i].path_;
		uint8_t * rsv = links_[i].path_;
		while(tmp) if(*tmp++ == '/') break;
		if(tmp) rsv = tmp;

        dl_list.dl_[i] = load_sce_dl(dst_, (char *)rsv);
		dy_buffer(dst_);
		if(!is_open_sce_dl(dl_list.dl_[i])){
			dl_list.status_ |= IS_DYNAMIC_LINK_OPEN_ERROR;
		}
		//empty_u8_byte_u8_string_bufferr(&alloc_buffer_path);
		empty_from_pos_u8_byte_u8_string_bufferr(&alloc_buffer_path, rpath_->resolve_len);
    }
	delete_u8_string_buffers(&alloc_buffer_path);
	return dl_list;
}

void delete_ctx_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list){
	for(size_t i = 0; i < dl_list->size_; ++i)
	if (is_open_sce_dl(dl_list->dl_[i]))
	 close_sce_dl(dl_list->dl_[i]);
	s_free(dl_list->dl_);
	smart_memset_0(dl_list, Sce_Ctx_Dynamic_Links, 1);
}
sce_dl_t * get_name_dynamic_link(Sce_Ctx_Dynamic_Links * dl_list, const char * name_){
	for (size_t i = 0; i < dl_list->size_; i++){
		if(simple_strcmp(dl_list->dl_[i].name, name_)) {
			if(!is_open_sce_dl(dl_list->dl_[i])) return NULL;
			return dl_list->dl_ + i;
		}
	}
	return NULL;
}

void symbol_ctx_link_function(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
    Sce_Virtual_Register * svr = get_svr(vm_context, sce_inst->ope1);
    if(!svr){
        access_vm_ctx_for_throw(
        ctx_invalid_register_failed,
            *vm_context,
            sce_inst->ope1
        );
        return;
    }
    svr = sce_resolve_register_type(svr);
    if(svr->sce_run_value.value_type != E_Sce_Run_Built_In_Function_Value){
        access_vm_ctx_for_throw(
        ctx_type_another_type_failed,
            *vm_context,
            run_value_type_str[E_Sce_Run_Built_In_Function_Value],
            run_value_type_str[svr->sce_run_value.value_type]
        );
    }
    vm_context->now_vm_symbol_->built_in_table.label_ = smart_realloc(Sce_Built_In_Label, vm_context->now_vm_symbol_->built_in_table.label_,vm_context->now_vm_symbol_->built_in_table.size_ + 1);
    if(!vm_context->now_vm_symbol_->built_in_table.label_){
        access_vm_ctx_for_throw(
        ctx_memory_allocation_failed,
            *vm_context);
        return;
    }
    vm_context->now_vm_symbol_->built_in_table.label_[vm_context->now_vm_symbol_->built_in_table.size_].label_address = access_svr_blvalue(*svr);
    vm_context->now_vm_symbol_->built_in_table.label_[vm_context->now_vm_symbol_->built_in_table.size_++].label_name = (const char *)access_inst_symbol_type(access_run_vm_ctx_to_bytecode(*vm_context).bytes.c_bytes_, *sce_inst);
    
}

void access_ctx_dynamic_symbols(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst){
    Sce_Ctx_Dynamic_Links * links = &vm_context->ctx_dy_link;
    sce_dl_t * dl_ = get_name_dynamic_link(links, (const char *)access_inst_symbol_type(access_run_vm_ctx_to_bytecode(*vm_context).bytes.c_bytes_, *sce_inst));
    if(!dl_){
        
        access_vm_ctx_for_throw(
        ctx_define_object_failed,
            *vm_context,
            access_inst_symbol_type(access_run_vm_ctx_to_bytecode(*vm_context).bytes.c_bytes_, *sce_inst)
            );
        return;
    }
    Sce_Virtual_Register * svr = get_svr(vm_context, sce_inst->ope1);
    if(!svr){

        access_vm_ctx_for_throw(
        ctx_invalid_register_failed,
            *vm_context,
            sce_inst->ope1
        );
        return;
    }
    access_svr_dlvalue(*svr) = dl_;
    svr->sce_run_value.value_type = E_Sce_Run_Dynamic_Link_Value;

}
