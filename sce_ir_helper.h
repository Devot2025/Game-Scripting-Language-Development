#ifndef SCE_IR_HELPER_H_
#define SCE_IR_HELPER_H_
#include "sce_basic_api.h"

#define SET_SCE_BINARY_MACHINE_TYPE(CONVERT_FUNC)\
CONVERT_FUNC(E_SCE_BINARY_INST_MOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RRMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_MRMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_MMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_CMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_BMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_IMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_FMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_DMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_FFMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SLT_IDX__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_STKMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_VMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_OMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_OTMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_AMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RMMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RMRMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NFRMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_BCMOV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_FILED_CHECKER__),\
CONVERT_FUNC(E_SCE_BINARY_INST_UDL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NAME__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ADD__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SUB__),\
CONVERT_FUNC(E_SCE_BINARY_INST_MUL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_DIV__),\
CONVERT_FUNC(E_SCE_BINARY_INST_MOD__),\
CONVERT_FUNC(E_SCE_BINARY_INST_AND__),\
CONVERT_FUNC(E_SCE_BINARY_INST_OR__),\
CONVERT_FUNC(E_SCE_BINARY_INST_XOR__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NOT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NOTL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SHR__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SHL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_EQ__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NEQ__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LS__),\
CONVERT_FUNC(E_SCE_BINARY_INST_GT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_STKR__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LSEQ__),\
CONVERT_FUNC(E_SCE_BINARY_INST_GTEQ__),\
CONVERT_FUNC(E_SCE_BINARY_INST_TEST__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RET__),\
CONVERT_FUNC(E_SCE_BINARY_INST_CALL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_INDIRECT_CALL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_JMP__),\
CONVERT_FUNC(E_SCE_BINARY_INST_PHASE__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SYSTEM_CALL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ARRAY_SIZE__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LABEL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LLABEL__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ALLOC__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RALLOC__),\
CONVERT_FUNC(E_SCE_BINARY_INST_RRALLOC__),\
CONVERT_FUNC(E_SCE_BINARY_INST_NAME_REPEAT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_STACK_POINT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ADD_SSTACK_POINT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SUB_SSTACK_POINT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SAVE_REGISTER__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LOAD_REGISTER__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SAVE_REGISTER_STACK__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LOAD_REGISTER_STACK__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ADD_STACK__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SUB_STACK__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ADD_STACK_POINT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_SUB_STACK_POINT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_OPE_LINK_FUNCTION__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LOAD_EXPORT__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LOAD_DYNAMIC_LINK__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LINK_FUNCTION__),\
CONVERT_FUNC(E_SCE_BINARY_INST_LINK_FUNCTION_TEST__),\
CONVERT_FUNC(E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__),\
CONVERT_FUNC(E_SCE_BINARY_INST_DELETE_REGISTER__),

typedef enum Sce_Binary_Instruction {
	SET_SCE_BINARY_MACHINE_TYPE(CONVERT_DEFINE)
}Sce_Binary_Instruction;
typedef struct Sce_Binary_Symbols_Data{
	const char * name_;
	uint32_t 	 i_;
}Sce_Binary_Symbols_Data;

typedef struct Sce_Const_Byte{
	uint8_t * c_bytes_;
	size_t len_;
}Sce_Const_Byte;

typedef struct Sce_Binary_Machine_Instructions {
	Sce_Binary_Instruction sce_bmr_code;
	uint32_t ope1;
	union {
		uint32_t ope2;
		uint8_t* scope2;
	};
}Sce_Binary_Machine_Instructions;
typedef struct Sce_Dynamic_Link{
	uint8_t * path_;
}Sce_Dynamic_Link;
typedef struct Sce_Binary_Section {
	size_t count;
	Sce_Binary_Machine_Instructions* instructions;
	Sce_Dynamic_Link * os_dy_link;
	size_t d_count;
	size_t s_count;
	Sce_Const_Byte bytes;
}Sce_Binary_Section;
#define access_inst_const_type(type_, c_byte_, inst_) (type_*)(c_byte_ + (inst_).ope2) 
#define access_inst_vrt_type(c_byte___, inst___)  access_inst_const_virtual_value((inst___).ope2, c_byte___)
//*access_inst_const_type(uint32_t, c_byte_, inst_)
#define access_inst_bol_type(c_byte___, inst___)  *access_inst_const_type(bool, c_byte___, inst___)
//access_inst_const_bool_value((inst___).ope2, c_byte___)
//*access_inst_const_type(bool, c_byte_, inst_)
#define access_inst_chr_type(c_byte___, inst___) *access_inst_const_type(uint8_t, c_byte___, inst___)
//access_inst_const_char_value((inst___).ope2, c_byte___)
//*access_inst_const_type(uint8_t, c_byte_, inst_)
#define access_inst_int_type(c_byte___, inst___)  access_inst_const_int_value((inst___).ope2, c_byte___)
//*access_inst_const_type(int64_t, c_byte_, inst_)
#define access_inst_flt_type(c_byte___, inst___)  access_inst_const_float_value((inst___).ope2, c_byte___)
//*access_inst_const_type(float, c_byte_, inst_)
#define access_inst_dbl_type(c_byte___, inst___)  access_inst_const_double_value((inst___).ope2, c_byte___)
//*access_inst_const_type(double, c_byte_, inst_)
#define access_inst_str_type(c_byte___, inst___)  access_inst_const_type(uint8_t, c_byte___, inst___)

