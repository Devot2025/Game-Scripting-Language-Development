#include "ext_alloc.h"
#define BASE_ALLOC_SIZE 10
#ifdef USE_SHARE_STD_NO_WARRANTY
#include "stdlib.h"
void * bbmalloc__(size_t s_){
	return malloc(s_);
}
void * bbcalloc__(size_t n, size_t s_){
	return calloc(n, s_);
}
void * bbrealloc__(void * b_, size_t s_){
	return realloc(b_, s_);
}
void bbfree__(void * b_){
	free(b_);
}
#endif

bool safety_realloc(void** block, size_t now_index, size_t* now_size, size_t type_size) {
	
	if (now_index < *now_size) return true;	
	if (!type_size) return false;
	size_t needed = now_index + 1;
	
	if(needed > SIZE_MAX / type_size) return false;
	if(needed > SIZE_MAX / 2) return false;
	
	size_t block_capacity = *now_size ? needed * 2 : BASE_ALLOC_SIZE;
	
	void* virtual_block = e_realloc(*block, block_capacity * type_size);
	
	if (!virtual_block)return false;
	*now_size = block_capacity;

	*block = virtual_block;
	return true;
}

bool clamp_realloc(void** block, size_t clamp_cap, size_t* now_cap, size_t type_size) {
	void* virtual_block = e_realloc(*block, clamp_cap * type_size);
	if (!virtual_block)return false;
	*block = virtual_block;
	*now_cap = clamp_cap;
	return true;
}
void* dupalloc(const void* src_block, size_t size) {
	if (!src_block)return NULL;
	if (size == 0)return NULL;
	void* new_block = e_malloc(size);
	if (!new_block) return new_block;
	memcpy(new_block, src_block, size);
	return new_block;
}
