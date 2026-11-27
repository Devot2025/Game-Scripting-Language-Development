#include "sce_dynamic_link.h"

#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#include "sce_built_in_functions.h"
const char os_dy_link_format[] = {'.', 'd', 'l', 'l'};
#define load_sce_dl_os(name) LoadLibrary(name)
#define load_sce_dl_func_os(id, name) (sce_built_in_func_api)GetProcAddress(id, name)
#define close_sce_dl_os(id) FreeLibrary(id)
typedef struct sce_dl_t {
	HMODULE d_acc;
	const char * name;

}sce_dl_t;

#define utf8_to_wide(dst_, src_)do{\
    int size = MultiByteToWideChar(\
        CP_UTF8, 0, src_, -1, NULL, 0\
    );\
    if (!size) {dst_= NULL; break;}\
    wchar_t* result = smart_malloc(wchar_t, size);\
    if (!result) {dst_= NULL; break;}\
    if (!MultiByteToWideChar(\
        CP_UTF8, 0, src_, -1, result, size\
    )) {\
        s_free(result);\
		dst_ = NULL;\
		break;\
    }\
	dst_ = result;\
}while(0)
#define dy_buffer(buf) s_free(buf)
#elif defined(__unix__) || defined(__unix) || defined(__APPLE__) || defined(__MACH__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__sun)
#include <dlfcn.h>
#define dy_buffer(buf) 
#define utf8_to_wide(dst_, src_) dst_ = src_
const char os_dy_link_format[] = {'.', 's', 'o'};
#define load_sce_dl_os(name) dlopen(name, RTLD_LAZY)
#define load_sce_dl_func_os(id, name) (sce_built_in_func_api)dlsym(id, name)
#define close_sce_dl_os(id) dlclose(id) == 0
typedef struct sce_dl_t {
	void * d_acc;
	const char * name;
}sce_dl_t;
#endif
sce_dl_t load_sce_dl(const void * name, const char * reg_name) {
	return (sce_dl_t) {
	.d_acc = load_sce_dl_os(name),
	.name = reg_name
	};
}

bool is_open_sce_dl(sce_dl_t h_) { return (bool)h_.d_acc; }
sce_built_in_func_api load_sce_dl_func(sce_dl_t *h_, const char* name) {
	return load_sce_dl_func_os(h_->d_acc, name);
}
bool close_sce_dl(sce_dl_t h_) {
	bool e_ = close_sce_dl_os(h_.d_acc);
	return e_;
}

Sce_Ctx_Dynamic_Links new_dynamic_link(size_t size_, Sce_Dynamic_Link * links_){
	//char local_buffer_path[100] = {0};
	U8_String_Buffers alloc_buffer_path;
	init_u8_string_buffers(&alloc_buffer_path, 10);
    Sce_Ctx_Dynamic_Links dl_list =  {0};
    dl_list.dl_ = smart_malloc(sce_dl_t, size_);
	if(!dl_list.dl_){
		dl_list.status_ |= IS_DYNAMIC_LINK_ALLOC_ERROR;
		delete_u8_string_buffers(&alloc_buffer_path);
		return dl_list;
	}
	
	dl_list.size_ = size_;

    for(size_t i = 0; i < size_; ++i){
		append_u8_byte_u8_string_basic(&alloc_buffer_path, links_[i].path_, strlen(links_[i].path_));
		append_u8_byte_u8_string_basic(&alloc_buffer_path, os_dy_link_format, sizeof(os_dy_link_format));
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
        dl_list.dl_[i] = load_sce_dl(dst_, rsv);
		dy_buffer(dst_);
		if(!is_open_sce_dl(dl_list.dl_[i])){
			dl_list.status_ |= IS_DYNAMIC_LINK_OPEN_ERROR;
		}
		empty_u8_byte_u8_string_bufferr(&alloc_buffer_path);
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