#define SCE_VIRTUAL_REGISTER_MAX SCE_SUPPORT_SIZE
#define SCE_VIRTUAL_GENERAL_REGISTER_MAX (SCE_SUPPORT_SIZE + 1)
#define SCE_VIRTUAL_REGISTER_RETURN SCE_VIRTUAL_GENERAL_REGISTER_MAX
#define SCE_VIRTUAL_REGISTER_CMP_RETURN SCE_VIRTUAL_REGISTER_RETURN
#define SCE_VIRTUAL_REGISTER_MAX_ (SCE_SUPPORT_SIZE + 2)
#define SCE_VIRTUAL_STACK_MIN SCE_VIRTUAL_REGISTER_MAX_
#define GET_SCE_STACK_START_OFFSET(idx) idx - SCE_VIRTUAL_STACK_MIN
/*
#ifndef SCE_X86_ARCH_ENV_

#define SCE_VIRTUAL_REGISTER_MAX 127
#define SCE_VIRTUAL_GENERAL_REGISTER_MAX 128
#define SCE_VIRTUAL_REGISTER_RETURN SCE_VIRTUAL_GENERAL_REGISTER_MAX
#define SCE_VIRTUAL_REGISTER_CMP_RETURN SCE_VIRTUAL_REGISTER_RETURN
#define SCE_VIRTUAL_REGISTER_MAX_ 129
#define SCE_VIRTUAL_STACK_MIN SCE_VIRTUAL_REGISTER_MAX_
#define GET_SCE_STACK_START_OFFSET(idx) idx - SCE_VIRTUAL_STACK_MIN
#endif
*/
#define SCE_ADD_OPERATOR_OVERRIDE 0
#define SCE_SUB_OPERATOR_OVERRIDE 0
#define SCE_MUL_OPERATOR_OVERRIDE 0
#define SCE_DIV_OPERATOR_OVERRIDE 0
#define SCE_MOD_OPERATOR_OVERRIDE 0
static const char call_write_string__[] = "__write__";
static const char call_read_string__[]  = "__read__";
static const char call_open_string__[]  = "__open__";
static const char call_close_string__[] = "__close__";
static const char call_sizeof_string__[] = "__in_id__";
static const char call_rflush_string__[] = "__rflush__";
static const char call_wflush_string__[] = "__wflush__";
static const char call_thread_string__[] = "__thread__";
static const char call_os_string__[] = "__os__";
static const char call_sp_string__[] = "__sp__";
static const char call_sp_size_string__[] = "__sp_size__";
static const char call_register_string__[] = "__register__";
static const char call_sys_proc_string__[] = "__sys_proc__";

static const char global_label[]    = "%global";
static const char start_label[]     = "%start";
static const char main_label[]      = "%main";
static const char end_label[]       = "%end";
static const char exit_label[]      = "%exit";
static const char if_label_prefix[] = "%%if%lu";
#define NORMAL_LLABEL_OPE_IDX 0
#define UNSIGNED_NORMAL_LLABEL_OPE_IDX 1
#define START_LLABEL_OPE_IDX 2
#define MAIN_LLABEL_OPE_IDX 3
#define END_LLABEL_OPE_IDX 4
#define EXIT_LLABEL_OPE_IDX 5

