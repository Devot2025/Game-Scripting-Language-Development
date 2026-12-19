#ifndef _SCE_IR_DEBUG_H_
#define _SCE_IR_DEBUG_H_
#include "sce_ir.h"
#define GET_PRINT_STR_SVR(idx) "SVR%"PRIu32" ", idx
#define GET_PRINT_STR_SVSP(idx) "[SP+%"PRIu32"] ", idx
static inline void putchar_sce_char(uint8_t buf){
	if(buf == '\n') {
		putchar('\\');
		putchar('n');
	}
	else if(buf == (uint8_t)EOF) {
		putchar('\\');
		putchar('o');
	}
	else if(buf == '\r') {
		putchar('\\');
		putchar('r');
	}
	else if(buf == '\t') {
		putchar('\\');
		putchar('t');
	}
	else if(buf == '\b') {
		putchar('\\');
		putchar('b');
	}
	else{
		putchar(buf);
	}

}

static inline void putchar_sce_string(uint8_t * buf){
	while(*buf){
		putchar_sce_char(*buf);
		buf++;
	}
	putchar('\\');
	putchar('0');
}
static void print_virtual_inst_value(uint32_t idx){
	printf("%"PRIu32" ", idx);
}

static void print_virtual_memory_ir(uint32_t idx){
	if(!idx) printf("[0] ");
	else if(idx <= SCE_VIRTUAL_REGISTER_RETURN){
		printf(GET_PRINT_STR_SVR(idx));
	}
	else{
		idx -= SCE_VIRTUAL_REGISTER_RETURN;
		printf(GET_PRINT_STR_SVSP(idx));
	}
}
static inline void print_sce_ir(Sce_Binary_Section instructions, bool break_point) {
	if (!instructions.instructions) return;
	for (size_t i = 0; i < instructions.count; ++i) {
		Sce_Binary_Machine_Instructions* next_ = instructions.instructions + i;
		printf("|%-4zu|", i);
		printf("_%s ", GET_SCE_IR_STRING(next_));
		
		if (next_->sce_bmr_code == E_SCE_BINARY_INST_INC__) {
			print_virtual_memory_ir(next_->ope1);
			//print_virtual_memory_ir(next_->ope2);
		}		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_DEC__) {
			print_virtual_memory_ir(next_->ope1);
			//print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ADD__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SUB__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_MUL__) {
			print_virtual_memory_ir(next_->ope1);
			
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_DIV__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_MOD__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_EQ__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));
			print_virtual_memory_ir(next_->ope1);

			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NEQ__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LS__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_GT__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_GTEQ__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LSEQ__) {
			printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);


		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_XOR__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_OR__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_AND__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NOT__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SHL__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SHR__) {
			
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);


		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NAME__) {
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LABEL__) {
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

			printf("%"PRIu32"", next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LLABEL__) {
			printf("%"PRIu32"", next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SYSTEM_CALL__) {
		}


		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_TEST__) {
			print_virtual_memory_ir(next_->ope1);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_MOV__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NMOV__) {
			print_virtual_memory_ir(next_->ope1);
			printf("&%%%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_MMOV__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));
			
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_IMOV__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%" PRId64 " ", access_inst_int_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_BMOV__) {
			print_virtual_memory_ir(next_->ope1);

			printf("%s ", access_inst_bol_type(instructions.bytes.c_bytes_, *next_) ? "true" : "false");
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_FMOV__) {
			print_virtual_memory_ir(next_->ope1);

			printf("%f ", access_inst_flt_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_DMOV__) {
			print_virtual_memory_ir(next_->ope1);
			
			printf("%.17g ", access_inst_dbl_type(instructions.bytes.c_bytes_, *next_));
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_BCMOV__) {
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SLT_IDX__) {
			print_virtual_memory_ir(next_->ope1);

			printf("%" PRIu32 " ", next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_CMOV__) {
			print_virtual_memory_ir(next_->ope1);

			putchar_sce_char(access_inst_chr_type(instructions.bytes.c_bytes_, *next_));
			putchar(' ');

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SMOV__) {
			print_virtual_memory_ir(next_->ope1);

			putchar_sce_string(access_inst_str_type(instructions.bytes.c_bytes_, *next_));
		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_VMOV__) {
			print_virtual_memory_ir(next_->ope1);
			
			printf("virtual ");
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_MRMOV__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));


		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_FFMOV__) {
			print_virtual_memory_ir(next_->ope1);

			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NFRMOV__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RMMOV__) {
			print_virtual_memory_ir(next_->ope1);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RMRMOV__) {
			print_virtual_memory_ir(next_->ope1);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RMOV__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RRMOV__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

			}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_OMOV__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_STKMOV__) {
			
			print_virtual_memory_ir(next_->ope1);
			if (next_->ope2 != next_->ope1) print_virtual_memory_ir(next_->ope1 + 1);
			print_virtual_memory_ir(next_->ope2);

		}
		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_AMOV__) {
			print_virtual_memory_ir(next_->ope1);

			if (next_->ope2 != next_->ope1) print_virtual_memory_ir(next_->ope1 + 1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_OTMOV__) {
			printf("%"PRIu32, next_->ope1);
			printf(" %"PRIu32, next_->ope2);
		}
				
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_STKR__) {
			print_virtual_memory_ir(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ALLOC__) {
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RALLOC__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_RRALLOC__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_CALL__) {
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_INDIRECT_CALL__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__) {
			print_virtual_memory_ir(next_->ope1);
		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_OPE_LINK_FUNCTION__) {
			printf("%" PRIu32 " ", next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));


		}
		
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LINK_FUNCTION__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LINK_FUNCTION_TEST__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_JMP__) {
			if(next_->ope2 == NORMAL_LLABEL_OPE_IDX){
				printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));
				printf("+%"PRIu32"", next_->ope1);

			}
			else if(next_->ope2 == UNSIGNED_NORMAL_LLABEL_OPE_IDX){
				printf(GET_PRINT_STR_SVR(SCE_VIRTUAL_REGISTER_CMP_RETURN));
				printf("-%"PRIu32"", next_->ope1);

			}
			else if(next_->ope2 == START_LLABEL_OPE_IDX){
				printf("%s ", start_label);
			}
			else if(next_->ope2 == MAIN_LLABEL_OPE_IDX){
				printf("%s ", main_label);

			}
			else if(next_->ope2 == END_LLABEL_OPE_IDX){
				printf("%s ", end_label);
			}
			else if(next_->ope2 == EXIT_LLABEL_OPE_IDX){
				printf("%s ", exit_label);
			}
			else if(next_->ope2 == NEXT_LLABEL_OPE_IDX){
				printf("%s ", next_label);
			}
			else printf("[%%0] ");
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__) {

			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__) {
			print_virtual_memory_ir(next_->ope1);
			printf("%s ", access_inst_symbol_type(instructions.bytes.c_bytes_, *next_));

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SAVE_REGISTER_STACK__) {
			print_virtual_inst_value(next_->ope1);
			print_virtual_inst_value(next_->ope2);
		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LOAD_REGISTER_STACK__) {
			print_virtual_inst_value(next_->ope1);
			print_virtual_inst_value(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_LOAD_REGISTER__) {
			print_virtual_inst_value(next_->ope1);
			print_virtual_inst_value(next_->ope2);

		}
			
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SAVE_REGISTER__) {
			print_virtual_inst_value(next_->ope1);
			print_virtual_inst_value(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_FILED_CHECKER__) {
			print_virtual_memory_ir(next_->ope1);
			print_virtual_memory_ir(next_->ope2);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ADD_STACK__) {
			print_virtual_inst_value(next_->ope1);

		}

		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SUB_STACK__) {
			print_virtual_inst_value(next_->ope1);
		}
				
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ADD_SSTACK_POINT__) {
			print_virtual_inst_value(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SUB_SSTACK_POINT__) {
			print_virtual_inst_value(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_ADD_STACK_POINT__) {
			print_virtual_inst_value(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_SUB_STACK_POINT__) {
			print_virtual_inst_value(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_DELETE_REGISTER__) {
			print_virtual_memory_ir(next_->ope1);
		}
		else if (next_->sce_bmr_code == E_SCE_BINARY_INST_NAME_REPEAT__) {
			printf("%" PRIu32 " ", next_->ope1);
		}
		if (break_point) {
			char debug_str[128];
			putchar(';');
			(void)scanf("%128s", debug_str);
		}
		putchar('\n');
	}
}


#endif 
