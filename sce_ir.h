#ifndef _SCE_IR_H_
#define _SCE_IR_H_
#include "sce_parser.h"
#include "sce_ir_helper.h"


extern const uint8_t* debug_sce_ir_strs[];

#define E_SCE_IR_STSRING_OFFSET 17
#define GET_SCE_IR_STRING(ir) debug_sce_ir_strs[ir->sce_bmr_code] + E_SCE_IR_STSRING_OFFSET

#define CONST_128_BYTE (2u << 6u)


#define IS_STORE_TO_REGISTER true
#define IS_STORE_TO_STACK false
typedef struct Object_Name_Chain {
	struct Object_Name_Chain* next_;
	const char* name_;
	union{
		uint32_t local_stack_id;
		uint32_t overload;
	};
	bool is_storage_target;
}Object_Name_Chain;


typedef struct Nest_Object_Chain {
	Object_Name_Chain* object_;
	Object_Name_Chain* label_;
	struct Nest_Object_Chain* next_;
	const char * name_;
	const char * names_;
}Nest_Object_Chain;
typedef struct Sce_Max_Registers_Chain {
	uint32_t max_registers;
	struct Sce_Max_Registers_Chain* next_;
}Sce_Max_Registers_Chain;
typedef struct Sce_Event_Name_Lists{
	Sce_Binary_Symbols_Data * symbol_;
	Sce_Binary_Symbols_Data * e_symbol_;
	size_t size_;
	size_t cap_;
	size_t e_size_;
	size_t e_cap_;
}Sce_Event_Name_Lists;
typedef struct Sce_Using_Data{
	Sce_Binary_Symbols_Data using_;
	
}Sce_Using_Data;

typedef struct Sce_Using_Name_Lists{
	Sce_Binary_Symbols_Data *data_;
	Sce_Ast_Node * global_func_decl_;
	Sce_Ast_Node * global_func_decl_tail_;
	Sce_Ast_Node * another_;
	Sce_Ast_Node * another_tail_;
	Sce_Ast_Node * expr_;
	Sce_Ast_Node * expr_tail_;
	size_t cap_;
	size_t size_;
}Sce_Using_Name_Lists;
typedef struct Sce_Section_Const_Lists{
	uint8_t  * buffer_;
	size_t   * buf_size;
	size_t len_;
	size_t cap_;
	size_t bs_len_;
	size_t bs_cap_;
}Sce_Section_Const_Lists;
typedef struct Sce_Create_Binary_Machine_Code_Data {
	Sce_Ast_Node* ast_;
	Sce_Binary_Machine_Instructions* sce_bmi_array;
	size_t sce_bmi_count;
	size_t sce_bmi_capacity;
	Sce_Binary_Machine_Instructions* sce_bmi_global_array;
	Sce_Using_Name_Lists using_name;
	Sce_Section_Const_Lists const_sections_name;
	Sce_Dynamic_Link* os_dl;
	const char * rpath;
	size_t ridx;
	size_t d_count;
	size_t d_cap;
	size_t sce_bmi_global_count;
	size_t sce_bmi_global_capacity;
	uint8_t has_phase_label;
	bool is_error;
	uint32_t end_;
	uint32_t beg_;
	size_t exit_label_id;
	size_t all_break_exit_label_id;
	uint32_t sv_registers;
	uint32_t sv_local_label;
	uint32_t local_object_id;
	uint8_t sv_local_label_buf[CONST_128_BYTE];
	uint32_t num;
	Sce_Event_Name_Lists struct_;
	Sce_Event_Name_Lists e_list;
	Nest_Object_Chain* now_;
	U8_String_Buffers now_nest_name_;
	size_t now_function_name_size_;
	Sce_Max_Registers_Chain* state_register_max_chain;
}Sce_Create_Binary_Machine_Code_Data;

#define range_checker(i__, min__, max__) min__ < i__ && i__ < max__  

#define svr_range_checker(i__, bm__) range_checker(i__, SCE_VIRTUAL_GENERAL_REGISTER_MAX, SCE_VIRTUAL_GENERAL_REGISTER_MAX + (bm__).local_object_id + 1)

