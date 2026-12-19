#ifndef SCE_OS_NATIVE_LINK_H_
#define SCE_OS_NATIVE_LINK_H_

#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN_CROSS_COMPILER
    #include <Windows.h>
#else

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#else
#if _WIN32_WINNT < 0x600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#endif

#ifndef WINVER
#define WINVER 0x0600
#if WINVER < 0x600
#undef WINVER
#define WINVER 0x0600
#endif

#endif
    #include <windows.h>
#endif
const char os_dy_link_format[] = {'.', 'd', 'l', 'l'};
#define load_sce_dl_os(name) LoadLibrary(name)
#define load_sce_dl_func_os(id, name) (sce_built_in_func_api)GetProcAddress(id, name)
#define close_sce_dl_os(id) FreeLibrary(id)
typedef struct sce_dl_t {
	HMODULE d_acc;
	const char * name;

}sce_dl_t;

#if defined(_UNICODE) || defined(UNICODE)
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
#else
#define utf8_to_wide(dst_, src_) dst_ = src_
#define dy_buffer(buf) 
#endif

#define is_open_dl(dl___) (dl___).d_acc != NULL
#elif defined(__unix__) || defined(__unix) || defined(__APPLE__) || defined(__MACH__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__sun)
#include <dlfcn.h>
#define dy_buffer(buf) 
#define utf8_to_wide(dst_, src_) dst_ = src_
const char os_dy_link_format[] = {'.', 's', 'o'};
#define load_sce_dl_os(name) dlopen(name, RTLD_LAZY)
#define load_sce_dl_func_os(id, name) dlsym(id, name)
#define close_sce_dl_os(id) dlclose(id) == 0
typedef struct sce_dl_t {
	void * d_acc;
	const char * name;
}sce_dl_t;
#define is_open_dl(dl___) (dl___).d_acc != NULL
#else

#endif

static sce_dl_t load_sce_dl(const char * name, const char * reg_name) {
	return (sce_dl_t) {
	.d_acc = load_sce_dl_os(name),
	.name = reg_name
	};
}
static bool is_open_sce_dl(sce_dl_t h_) { return is_open_dl(h_); }

static bool close_sce_dl(sce_dl_t h_) {
	bool e_ = close_sce_dl_os(h_.d_acc);
	return e_;
}

#endif