static const char  end_while_label_prefix[] = "%%endwhile%lu";
static const char left_hand_value_error[]        = "Error : The left-hand side value must be a substituted value.";
static const char already_name_value_error[]     = "Error : %s is already defined.";
static const char not_defined_name_value_error[] = "Error : %s is not defined.";
static const char access_member_error[] = "Error : expect to ';'.";
#define IF_LABEL_PREFIX_SIZE sizeof(if_label_prefix) - 1
#define START_LABEL_PREFIX_SIZE sizeof(start_label) - 1
#define MAIN_LABEL_PREFIX_SIZE sizeof(main_label) - 1
#define END_LABEL_PREFIX_SIZE sizeof(end_label) - 1
/**
 * 1,2,3
 * sys, stdout, str1
 * sys, stdout, str1, bin
*/
/**
 * stdin.in = 1;
 * stdin.in = 1;
 * 
 * i = read(fp, FLT4バイト読み取り);
 * i = read(fp, ALL最大値とEOFを読み取る);
 * バイナリの場合
 * 文字の場合
 * 一行ずつ読み取る
 * 
*/
#define system_call_write_args_min__ 3
#define system_call_write_args_max__ 3
#define system_call_read_args__ 3
#define system_call_close_args__ 2
#define system_call_open_args_min__ 2
#define system_call_open_args_max__ 3
#define system_call_sizeof_args__ 2
#define system_call_rflush_args__ 2
#define system_call_wflush_args__ 2
#define system_call_thread_args__ 3
#define system_call_os_args__ 1
#define system_call_sp_args__ 1
#define system_call_sp_size_args__ 1
#define system_call_sys_proc_args__ 2

#define SYSTEM_CALL_NULL    0x0
#define SYSTEM_CALL_WRITE   0x1
#define SYSTEM_CALL_READ    0x2
#define SYSTEM_CALL_OPEN    0x3
#define SYSTEM_CALL_CLOSE   0x4
#define SYSTEM_CALL_OS      0x5
#define SYSTEM_CALL_CPU_USAGE     0x6
#define SYSTEM_CALL_MEMORY_USAGE  0x7
#define SYSTEM_CALL_TIME    0x8
#define SYSTEM_CALL_RFLUSH    0x9
#define SYSTEM_CALL_WFLUSH    0xA
#define SYSTEM_CALL_EXIT    0xB
#define SYSTEM_CALL_THREAD    0xD
#define SYSTEM_CALL_SP    0xE
#define SYSTEM_CALL_SP_SIZE    0xF
#define SYSTEM_CALL_REGISTER    0x10
#define SYSTEM_CALL_SYS_PROC    0x11
#define SYSTEM_CALL_SIZEOF  0x0

#define SYSTEM_CALL_WRITE_STRING call_write_string__
#define SYSTEM_CALL_READ_STRING  call_read_string__
#define SYSTEM_CALL_OPEN_STRING  call_open_string__
#define SYSTEM_CALL_CLOSE_STRING  call_close_string__
#define SYSTEM_CALL_SIZEOF_STRING  call_sizeof_string__
#define SYSTEM_CALL_RFLUSH_STRING  call_rflush_string__
#define SYSTEM_CALL_WFLUSH_STRING  call_wflush_string__
#define SYSTEM_CALL_THREAD_STRING  call_thread_string__
#define SYSTEM_CALL_OS_STRING  call_os_string__
#define SYSTEM_CALL_SP_STRING  call_sp_string__
#define SYSTEM_CALL_SP_SIZE_STRING  call_sp_size_string__
#define SYSTEM_CALL_SYS_PROC_STRING  call_sys_proc_string__


static inline bool access_inst_const_bool_value(size_t idx_, const void * src_){bool d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, bool, 1); return d_;}
static inline uint32_t access_inst_const_virtual_value(size_t idx_, const void * src_){uint32_t d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, uint32_t, 1); return d_;}
static inline uint8_t access_inst_const_char_value(size_t idx_, const void * src_){uint8_t d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, uint8_t, 1); return d_;}
static inline int64_t access_inst_const_int_value(size_t idx_, const void * src_){int64_t d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, int64_t, 1); return d_;}
static inline float access_inst_const_float_value(size_t idx_, const void * src_){float d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, float, 1); return d_;}
static inline double access_inst_const_double_value(size_t idx_, const void * src_){double d_;smart_memcpy_p(&d_, (uint8_t *)src_ + idx_, double, 1); return d_;}

#endif