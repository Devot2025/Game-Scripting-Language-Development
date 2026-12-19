#ifndef SCE_STATUS_H_
#define SCE_STATUS_H_
#include <stdio.h>
#include "sce_lexer.h"
#include "sce_parser.h"
#include "sce_ir.h"
#include "sce_run.h"
typedef unsigned char sce_byte;
typedef struct Sce_Core_Status{
	sce_byte status_;
	FILE * out_fp_;
	const uint8_t * resolve_path_;
	size_t resolve_idx_;
	struct Sce_Ast_Node * ast_;
	Sce_Lexer_Token_Lists sce_lex_;
	Sce_VM_Context ctx_;
}Sce_Core_Status;

Sce_Core_Status new_sce_compiler_core(FILE * out_fp_);
size_t sce_load_resolve_file_path(const char * path_);
void sce_analysis_resolve_file_path(Sce_Core_Status * core_, const char * path_);

#endif //SCE_STATUS_H_