sce_si_strap uint32_t now_sce_virtual_register(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {
	return sce_bm_data->sv_registers;
}
sce_si_strap uint32_t new_sce_virtual_register(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {
	sce_bm_data->sv_registers++;
	if (sce_bm_data->sv_registers == SCE_VIRTUAL_REGISTER_CMP_RETURN) sce_bm_data->sv_registers++;

	if(sce_bm_data->local_object_id) {
		uint32_t res_ = sce_bm_data->local_object_id + SCE_VIRTUAL_GENERAL_REGISTER_MAX;
		if(sce_bm_data->sv_registers > SCE_VIRTUAL_GENERAL_REGISTER_MAX && res_ >= sce_bm_data->sv_registers) sce_bm_data->sv_registers = sce_bm_data->local_object_id + SCE_VIRTUAL_GENERAL_REGISTER_MAX + 1;
	}

	return sce_bm_data->sv_registers;
}

sce_si_strap void delete_sce_virtual_register(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {

	if (!sce_bm_data->sv_registers) return;
	sce_bm_data->sv_registers--;
	if(sce_bm_data->local_object_id) {
		uint32_t res_ = sce_bm_data->local_object_id + SCE_VIRTUAL_GENERAL_REGISTER_MAX;
		if(res_ <= sce_bm_data->sv_registers) sce_bm_data->sv_registers = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
	}
	if (sce_bm_data->sv_registers == SCE_VIRTUAL_REGISTER_CMP_RETURN) sce_bm_data->sv_registers--;

}




sce_si_strap void delete_sce_virtual_registers(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, uint32_t idx) {
	if (sce_bm_data->sv_registers < idx) return;
	sce_bm_data->sv_registers -= idx;
	if(sce_bm_data->local_object_id) {
		uint32_t res_ = sce_bm_data->local_object_id + SCE_VIRTUAL_GENERAL_REGISTER_MAX;
		if(res_ <= sce_bm_data->sv_registers) sce_bm_data->sv_registers = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
	}
	if (sce_bm_data->sv_registers == SCE_VIRTUAL_REGISTER_CMP_RETURN) sce_bm_data->sv_registers--;
}
sce_si_strap bool delete_sce_local_test_virtual_registers(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, uint32_t idx) {

	if(range_checker(idx, SCE_VIRTUAL_GENERAL_REGISTER_MAX, SCE_VIRTUAL_GENERAL_REGISTER_MAX + sce_bm_data->local_object_id + 1)) return idx;
	delete_sce_virtual_registers(sce_bm_data, 1);
	return sce_bm_data->sv_registers;
}

sce_si_strap void reset_sce_virtual_register(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {
	if (SCE_VIRTUAL_GENERAL_REGISTER_MAX < sce_bm_data->sv_registers &&
		sce_bm_data->state_register_max_chain->max_registers < sce_bm_data->sv_registers - SCE_VIRTUAL_GENERAL_REGISTER_MAX)
		sce_bm_data->state_register_max_chain->max_registers = sce_bm_data->sv_registers - SCE_VIRTUAL_GENERAL_REGISTER_MAX;
	sce_bm_data->sv_registers = 0;
}

sce_si_strap void set_sce_virtual_register(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, uint32_t idx) {
	sce_bm_data->sv_registers = idx;
}
uint32_t append_new_const_data(Sce_Section_Const_Lists * lists, const void * buf, size_t size);
Sce_Binary_Machine_Instructions construct_sce_bmi(uint32_t ope1id, uint32_t ope2id, Sce_Binary_Instruction inst) ;
Sce_Binary_Section sce_start_build_binary_run_code(bool * is_error, Sce_Ast_Node* left, const char * resolve_path, size_t resolve_idx);
void chain_sce_bmi_value_of_create_bm(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Binary_Machine_Instructions sce_bmi) ;
void delete_sce_binary_instructions(Sce_Binary_Section* instructions);
void build_sce_binary_run_code_module(Sce_Create_Binary_Machine_Code_Data* sce_bm_data);
int build_sce_binary_run_code_toplevel_statement(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
void build_sce_binary_run_code_name(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
void build_sce_binary_run_code_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data);
void build_sce_binary_run_code_args(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_basic_array_symbol_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) ;
void build_sce_binary_run_code_sections(size_t* last_inst_index_, Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_basic_symbol_iden_and_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_basic_symbol_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_basic_symbol_iden_and_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_const_basic_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) ;
uint32_t build_sce_binary_run_code_basic_const_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_expr_statement(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_expr_ope(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
uint32_t build_sce_binary_run_code_basic_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
#endif 
