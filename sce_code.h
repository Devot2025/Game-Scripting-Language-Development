#ifndef SCE_CODE_H_
#define SCE_CODE_H_
#include "sce_lexer.h"
#define SCE_STD_SYSTEM_USING_CODE "using::event<\"system\">;"
uint8_t* load_files(const uint8_t* paths);
static FILE * sce_error_fp_ = NULL;

static uint8_t* insert_sce_std_code(uint8_t* buf) {
	if (!buf) return NULL;
	const char std_lists[] = SCE_STD_SYSTEM_USING_CODE;
	size_t len_ = safety_strlen(buf);
	uint8_t* new_ = smart_realloc(uint8_t, buf, len_ + sizeof(std_lists));
	if (!new_) return NULL;
	memcpy(new_ + len_, std_lists, sizeof(std_lists));
	return new_;
}
static uint8_t * sce_lexer_root(const char * file_name){
    uint8_t * source_buf = load_files((const uint8_t *)file_name);
    if(!source_buf) {
		fprintf(sce_error_fp_, "Failed to read script: %s\n", file_name);
        return NULL;
    }
	uint8_t* buf = insert_sce_std_code(source_buf);
    if(!buf) {
		fprintf(sce_error_fp_, "Failed to read script: %s\n", file_name);
        s_free(source_buf);
        return NULL;
    }
    return buf;
}

#endif// SCE_CODE_H_