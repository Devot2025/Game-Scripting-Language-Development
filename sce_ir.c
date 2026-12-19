#include "sce_ir.h"
#include "sce_system_call.h"
#include "load_files.h"
#include "sce_reserved_symbols.h"
//#include "sce_bytecode_convert.h"

const uint8_t* debug_sce_ir_strs[]  = {
	SET_SCE_BINARY_MACHINE_TYPE(CONVERT_DEFINE_STR)
};
#define IF_LABEL_PREFIX_SIZE sizeof(if_label_prefix) - 1
#define START_LABEL_PREFIX_SIZE sizeof(start_label) - 1
#define MAIN_LABEL_PREFIX_SIZE sizeof(main_label) - 1
#define END_LABEL_PREFIX_SIZE sizeof(end_label) - 1

static const char end_while_label_prefix[] = "%%endwhile%lu";
static const char left_hand_value_error[]        = "Error : The left-hand side value must be a substituted value.";
static const char already_name_value_error[]     = "Error : %s is already defined.";
static const char not_defined_name_value_error[] = "Error : %s is not defined.";
static const char name_literal_error[] = "error: Name literal cannot be assigned to a variable.";
static const char name_found_error[] = "error: Name %s not found.";
static const char function_literal_error[] = "error: Cannot be treated as a function literal.";
static const char build_ast_error[] = "error: Invalid AST structure.";
static const char left_assignment_error[] = "error : The left-hand side value must be an assignment variable";
static const char ir_allocation_error[] = "error : Allocation failed during bytecode compilation.";
static const char ir_convert_inconsistent_error[] = "error : Inconsistent transformation detected during IR conversion.";
static const char repeat_count_grater_error[] = "error: repeat count must be an unsigned integer literal no greater than %"PRIu32".\n";
static const char sce_file_read_error[] = "error : Failed to read script: %s\n";
static const char undefined_name_error[] = "error :　Name '%s' not found.\n";
static const char for_in_syntax_error[] = "error : Failed to construct for-in syntax.\n";
static const char switch_syntax_error[] = "error : Failed to construct switch syntax.\n";
static const char ternary_expression_syntax_error[] = "error : Failed to construct ternary expression syntax.\n";
static const char switch_case_syntax_error[] = "error : Unexpected case clause in switch statement.\n";
static const char for_syntax_error[] = "error : Failed to construct for syntax.\n";
static const char function_args_error[] = "error: No matching overload found for '%s::%s' with %"PRIu32" arguments.";
static const char function_call_syntax_error[] = "error: Invalid function call syntax.";
static const char access_member_error[] = "Error : expect to ';'.";
static const char if_label_prefix[] = "%%if%lu";



static int64_t ir_cd_zero___ = 0;
static int64_t ir_cd_one___ = 1;

#define HAS_START_LABEL (1 << 0)
#define HAS_MAIN_LABEL (1 << 1)
#define HAS_END_LABEL (1 << 2)

#define SET_SCE_HAS_PHASE_LABEL(src_sce_bm_data, has_label) src_sce_bm_data->has_phase_label |= has_label
#define SCE_HAS_PHASE_LABEL(src_sce_bm_data, has_label) (src_sce_bm_data->has_phase_label & has_label)
#define get_now_register(src_sce_bm_data) (src_sce_bm_data).sv_registers
#define DEFAULT_ALLOC_DATA_SIZE 10
static const char chain_fld_name[] = "";
#define CHAIN_FILED_NAMES chain_fld_name
#define is_register_return(reg_id) reg_id == SCE_VIRTUAL_REGISTER_RETURN
#define DEBUG
#ifndef DEBUG
static void ir_compiler_error_debug_print(const char * format_, ...){
	va_list va;
	va_start(va, format_);
	(void)vfprintf(stderr, format_, va);
	va_end(va);
}
#define ir_compiler_error_debug(format___, ...) ir_compiler_error_debug_print(__LINE__,format___, ##__VA_ARGS__)
#else
static void ir_compiler_error_debug_print(int line_, const char * format_, ...){
	va_list va;
	va_start(va, format_);
	(void)fprintf(stderr, ">> DEBUG %d\n", line_);
	(void)vfprintf(stderr, format_, va);
	va_end(va);
}
#define TEMP_SAVE_FOR_REGISTER_CALCULATIONS 10
static void analysis_replacement_sce_compile_bytecode_stack_to_register(Sce_Create_Binary_Machine_Code_Data * sbm_, size_t beg_idx){
	/**
	 * OBJ U=0;<---REGISTER
	 * FUNC();
	 * OBJ U1=0;<---STACK
	 * FUNC();
	 * U1+=1;
	 * FOR(OBJ U = 0<---STACK; U < 10; ++U){
	 * 		FUNC();
	 * }
	*/
	
	/***
	 * i = u + 1 + y + r;
	 * REGISTER PLACEMENT 1
	 * R1 = i
	 * R2 = u
	 * R3 = y
	 * R4 = r
	 * R5 = R2 + R5
	 * R5 = R5 + R3
	 * R5 = R5 + R4
	 * R1 = R5
	 * REGISTER PLACEMENT 2
	 * i = u + 1 + y + r
	 * FUNC();
	 * u = 1;
	 * R2 = R1(u) + R2(1)
	 * R2 = R2 + R3(y)
	 * R2 = R2 + R4(r)
	 * R2(i)
	 * SAVE----> (R1 ~ R4)?
	 * (SP+1)=R1
	 * FUNC();
	 * LOAD----> (R1 ~ R4)?
	 * (SP+1)=1
	 * 
	 * --->RESOLVE SAVE R1
	 * 
	 * REGISTER PLACEMENT 3
	 * SAVE USE REGISTER R1 ~ R4?
	 * u = r + t;
	 * func(r);
	 * u = 1;
	 * ---> u
	 * SP+1=u
	 * SP+1=R1(r)+R2(t)
	 * NOT SAVE R1(r) AND R2(t)
	 * FUNC();
	 * SP+1=1
	 * REGISTER PLACEMENT 4
	 * u = r + t;
	 * 1+1+func(r);
	 * u = 1;
	 * R1 = R2 + R3
	 * SP+1=R1
	 * R2, R3 NOT SAVE
	 * R1 + R2 + FUNC();
	 * R1=2
	 * SAVE R1
	 * 1 + 1 + FUNC();
	 * R1 -> SAVE?
	 * SP+1=R1?
	 * When using functions, should the data always be placed in registers, or should the stack be expanded?
	*/
}
#define ir_compiler_error_debug(format___, ...) ir_compiler_error_debug_print(__LINE__, format___, ##__VA_ARGS__)

#endif
static void* memory_search(
    const void* memory,
    size_t memory_size,
    const void* target,
    size_t target_size
){
    if(target_size == 0 || target_size > memory_size) return NULL;

    const uint8_t* src = memory;
    const uint8_t* key = target;

    for(size_t i = 0; i <= memory_size - target_size; ++i){
        if(memcmp(src + i, key, target_size) == 0){
            return (void*)(src + i);
        }
    }

    return NULL;
}


uint32_t append_new_const_data(Sce_Section_Const_Lists * lists, const void * buf, size_t size){
	size_t bs_head_ = 0;
	for(size_t i = 0; i < lists->bs_len_; ++i){
		if(size <= lists->buf_size[i]){
			void * found = memory_search(
				lists->buffer_ + bs_head_,
				lists->buf_size[i],
				buf,
				size
			);

			if(found){
				return (size_t)((uint8_t*)found - lists->buffer_);
			}
		}
		bs_head_ += lists->buf_size[i];
	}
	if(!safety_realloc((void**)&lists->buffer_, lists->len_ + size, &lists->cap_, sizeof(uint8_t))) return UINT32_MAX;
	if(!safety_realloc((void**)&lists->buf_size, lists->bs_len_, &lists->bs_cap_, sizeof(size_t))) return UINT32_MAX;
	memcpy(lists->buffer_ + lists->len_, buf, sizeof(uint8_t) * size);
	size_t head_ = lists->len_;
	lists->len_ += size;
	*(lists->buf_size + lists->bs_len_++) = size;
	return (uint32_t)head_;
}
static uint32_t append_new_const_str_data(Sce_Section_Const_Lists * lists, const char * buf){
	return append_new_const_data(lists, buf, strlen(buf) + 1);
}

static bool construct_e_names(Sce_Event_Name_Lists * eve_){
	size_t def_ = DEFAULT_ALLOC_DATA_SIZE;
	eve_->e_cap_ = eve_->cap_ = def_;
	eve_->e_size_ = eve_->size_ =  0;
	eve_->symbol_ = smart_calloc(Sce_Binary_Symbols_Data, def_);
	eve_->e_symbol_ = smart_calloc(Sce_Binary_Symbols_Data, def_);

	return eve_->symbol_ == NULL && eve_->e_symbol_ == NULL;
}

static void counter_var_decl(Sce_Ast_Node * node_, uint32_t * rv1_, uint32_t * rv2_){
	if(!node_)return;
	if(is_sce_ast_type(node_, E_Sce_Ast_Var_Decl)) {
		/**
		 * 0+1 < 0
		 * rv2=1
		*/
		(*rv1_)++;

		if(*(rv1_) > *rv2_){
			*(rv2_)=(*rv1_);
		}
		return;
	}
	if(is_sce_ast_type(node_, E_Sce_Ast_Switch)){
		uint32_t i_ = *rv1_;
		(*rv1_)++;/*switch value*/
		if(*(rv1_) > *rv2_)	*(rv2_)=(*rv1_);
		for (Sce_Ast_Node* item = node_->right; item; item = item->left) {
			Sce_Ast_Node* switch_case = item->right;
			if (!switch_case) {
				break;
			}
			switch_case = switch_case->right;
			while (switch_case) {
				counter_var_decl(switch_case->right, rv1_, rv2_);
				switch_case = switch_case->left;
			}
			continue;
		}
		*rv1_ = i_;			

		return;
	}
	if(is_sce_ast_type(node_, E_Sce_Ast_For_In)){
		uint32_t i_ = *rv1_;
		(*rv1_)++;/*for index value*/
		if(*(rv1_) > *rv2_)	*(rv2_)=(*rv1_);
		(*rv1_)++;/*for array value*/
		if(*(rv1_) > *rv2_)	*(rv2_)=(*rv1_);
		counter_var_decl(node_->left, rv1_, rv2_);
		node_ = node_->right->right;
		while (node_) {
			counter_var_decl(node_->right, rv1_, rv2_);
			node_ = node_->left;
		}
		*rv1_ = i_;
		return;
	}
	if(is_sce_ast_type(node_, E_Sce_Ast_For)){
		uint32_t i_ = *rv1_;
	
		counter_var_decl(node_->left, rv1_, rv2_);
		node_ = node_->right->right->right;
		while (node_) {
			
			counter_var_decl(node_->right, rv1_, rv2_);
			node_ = node_->left;
	
		}

		*rv1_ = i_;
		return;
	}
	if(
	is_sce_ast_type(node_, E_Sce_Ast_If) ||
	is_sce_ast_type(node_, E_Sce_Ast_Else) ||
	is_sce_ast_type(node_, E_Sce_Ast_Else_If) ||
	is_sce_ast_type(node_, E_Sce_Ast_While)){
		uint32_t i_ = *rv1_;

		node_ = node_->right;
		while (node_) {
			counter_var_decl(node_->right, rv1_, rv2_);
			node_ = node_->left;
		}
		*rv1_ = i_;
		
		return;
	}
	if(is_sce_ast_type(node_, E_Sce_Ast_Expr)){
		node_ = node_->left;
		while(node_) {if(is_sce_ast_type(node_, E_Sce_Ast_Var_Decl)) {
			(*rv1_)++;
			if(*rv1_ > *rv2_)
			*(rv2_)=(*rv1_);

		}; node_ = node_->left;}
		return;
	}
	counter_var_decl(node_->left, rv1_, rv2_);
	counter_var_decl(node_->right, rv1_, rv2_);
}

static void delete_e_names(Sce_Event_Name_Lists * eve_){
	s_free(eve_->e_symbol_);
	s_free(eve_->symbol_);
}
static bool append_unconfirmed_symbols(Sce_Event_Name_Lists * eve_, const char * name_){
	if(!safety_realloc((void **)&eve_->symbol_, eve_->size_, &eve_->cap_, sizeof(Sce_Binary_Symbols_Data*))) return false;
	for(size_t i = 0; i < eve_->size_; ++i){
		Sce_Binary_Symbols_Data * sd_ = eve_->symbol_ + i;
		if(simple_strcmp(sd_->name_, name_)) return true;
	}

	(*(eve_->symbol_ + eve_->size_)).name_ = name_;
	(*(eve_->symbol_ + eve_->size_++)).i_ = 0;

	return true;
}
static bool append_event_name(Sce_Event_Name_Lists * eve_, const char * name_){

	if(!safety_realloc((void **)&eve_->e_symbol_, eve_->e_size_, &eve_->e_cap_, sizeof(Sce_Binary_Symbols_Data*))) return false;

	for(size_t i = 0; i < eve_->e_size_; ++i){
		
		Sce_Binary_Symbols_Data * e_sd_ = eve_->e_symbol_ + i;
		if(simple_strcmp(e_sd_->name_, name_)) return true;
	}
	(*(eve_->e_symbol_ + eve_->e_size_)).name_ = name_;
	(*(eve_->e_symbol_ + eve_->e_size_++)).i_ = 0;

	return true;
}
static bool resolve_event_name_symbols(Sce_Event_Name_Lists * eve_){
	size_t c_ = 0;
	
	if(!eve_->size_) return true;
	for(size_t i = 0; i < eve_->e_size_; ++i){
		Sce_Binary_Symbols_Data * e_sd_ = eve_->e_symbol_ + i; 
		for(size_t j = 0; j < eve_->size_; ++j){
			Sce_Binary_Symbols_Data * sd_ = eve_->symbol_ + j;
			if (!e_sd_->name_) break;
			if(simple_strcmp(e_sd_->name_, sd_->name_)) {
				e_sd_->name_ = NULL;
				c_++;
			}
			if(c_ == eve_->size_) return true;
		}
	}
	for(size_t i = 0; i < eve_->e_size_; ++i){
		if(eve_->e_symbol_[i].name_) ir_compiler_error_debug(name_found_error, eve_->e_symbol_[i].name_);
	}

	return false;
}

static Object_Name_Chain* new_object_name(Object_Name_Chain* now_, const char* name_, uint32_t oid) {
	Object_Name_Chain* new_ = smart_malloc(Object_Name_Chain, 1);
	if (!new_) return now_;
	new_->name_ = name_;
	new_->next_ = now_;
	new_->local_stack_id = oid;
	return new_;
}

static bool set_new_object_name(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char* name_) {
	Object_Name_Chain* obj_ = sce_bm_data->now_->object_;
	uint32_t i_ = 1;
	while (obj_) {
		if (simple_strcmp(obj_->name_, name_)) return true;
		i_++;
		obj_ = obj_->next_;
	}
	Nest_Object_Chain * nest_ = sce_bm_data->now_->next_;
	while(nest_){
		if(nest_->names_) break;
		obj_ = nest_->object_;
		while (obj_) {
			i_++;
			obj_ = obj_->next_;
		}
		nest_ = nest_->next_;
	}
	if(sce_bm_data->local_object_id) i_ += SCE_VIRTUAL_REGISTER_RETURN;
	else i_ = 0;
	sce_bm_data->now_->object_ = new_object_name(sce_bm_data->now_->object_, name_, i_);
	return false;
}

static bool set_new_label_name(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char* name_, uint32_t argc) {
	Object_Name_Chain* obj_ = sce_bm_data->now_->label_;
	while (obj_) {
		if (simple_strcmp(obj_->name_, name_) && sce_bm_data->now_->label_->overload == argc) return true;
		obj_ = obj_->next_;
	}
	sce_bm_data->now_->label_ = new_object_name(sce_bm_data->now_->label_, name_, argc);
	return false;
}

static Object_Name_Chain* search_object_chain_name(Nest_Object_Chain* chain_, const char* name_) {
	Object_Name_Chain* obj_ = chain_->object_;
	while (obj_) {

		if (simple_strcmp(obj_->name_, name_)) {
			return obj_;
		}
		obj_ = obj_->next_;
	}
	return obj_;
}

static Object_Name_Chain* search_label_chain_name(Nest_Object_Chain* chain_, const char* name_) {
	Object_Name_Chain* obj_ = chain_->label_;

	while (obj_) {
		if (simple_strcmp(obj_->name_, name_)) {
			return obj_;
		}
		obj_ = obj_->next_;
	}
	return obj_;
}

static Nest_Object_Chain* search_object_name_in_nest_object_chain(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char* name_, Object_Name_Chain ** res_) {
	Nest_Object_Chain* chain_ = sce_bm_data->now_;
	while (chain_) {
		if ((*res_ = search_object_chain_name(chain_, name_))) return chain_;
		chain_ = chain_->next_;
	}
	return NULL;
}

static Nest_Object_Chain* search_label_name_in_nest_label_chain(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char* name_, Object_Name_Chain ** label_) {
	Nest_Object_Chain* chain_ = sce_bm_data->now_;
	while (chain_) {
		
		if ((*label_ = search_label_chain_name(chain_, name_))) return chain_;
		chain_ = chain_->next_;
	}
	return NULL;
}
Sce_Binary_Machine_Instructions construct_sce_bmi(uint32_t ope1id, uint32_t ope2id, Sce_Binary_Instruction inst) {
	Sce_Binary_Machine_Instructions dst_ = {.ope1 = ope1id, .ope2 = ope2id, .sce_bmr_code = inst};
	return dst_;
}
static Sce_Binary_Machine_Instructions* gen_sce_bmi(uint32_t ope1id, uint32_t ope2id, Sce_Binary_Instruction inst) {
	Sce_Binary_Machine_Instructions* dst_ = smart_malloc(Sce_Binary_Machine_Instructions, 1);
	if (!dst_) return NULL;
	memset(dst_, 0, sizeof(*dst_));
	dst_->ope1 = ope1id;
	dst_->ope2 = ope2id;
	dst_->sce_bmr_code = inst;
	return dst_;
}



static void delete_sce_binary_instruction_array(
	Sce_Binary_Machine_Instructions* instructions
) {
	if (!instructions) return;
	s_free(instructions);
}

static bool reserve_instruction_array(
	Sce_Binary_Machine_Instructions** array,
	size_t* capacity,
	size_t needed
) {
	return safety_realloc(
		(void **)array, needed, capacity, sizeof(**array)
	);
}

static bool append_instruction_copy(
	Sce_Binary_Machine_Instructions** array,
	size_t* count,
	size_t* capacity,
	const Sce_Binary_Machine_Instructions* instruction
) {
	
	if (!instruction || *count == SIZE_MAX ||
		!reserve_instruction_array(array, capacity, *count)) return false;
	*(*array + (*count)++) = *instruction;
	return true;
}

static bool append_instruction_value(
	Sce_Binary_Machine_Instructions** array, 
	size_t* count,
	size_t* capacity,
	Sce_Binary_Machine_Instructions* instruction
) {
	if (!append_instruction_copy(array, count, capacity, instruction)) return false;
	return true;
}

static bool append_instruction(
	Sce_Binary_Machine_Instructions** array, 
	size_t* count,
	size_t* capacity,
	Sce_Binary_Machine_Instructions* instruction
) {
	if (!append_instruction_copy(array, count, capacity, instruction)) return false;
	s_free(instruction);
	return true;
}

static bool insert_instruction_after(
	Sce_Binary_Machine_Instructions** array,
	size_t* count,
	size_t* capacity,
	size_t after_index,
	Sce_Binary_Machine_Instructions* instruction
) {
	if (!instruction || after_index >= *count || *count == SIZE_MAX ||
		!reserve_instruction_array(array, capacity, *count)) {
			return false;
		}
	if (after_index + 1 < *count) {
		memmove(*array + after_index + 2, *array + after_index + 1,
			(*count - after_index - 1) * sizeof(**array));
	}
	*(*array + after_index + 1) = *instruction;
	++*count;
	s_free(instruction);
	return true;
}

static void insert_after_current(
	Sce_Create_Binary_Machine_Code_Data* data,
	size_t after_index,
	Sce_Binary_Machine_Instructions* instruction
) {
	if (!insert_instruction_after(&data->sce_bmi_array, &data->sce_bmi_count,
		&data->sce_bmi_capacity, after_index, instruction)) {
		data->is_error = true;
	}
}

static void insert_after_global(
	Sce_Create_Binary_Machine_Code_Data* data,
	size_t after_index,
	Sce_Binary_Machine_Instructions* instruction
) {
	if (!insert_instruction_after(&data->sce_bmi_global_array, &data->sce_bmi_global_count,
		&data->sce_bmi_global_capacity, after_index, instruction)) {
		data->is_error = true;
	}
}

void chain_sce_bmi_value_of_create_bm(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Binary_Machine_Instructions sce_bmi) {
	if (!append_instruction_value(&sce_bm_data->sce_bmi_array, &sce_bm_data->sce_bmi_count,
		&sce_bm_data->sce_bmi_capacity, &sce_bmi)) {
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data->is_error = true;
	}
}

static void chain_sce_bmi_of_create_bm(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Binary_Machine_Instructions* sce_bmi) {
	if (!append_instruction(&sce_bm_data->sce_bmi_array, &sce_bm_data->sce_bmi_count,
		&sce_bm_data->sce_bmi_capacity, sce_bmi)) {
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data->is_error = true;
	}
}

static void chain_global_sce_bmi_of_create_bm(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Binary_Machine_Instructions* sce_bmi) {
	if (!append_instruction(&sce_bm_data->sce_bmi_global_array, &sce_bm_data->sce_bmi_global_count,
		&sce_bm_data->sce_bmi_global_capacity, sce_bmi)) {
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data->is_error = true;
	}
}
static inline void delete_sce_run_dynamic_link(size_t size_, Sce_Dynamic_Link * dy_link) {
	if(!dy_link) return;
    for (size_t i = 0; i < size_; i++){
        s_free((dy_link + i)->path_);
    }
    s_free(dy_link);
}

void delete_sce_binary_instructions(Sce_Binary_Section* instructions) {
	if (!instructions) return;
	delete_sce_run_dynamic_link(instructions->d_count, instructions->os_dy_link);

	if (instructions->instructions) {
		/*for (size_t i = 0; i < instructions->count; ++i) {
			Sce_Binary_Machine_Instructions* instruction = instructions->instructions + i;
			if (instruction_has_string_operand(instruction->sce_bmr_code))
				s_free(instruction->scope2);
		}
		*/
		s_free(instructions->instructions);
	}
	instructions->instructions = NULL;
	instructions->count = 0;
	s_free(instructions->bytes.c_bytes_);
}

static bool resolve_local_label_positions(Sce_Binary_Section* instructions) {
	if (!instructions || !instructions->instructions) return true;
	if (instructions->count > UINT32_MAX) return false;

	
	Sce_Binary_Machine_Instructions* code = instructions->instructions;
	size_t region_start = 0;
	
	
	typedef struct LLabel_Lines{
		size_t * lines;
		size_t capacity;
		Sce_Binary_Machine_Instructions ** jmps;
		size_t capacity_1;
		size_t count_1;
	}LLabel_Lines;
	LLabel_Lines ll_lines = {
		.lines = smart_malloc(size_t, DEFAULT_ALLOC_DATA_SIZE), .capacity = DEFAULT_ALLOC_DATA_SIZE,
		.jmps = smart_malloc(Sce_Binary_Machine_Instructions *, DEFAULT_ALLOC_DATA_SIZE), .capacity_1 = DEFAULT_ALLOC_DATA_SIZE, .count_1 = 0
	};
	if(!ll_lines.lines) goto FALSE_PROCESS;
	if(!ll_lines.jmps) goto FALSE_PROCESS;
	smart_memset_max(ll_lines.lines, size_t, ll_lines.capacity);

	while (region_start < instructions->count) {

		
		while (region_start < instructions->count &&
			  (code + region_start)->sce_bmr_code != E_SCE_BINARY_INST_LABEL__) 
			  ++region_start;
		
		if (region_start == instructions->count) break;
		
		size_t region_end = region_start + 1;
		while (region_end < instructions->count &&
			(code + region_end)->sce_bmr_code != E_SCE_BINARY_INST_LABEL__) {

			if ((code + region_end)->sce_bmr_code == E_SCE_BINARY_INST_LLABEL__) {
				size_t cap = ll_lines.capacity;
				if(safety_realloc((void**)&ll_lines.lines, (code + region_end)->ope2, &ll_lines.capacity,  sizeof(size_t))){

					smart_memset_max(&ll_lines.lines[cap], size_t, ll_lines.capacity - cap);					
					ll_lines.lines[(code + region_end)->ope2] = region_end;
					(code + region_end)->ope2 = (uint32_t)region_end;
				}
				else{
					goto FALSE_PROCESS;
				}
			}
			if ((code + region_end)->sce_bmr_code == E_SCE_BINARY_INST_JMP__ &&
			 	!(code + region_end)->ope2
				){
				if(safety_realloc((void**)&ll_lines.jmps,  ll_lines.count_1, &ll_lines.capacity_1, sizeof(Sce_Binary_Machine_Instructions*))){
					ll_lines.jmps[ll_lines.count_1++] = (code + region_end);
				}
				else{
					goto FALSE_PROCESS;
				}
			}
			++region_end;
		}

		for(size_t i = 0; i < ll_lines.count_1; ++i){
			size_t id = ll_lines.jmps[i]->ope1;

			if(ll_lines.capacity <= id) goto FALSE_PROCESS;
			size_t label_test = ll_lines.lines[id];
			if(test_size_t_max(label_test))	goto FALSE_PROCESS;
			size_t ope1 = id;
			size_t ope2 = 0;
			ope2 = (label_test + code >= ll_lines.jmps[i]) ? NORMAL_LLABEL_OPE_IDX : UNSIGNED_NORMAL_LLABEL_OPE_IDX;
			ope1 = (label_test + code >= ll_lines.jmps[i]) ? (size_t)(label_test + code - ll_lines.jmps[i]) : (size_t)(ll_lines.jmps[i] - (label_test + code));
			//printf("%zu, %zu\n", label_test + code, ll_lines.jmps[i]);
			ll_lines.jmps[i]->ope1 = (uint32_t)ope1;
			ll_lines.jmps[i]->ope2 = (uint32_t)ope2;
		}
		region_start = region_end;
		ll_lines.count_1 = 0;
		
		continue;
	}
	
	s_free(ll_lines.lines);
	s_free(ll_lines.jmps);
	return true;
	FALSE_PROCESS:
	s_free(ll_lines.lines);
	s_free(ll_lines.jmps);
	return false;
}

static inline void sce_virtual_register(uint32_t register_num) {
	if (register_num > SCE_VIRTUAL_REGISTER_MAX) return;
}
static uint32_t get_system_call_idx(Sce_Ast_Node* left) {
	if (!left) return UINT32_MAX;
	if (is_sce_ast_type(left, E_Sce_Ast_Iden)) {
		if (!left->data.buf) return UINT32_MAX;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_READ_STRING)) return SYSTEM_CALL_READ;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_WRITE_STRING)) return SYSTEM_CALL_WRITE;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_OPEN_STRING)) return SYSTEM_CALL_OPEN;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_CLOSE_STRING)) return SYSTEM_CALL_CLOSE;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_SIZEOF_STRING)) return SYSTEM_CALL_SIZEOF;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_RFLUSH_STRING)) return SYSTEM_CALL_RFLUSH;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_WFLUSH_STRING)) return SYSTEM_CALL_WFLUSH;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_THREAD_STRING)) return SYSTEM_CALL_THREAD;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_SP_STRING)) return SYSTEM_CALL_SP;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_SP_SIZE_STRING)) return SYSTEM_CALL_SP_SIZE;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_OS_STRING)) return SYSTEM_CALL_OS;
		if (simple_strcmp(left->data.buf, SYSTEM_CALL_SYS_PROC_STRING)) return SYSTEM_CALL_SYS_PROC;
		return 0;
	}
	return UINT32_MAX;
}
static Nest_Object_Chain* new_nest_object_chain(Nest_Object_Chain* now_nest, const char* name_) {
	Nest_Object_Chain* new_ = smart_malloc(Nest_Object_Chain, 1);
	if (!new_) return now_nest;
	new_->next_ = now_nest;
	new_->object_ = NULL;
	new_->label_ = NULL;
	new_->name_ = name_;
	return new_;
}
static void set_new_nest_object_chain(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char* name_) {
	sce_bm_data->now_ = new_nest_object_chain(sce_bm_data->now_, name_);
}
static void delete_obj_name_chain(Object_Name_Chain* now_obj) {
	while (now_obj) {
		Object_Name_Chain* now_ = now_obj;
		now_obj = now_obj->next_;

		s_free(now_);
	}
}
static void delete_now_nest(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {
	Nest_Object_Chain* now_ = sce_bm_data->now_;
	sce_bm_data->now_ = sce_bm_data->now_->next_;
	delete_obj_name_chain(now_->object_);
	delete_obj_name_chain(now_->label_);
	s_free(now_);
}

static char* new_nest_symbol_name(char* name1_, const char* name2_) {
	size_t len1_ = safety_strlen(name1_);
	size_t len2_ = safety_strlen(name2_);
	char* new_ = smart_malloc(char, len1_ + len2_ + 1);
	if (!new_) return NULL;
	memcpy(new_, name1_, len1_);
	memcpy(new_ + len1_, name2_, len2_);
	new_[len1_ + len2_] = '\0';
	return new_;
}
static uint32_t build_sce_binary_run_code_system_call(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast, int64_t sys, uint32_t system_call_argc){
	uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
	if (now_sv_register_num) {
		if (now_sv_register_num + system_call_argc < SCE_VIRTUAL_REGISTER_RETURN)
			chain_sce_bmi_of_create_bm(
				sce_bm_data, gen_sce_bmi(now_sv_register_num > system_call_argc ? system_call_argc : now_sv_register_num,
				 now_sv_register_num > system_call_argc ? now_sv_register_num : system_call_argc, E_SCE_BINARY_INST_SAVE_REGISTER__));
		else chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
	}
	reset_sce_virtual_register(sce_bm_data);
	uint32_t svr0 = new_sce_virtual_register(sce_bm_data);

	uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &sys, sizeof(int64_t));
	chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(svr0, h_, E_SCE_BINARY_INST_IMOV__));
	size_t pos_=sce_bm_data->sce_bmi_count;
	if (now_sv_register_num + system_call_argc >= SCE_VIRTUAL_REGISTER_RETURN)
	sce_bm_data->local_object_id += now_sv_register_num;

	build_sce_binary_run_code_args(sce_bm_data, ast->right);
	
	if (now_sv_register_num + system_call_argc >= SCE_VIRTUAL_REGISTER_RETURN)
	sce_bm_data->local_object_id -= now_sv_register_num;
	uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
	if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
		size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
		res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
		
		insert_after_current(
			sce_bm_data, pos_,
			gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
		);
	}
	if(now_sv_register_num){
		if (now_sv_register_num + system_call_argc >= SCE_VIRTUAL_REGISTER_RETURN)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
	}

	chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(res_argc_, 0, E_SCE_BINARY_INST_SYSTEM_CALL__));
	if(now_sv_register_num){
		if (now_sv_register_num + system_call_argc >= SCE_VIRTUAL_REGISTER_RETURN)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
	}
		
	if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
		size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
		chain_sce_bmi_value_of_create_bm(
			sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
		);
	}
	if (now_sv_register_num) {
		if (now_sv_register_num + system_call_argc < SCE_VIRTUAL_REGISTER_RETURN) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num > 
			system_call_argc ? now_sv_register_num : system_call_argc, 
			now_sv_register_num > system_call_argc ? system_call_argc : now_sv_register_num, E_SCE_BINARY_INST_LOAD_REGISTER__));
		}
		else {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
		}
		set_sce_virtual_register(sce_bm_data, now_sv_register_num);
	}
	return SCE_VIRTUAL_REGISTER_RETURN;
}
static uint32_t build_sce_binary_run_code_call_function(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	/*
	printf("%%%%%%%%%%%%%%\n");
	for(Nest_Object_Chain * is_ = sce_bm_data->now_; is_; is_ = is_->next_) {
		printf("#######BEG\n");
		for(Object_Name_Chain * iss_ = is_->label_; iss_; iss_ = iss_->next_) {
			printf("func >>%s\n", iss_->name_);
		}
		printf("#######END\n");
	}
	printf("event %s %s\n", sce_bm_data->now_->names_, ast->left->data);
	*/
	int64_t sys = get_system_call_idx(ast->left);
	
	if (!sys) {
		
		if (is_sce_ast_type(ast->left, E_Sce_Ast_Std_Object_Cast)) {
			
			
			uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
			}
			reset_sce_virtual_register(sce_bm_data);
			size_t pos_ = sce_bm_data->sce_bmi_count;
			
			sce_bm_data->local_object_id += now_sv_register_num;
			build_sce_binary_run_code_args(sce_bm_data, ast->right);
			sce_bm_data->local_object_id -= now_sv_register_num;
			uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);

			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
				insert_after_current(
					sce_bm_data, pos_,
					gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
				);
			}
		
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(res_argc_, *(uint64_t*)ast->left->data.buf, E_SCE_BINARY_INST_OTMOV__));
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
			
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				chain_sce_bmi_value_of_create_bm(
					sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
				);
			}
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
				set_sce_virtual_register(sce_bm_data, now_sv_register_num);
			}
			
			(void)new_sce_virtual_register(sce_bm_data);
			return SCE_VIRTUAL_REGISTER_RETURN;
		}
		uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}
		reset_sce_virtual_register(sce_bm_data);
		Object_Name_Chain * label_pos_;
		Nest_Object_Chain * chain_ = search_label_name_in_nest_label_chain(sce_bm_data, ast->left->data.buf, &label_pos_);
		if (!chain_) {
			goto OBJ_DECL_LABEL;
			return 0;
		}
		
		if(chain_->names_){
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			
			size_t pos_ = sce_bm_data->sce_bmi_count;
			sce_bm_data->local_object_id += now_sv_register_num;
			
			build_sce_binary_run_code_args(sce_bm_data, ast->right);
			sce_bm_data->local_object_id -= now_sv_register_num;
			uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
			
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;

				insert_after_current(
					sce_bm_data, pos_,
					 gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
				);
			}
			if(label_pos_->overload == now_sce_virtual_register(sce_bm_data)) goto Found_Label;
			label_pos_ = label_pos_->next_;
			const char* tmp_debug_ = chain_->names_;
			while(chain_){
				while(label_pos_){
					if(label_pos_->overload == now_sce_virtual_register(sce_bm_data)) goto Found_Label;
					label_pos_ = label_pos_->next_;
					
				}
				chain_ = chain_->next_;
			}
			ir_compiler_error_debug(function_args_error, tmp_debug_, ast->left->data.buf, now_sce_virtual_register(sce_bm_data));
			sce_bm_data->is_error = true;
			return 0;
			Found_Label:
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, 
			construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->left->data.buf), E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__));	
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));	
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				chain_sce_bmi_value_of_create_bm(
					sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
				);
			}
		}
		else{
			
				OBJ_DECL_LABEL:;
				Object_Name_Chain * obj_;
				Nest_Object_Chain * chain_ = search_object_name_in_nest_object_chain(sce_bm_data, ast->left->data.buf, &obj_);
				if (!chain_) {
					ir_compiler_error_debug(not_defined_name_value_error, ast->left->data.buf);
					sce_bm_data->is_error = true;
					return 0;
				}
				if(obj_->local_stack_id) {
					uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, obj_->local_stack_id, E_SCE_BINARY_INST_RRMOV__));
					size_t pos_ = sce_bm_data->sce_bmi_count;
					sce_bm_data->local_object_id += now_sv_register_num;
					
					build_sce_binary_run_code_args(sce_bm_data, ast->right);
					sce_bm_data->local_object_id -= now_sv_register_num;
					uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
					
					if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
						size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
						res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
						
						insert_after_current(
							sce_bm_data, pos_,
							gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
						);
					}
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_NFRMOV__));	
					if(now_sv_register_num)
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
					if(now_sv_register_num)					
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
					if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
						size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
						chain_sce_bmi_value_of_create_bm(
							sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
						);
					}
				}
				else if(chain_->names_ && chain_ != sce_bm_data->now_){
					
					uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
					size_t pos_ = sce_bm_data->sce_bmi_count;
					sce_bm_data->local_object_id += now_sv_register_num;

					build_sce_binary_run_code_args(sce_bm_data, ast->right);
					sce_bm_data->local_object_id -= now_sv_register_num;
					uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
					
					if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
						size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
						res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
						insert_after_current(
							sce_bm_data, pos_,
							gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
						);
					}
					
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->left->data.buf), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));	
					chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_NFRMOV__));
					if(now_sv_register_num)
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));	
					if(now_sv_register_num)
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_STACK_POINT__));
					if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
						size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
						chain_sce_bmi_value_of_create_bm(
							sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
						);
					}
				}
				else{
					build_sce_binary_run_code_args(sce_bm_data, ast->right);
					chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), append_new_const_str_data(&sce_bm_data->const_sections_name, ast->left->data.buf), E_SCE_BINARY_INST_CALL__));
				}
				
			
		}
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_sv_register_num);
		}
		else {
			sce_bm_data->sv_registers = 0;
			//reset_sce_virtual_register(sce_bm_data); /**11/7 => BUG?*/
		}
		(void)new_sce_virtual_register(sce_bm_data);

		return SCE_VIRTUAL_REGISTER_RETURN;
	}
	else if (sys == SYSTEM_CALL_READ) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_read_args__);
	}
	else if (sys == SYSTEM_CALL_SP) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_sp_args__);
	}
	
	else if (sys == SYSTEM_CALL_SP_SIZE) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_sp_args__);
	}
	
	else if (sys == SYSTEM_CALL_SYS_PROC) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_sys_proc_args__);
	}
	
	else if (sys == SYSTEM_CALL_WRITE) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_write_args_max__);
		
	}
	else if(sys == SYSTEM_CALL_WFLUSH){
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_wflush_args__);

	}
	else if(sys == SYSTEM_CALL_RFLUSH){
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_rflush_args__);

	}
	else if(sys == SYSTEM_CALL_OS){
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_os_args__);

	}
	else if(sys == SYSTEM_CALL_CLOSE){
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_close_args__);
	}	
	else if(sys == SYSTEM_CALL_THREAD){
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_thread_args__);
	}
	else if (sys == SYSTEM_CALL_SIZEOF) {
		uint32_t now_sv_register_num = get_now_register(*sce_bm_data);	
		if (now_sv_register_num) {
			if (now_sv_register_num + system_call_sizeof_args__ < SCE_VIRTUAL_REGISTER_RETURN)
				chain_sce_bmi_of_create_bm(
					sce_bm_data, gen_sce_bmi(now_sv_register_num > system_call_sizeof_args__ ? system_call_sizeof_args__ : now_sv_register_num,
					 now_sv_register_num > system_call_sizeof_args__ ? now_sv_register_num : system_call_sizeof_args__, E_SCE_BINARY_INST_SAVE_REGISTER__));

			else chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}
		reset_sce_virtual_register(sce_bm_data);

		uint32_t svr0 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &sys, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(svr0, h_, E_SCE_BINARY_INST_IMOV__));
		size_t pos_=sce_bm_data->sce_bmi_count;
		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			insert_after_current(
				sce_bm_data, pos_,
				gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
			);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sce_virtual_register(sce_bm_data), 0, E_SCE_BINARY_INST_SYSTEM_CALL__));
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			chain_sce_bmi_value_of_create_bm(
				sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
			);
		}
		if (now_sv_register_num) {
			if (now_sv_register_num + system_call_sizeof_args__ < SCE_VIRTUAL_REGISTER_RETURN) {
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num > 
				system_call_sizeof_args__ ? now_sv_register_num : system_call_sizeof_args__, 
				now_sv_register_num > system_call_sizeof_args__ ? system_call_sizeof_args__ : now_sv_register_num, E_SCE_BINARY_INST_LOAD_REGISTER__));
			}
			else {

				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			}
			set_sce_virtual_register(sce_bm_data, now_sv_register_num);

		}

		return SCE_VIRTUAL_REGISTER_RETURN;

	}
	else if (sys == SYSTEM_CALL_OPEN) {
		return build_sce_binary_run_code_system_call(sce_bm_data, ast, sys, system_call_open_args_max__);
	}
	else{
		if(!ast->left) {
			ir_compiler_error_debug(function_call_syntax_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		if (is_sce_ast_type(ast->left, E_Sce_Ast_Std_Object_Cast)) {
			uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
			}
			reset_sce_virtual_register(sce_bm_data);
			size_t pos_ = sce_bm_data->sce_bmi_count;
			sce_bm_data->local_object_id += now_sv_register_num;
			build_sce_binary_run_code_args(sce_bm_data, ast->right);
			sce_bm_data->local_object_id -= now_sv_register_num;
			uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
			
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				uint32_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;

				insert_after_current(
					sce_bm_data, pos_,
					gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
				);
			}
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(res_argc_, *(uint64_t*)ast->left->data.buf, E_SCE_BINARY_INST_OTMOV__));
			if(now_sv_register_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				uint32_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				chain_sce_bmi_value_of_create_bm(
					sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
				);
			}
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
				set_sce_virtual_register(sce_bm_data, now_sv_register_num);
			}
			else {
				sce_bm_data->sv_registers = 0;
			}
			(void)new_sce_virtual_register(sce_bm_data);
			return SCE_VIRTUAL_REGISTER_RETURN;
		}
		if(is_sce_ast_type(ast->left, E_Sce_Ast_Call_Function)){
			build_sce_binary_run_code_call_function(sce_bm_data, ast->left);
		}
		else if(is_sce_ast_type(ast->left, E_Sce_Ast_List_Array_Access)){
			uint32_t i = build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, i, E_SCE_BINARY_INST_RRMOV__));	

		}
		else if (is_sce_ast_type(ast->left, E_Sce_Ast_Error)) {
			ir_compiler_error_debug(ast->left->data.buf);
			sce_bm_data->is_error = true;
			return 0;
		}
		else{
			ir_compiler_error_debug(function_call_syntax_error);
			sce_bm_data->is_error = true;
			return 0;
		}

		uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}

		reset_sce_virtual_register(sce_bm_data);
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		size_t pos_=sce_bm_data->sce_bmi_count;
		sce_bm_data->local_object_id += now_sv_register_num;
		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		sce_bm_data->local_object_id -= now_sv_register_num;
		uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
			insert_after_current(
				sce_bm_data, pos_,
				gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
			);
		}

		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_NFRMOV__));	
		if(now_sv_register_num)			
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
		if(now_sv_register_num)					
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			chain_sce_bmi_value_of_create_bm(
				sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
			);
		}
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_sv_register_num);
		}
		else sce_bm_data->sv_registers = 0;
		return SCE_VIRTUAL_REGISTER_RETURN;

		
	}
	
}

static int build_opt_sce_binary_run_code_expr_ope(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {

	if (!ast) return -1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Add_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Mul_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Sub_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Div_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Mod_Assigment)) return 1;
	if (is_sce_ast_type(ast, E_Sce_Ast_Var_Decl)) return 1;
	if(is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) return -3;
	if(is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) return -3;
	if(is_sce_ast_type(ast, E_Sce_Ast_Pre_Increment)) return -3;
	if(is_sce_ast_type(ast, E_Sce_Ast_Pre_Decrement)) return -3;
	if(is_sce_ast_type(ast, E_Sce_Ast_Post_Increment)) return -3;
	if(is_sce_ast_type(ast, E_Sce_Ast_Post_Decrement)) return -3;
	if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {
		build_sce_binary_run_code_call_function(sce_bm_data, ast);
		return -2;
	}
	int i = build_opt_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
	int j = build_opt_sce_binary_run_code_expr_ope(sce_bm_data, ast->right);
	if (i == -2 || j == -2) {
		return -2;
	}
	if (i == 1 || j == 1) {
		return 1;
	}
	return -1;
}

static Sce_Max_Registers_Chain* new_chain_max_register(Sce_Max_Registers_Chain* now_) {
	Sce_Max_Registers_Chain* chain_ = smart_malloc(Sce_Max_Registers_Chain, 1);
	if (!chain_) return now_;
	chain_->next_ = now_;
	chain_->max_registers = 0;
	return chain_;
}

static Sce_Max_Registers_Chain* delete_chain_max_register(Sce_Max_Registers_Chain* now_) {
	Sce_Max_Registers_Chain* chain_ = now_->next_;
	s_free(now_);
	return chain_;
}
static void initalized_block_inf(Sce_Create_Binary_Machine_Code_Data * bm_data){
	bm_data->sv_local_label = 0;
	bm_data->exit_label_id = SIZE_MAX;
	bm_data->all_break_exit_label_id = SIZE_MAX;
	bm_data->exit_label_id = SIZE_MAX;
}
static void build_sce_binary_run_code_function_link(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	
	reset_sce_virtual_register(sce_bm_data);
	initalized_block_inf(sce_bm_data);
	uint32_t i_ = 0;
	for (Sce_Ast_Node* right_ = ast->right; right_; right_ = right_->left) {
		if (is_sce_ast_type(right_, E_Sce_Ast_Parameter_Args_Decl)) {
			i_++;
		}
	}

	Sce_Ast_Node * nodes_ = ast->left;
	uint32_t reg_ = new_sce_virtual_register(sce_bm_data);
	if(nodes_) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(reg_, append_new_const_str_data(&sce_bm_data->const_sections_name, nodes_->left->data.buf), E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(reg_, append_new_const_str_data(&sce_bm_data->const_sections_name, nodes_->right->data.buf), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
		//chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(reg_, i_, E_SCE_BINARY_INST_LINK_FUNCTION_TEST__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(reg_, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_LINK_FUNCTION__));
	}
	//printf("%s %lu\n", ast->data.buf, i_);
	sce_bm_data->is_error = set_new_label_name(sce_bm_data, ast->data.buf, i_ + 1);
}

static void build_sce_binary_run_code_function_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) {
		ir_compiler_error_debug(build_ast_error);
		sce_bm_data->is_error = true;
		return;
	}
	reset_sce_virtual_register(sce_bm_data);
	initalized_block_inf(sce_bm_data);

	chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_LABEL__));
	append_cchar_u8_string_basic(&sce_bm_data->now_nest_name_, end_label, END_LABEL_PREFIX_SIZE);
	sce_bm_data->now_function_name_size_ = END_LABEL_PREFIX_SIZE;
	set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);

	sce_bm_data->now_->names_ = NULL;
	sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);
	
	size_t start_index = sce_bm_data->sce_bmi_count ? sce_bm_data->sce_bmi_count - 1 : SIZE_MAX;
	const char sce_args1_name[] = "fld";
	sce_bm_data->local_object_id++;
	sce_bm_data->is_error = set_new_object_name(sce_bm_data, sce_args1_name);
	if (sce_bm_data->is_error) return;
	uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
	chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->now_->object_->local_stack_id, ope1, E_SCE_BINARY_INST_RRALLOC__));
	uint32_t i_ = 1;
	for (Sce_Ast_Node* right_ = ast->right; right_; right_ = right_->left) {
		if (is_sce_ast_type(right_, E_Sce_Ast_Parameter_Args_Decl)) {
			char* value_ = (char*)right_->data.buf;
			i_++;
			sce_bm_data->is_error = set_new_object_name(sce_bm_data, value_);
			if (sce_bm_data->is_error) {


				ir_compiler_error_debug(already_name_value_error, value_);
				sce_bm_data->is_error = true;
				return;
			}
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->now_->object_->local_stack_id, ope1, E_SCE_BINARY_INST_RRALLOC__));

		}
		else if (is_sce_ast_type(right_, E_Sce_Ast_Error)) {
			ir_compiler_error_debug(right_->data.buf);
			sce_bm_data->is_error = true;
			return;
		}
		else assert(false);
	}
	uint32_t argc = i_;
	if (start_index == SIZE_MAX) {
		ir_compiler_error_debug(ir_convert_inconsistent_error);
		sce_bm_data->is_error = true;
		return;
	}
	(sce_bm_data->sce_bmi_array + start_index)->ope1 = now_sce_virtual_register(sce_bm_data);
	reset_sce_virtual_register(sce_bm_data);
	Sce_Ast_Node * ast_ = ast;
	uint32_t tmp_ = i_;
	while (ast) {
		counter_var_decl(ast->right, &i_, &tmp_);
		if (sce_bm_data->is_error) return;

		ast = ast->left;

	}
	i_ = tmp_;
	sce_bm_data->local_object_id = i_;
	ast = ast_;
	while (ast) {
		build_sce_binary_run_code_expr_statement(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return;
		ast = ast->left;
	}
	size_t stack_idx_ = sce_bm_data->sce_bmi_count - 1;
	if (!sce_bm_data->sce_bmi_count ||
		(sce_bm_data->sce_bmi_array + sce_bm_data->sce_bmi_count - 1)->sce_bmr_code != E_SCE_BINARY_INST_RET__) {
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, 0, E_SCE_BINARY_INST_VMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, 0, E_SCE_BINARY_INST_RET__));
		stack_idx_ = sce_bm_data->sce_bmi_count - 1;
	}

	if (sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id) {
		stack_idx_++;
		insert_after_current(sce_bm_data, start_index,
			gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK__));
		stack_idx_++;
		insert_after_current(sce_bm_data, start_index,
			gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			
		Sce_Binary_Machine_Instructions ret_ = sce_bm_data->sce_bmi_array[stack_idx_];
		sce_bm_data->sce_bmi_array[stack_idx_] = construct_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, ret_);
		stack_idx_++;
		ret_ = sce_bm_data->sce_bmi_array[stack_idx_];
		sce_bm_data->sce_bmi_array[stack_idx_] = construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, ret_);
			
	}
	sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);
	delete_now_nest(sce_bm_data);
	sce_bm_data->is_error = set_new_label_name(sce_bm_data, ast_->data.buf, argc);
}
static uint32_t get_sce_operator_override_index(const char * ope_buf_){
	if(simple_strcmp(ope_buf_, "+")) return SCE_ADD_OPERATOR_OVERRIDE;
	if(simple_strcmp(ope_buf_, "-")) return SCE_SUB_OPERATOR_OVERRIDE;
	if(simple_strcmp(ope_buf_, "*")) return SCE_MUL_OPERATOR_OVERRIDE;
	if(simple_strcmp(ope_buf_, "/")) return SCE_DIV_OPERATOR_OVERRIDE;
	if(simple_strcmp(ope_buf_, "%")) return SCE_MOD_OPERATOR_OVERRIDE;
	return UINT32_MAX;
}
static void build_sce_binary_run_code_ope_function_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {

	const char * ope_buf_ = ast->data.buf;
	ast = ast->left;/*SOURCE CODE*/
	if (!ast) {
		ir_compiler_error_debug(build_ast_error);
		sce_bm_data->is_error = true;
		return;
	}
	reset_sce_virtual_register(sce_bm_data);
	initalized_block_inf(sce_bm_data);

	chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_LABEL__));
	const char * func_name_ = ast->data.buf;
	append_cchar_u8_string_basic(&sce_bm_data->now_nest_name_, end_label, END_LABEL_PREFIX_SIZE);
	sce_bm_data->now_function_name_size_ = END_LABEL_PREFIX_SIZE;
	set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);

	sce_bm_data->now_->names_ = NULL;
	sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);
	
	size_t start_index = sce_bm_data->sce_bmi_count ? sce_bm_data->sce_bmi_count - 1 : SIZE_MAX;
	const char sce_args1_name[] = "fld";
	sce_bm_data->local_object_id++;
	sce_bm_data->is_error = set_new_object_name(sce_bm_data, sce_args1_name);
	if (sce_bm_data->is_error) return;
	uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
	chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->now_->object_->local_stack_id, ope1, E_SCE_BINARY_INST_RRMOV__));
	uint32_t i_ = 1;
	for (Sce_Ast_Node* right_ = ast->right; right_; right_ = right_->left) {
		if (is_sce_ast_type(right_, E_Sce_Ast_Parameter_Args_Decl)) {
			char* value_ = (char*)right_->data.buf;
			i_++;
			sce_bm_data->is_error = set_new_object_name(sce_bm_data, value_);
			if (sce_bm_data->is_error) {
				ir_compiler_error_debug(already_name_value_error, value_);
				sce_bm_data->is_error = true;
				return;
			}
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->now_->object_->local_stack_id, ope1, E_SCE_BINARY_INST_RRMOV__));
		}
		else if (is_sce_ast_type(right_, E_Sce_Ast_Error)) {
			ir_compiler_error_debug(right_->data.buf);
			sce_bm_data->is_error = true;
			return;
		}
		else assert(false);
	}
	uint32_t argc = i_;
	if (start_index == SIZE_MAX) {
		ir_compiler_error_debug(ir_convert_inconsistent_error);
		sce_bm_data->is_error = true;
		return;
	}
	(sce_bm_data->sce_bmi_array + start_index)->ope1 = now_sce_virtual_register(sce_bm_data);
	reset_sce_virtual_register(sce_bm_data);
	Sce_Ast_Node * ast_ = ast;
	uint32_t tmp_ = i_;
	while (ast) {
		counter_var_decl(ast->right, &i_, &tmp_);
		if (sce_bm_data->is_error) return;

		ast = ast->left;

	}
	i_ = tmp_;
	sce_bm_data->local_object_id = i_;
	ast = ast_;
	while (ast) {
		build_sce_binary_run_code_expr_statement(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return;

		ast = ast->left;
	}
	size_t stack_idx_ = sce_bm_data->sce_bmi_count - 1;
	if (!sce_bm_data->sce_bmi_count ||
		(sce_bm_data->sce_bmi_array + sce_bm_data->sce_bmi_count - 1)->sce_bmr_code != E_SCE_BINARY_INST_RET__) {
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, 0, E_SCE_BINARY_INST_VMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_BCMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, 0, E_SCE_BINARY_INST_RET__));
		stack_idx_ = sce_bm_data->sce_bmi_count - 1;
	}
	else{
		Sce_Binary_Machine_Instructions tmp_bc_ = *(sce_bm_data->sce_bmi_array + sce_bm_data->sce_bmi_count - 1);
		*(sce_bm_data->sce_bmi_array + sce_bm_data->sce_bmi_count - 1) = construct_sce_bmi(0, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_BCMOV__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, tmp_bc_);
		
		stack_idx_ = sce_bm_data->sce_bmi_count - 1;

	}
	if (sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id) {
		stack_idx_++;
		insert_after_current(sce_bm_data, start_index,
			gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK__));
		stack_idx_++;
		insert_after_current(sce_bm_data, start_index,
			gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			
		Sce_Binary_Machine_Instructions ret_ = sce_bm_data->sce_bmi_array[stack_idx_];
		sce_bm_data->sce_bmi_array[stack_idx_] = construct_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, ret_);
		stack_idx_++;
		ret_ = sce_bm_data->sce_bmi_array[stack_idx_];
		sce_bm_data->sce_bmi_array[stack_idx_] = construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, ret_);
			
	}
	
	chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(get_sce_operator_override_index(ope_buf_),  append_new_const_str_data(&sce_bm_data->const_sections_name, func_name_), E_SCE_BINARY_INST_OPE_LINK_FUNCTION__));
	sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);
	delete_now_nest(sce_bm_data);
	sce_bm_data->is_error = set_new_label_name(sce_bm_data, ast_->data.buf, argc);

}
static void delete_all_nest_object(Nest_Object_Chain * no_){
	while(no_){
		Nest_Object_Chain * non_ = no_->next_;
		delete_obj_name_chain(no_->object_);
		delete_obj_name_chain(no_->label_);
		s_free(no_);
		no_ = non_;
	}
}
static void delete_all_reg_chain(Sce_Max_Registers_Chain * reg_){
	while(reg_){
		reg_ = delete_chain_max_register(reg_);
	}
}
static void sce_built_bm_data_end_test(Sce_Create_Binary_Machine_Code_Data * bm_){
	if(bm_->is_error){
		delete_all_nest_object(bm_->now_);
		delete_all_reg_chain(bm_->state_register_max_chain);
	}
	else{
		if(bm_->now_){
			ir_compiler_error_debug(ir_convert_inconsistent_error);
			bm_->is_error = true;
			delete_all_nest_object(bm_->now_);
		}
		if(bm_->state_register_max_chain){
			delete_all_reg_chain(bm_->state_register_max_chain);
		}
	}
}
static Sce_Create_Binary_Machine_Code_Data initalized_sce_bm_data(Sce_Ast_Node * l, const char * resolve_path, size_t resolve_idx){
	Sce_Create_Binary_Machine_Code_Data sce_bm_data = { 0 };
	sce_bm_data.exit_label_id = SIZE_MAX;
	sce_bm_data.all_break_exit_label_id = SIZE_MAX;
	sce_bm_data.ast_ = l;
	init_u8_string_buffers(&sce_bm_data.now_nest_name_, 20);
	if(construct_e_names(&sce_bm_data.e_list)){
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data.is_error = true;
	}
	if(!append_event_name(&sce_bm_data.e_list, global_label)){
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data.is_error = true;
	}
	sce_bm_data.const_sections_name.buffer_ = smart_malloc(uint8_t, 100);
	if(!sce_bm_data.const_sections_name.buffer_) {
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data.is_error = true;
	}
	sce_bm_data.const_sections_name.cap_ = 100;
	sce_bm_data.const_sections_name.buf_size = smart_malloc(size_t, 10);
	if(!sce_bm_data.const_sections_name.buf_size) {
		ir_compiler_error_debug(ir_allocation_error);
		sce_bm_data.is_error = true;
	}
	sce_bm_data.const_sections_name.bs_cap_ = 10;
	sce_bm_data.os_dl = smart_malloc(Sce_Dynamic_Link, 10);
	if(!sce_bm_data.os_dl) sce_bm_data.is_error = true;
	sce_bm_data.d_cap = 10;
	sce_bm_data.ridx = resolve_idx;
	sce_bm_data.rpath = resolve_path;
	return sce_bm_data;
}
Sce_Binary_Section sce_start_build_binary_run_code(bool * is_error, Sce_Ast_Node* left, const char * resolve_path, size_t resolve_idx) {
	Sce_Binary_Section empty_result = { 0 };
	if (!left) {
		if (is_error) *is_error = false;
		return empty_result;
	}
	Sce_Create_Binary_Machine_Code_Data sce_bm_data = initalized_sce_bm_data(left, resolve_path, resolve_idx);
	build_sce_binary_run_code_module(&sce_bm_data);
	if(!resolve_event_name_symbols(&sce_bm_data.e_list)) sce_bm_data.is_error = true;
	if (sce_bm_data.sce_bmi_global_count) {
		chain_global_sce_bmi_of_create_bm(&sce_bm_data, gen_sce_bmi(0, EXIT_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		chain_global_sce_bmi_of_create_bm(&sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data.const_sections_name, exit_label), E_SCE_BINARY_INST_LABEL__));

		for (size_t i = 0; i < sce_bm_data.sce_bmi_count; ++i) {
			Sce_Binary_Machine_Instructions* instruction = sce_bm_data.sce_bmi_array + i;
			if (!append_instruction_copy(&sce_bm_data.sce_bmi_global_array,
				&sce_bm_data.sce_bmi_global_count, &sce_bm_data.sce_bmi_global_capacity,
				instruction)) {
				ir_compiler_error_debug(ir_allocation_error);

				sce_bm_data.is_error = true;
				break;
			}
			memset(instruction, 0, sizeof(*instruction));
		}
		delete_sce_binary_instruction_array(sce_bm_data.sce_bmi_array);
		sce_bm_data.sce_bmi_array = NULL;
		sce_bm_data.sce_bmi_count = sce_bm_data.sce_bmi_capacity = 0;
	}
	delete_u8_string_buffers(&sce_bm_data.now_nest_name_);

	bool using_global = sce_bm_data.sce_bmi_global_count != 0;
	
	Sce_Binary_Machine_Instructions* source = using_global
		? sce_bm_data.sce_bmi_global_array : sce_bm_data.sce_bmi_array;
	
	size_t count = using_global ? sce_bm_data.sce_bmi_global_count : sce_bm_data.sce_bmi_count;

	Sce_Binary_Section instructions = { 0 };
	instructions.count = count;
	instructions.instructions = source;
	instructions.rpath.resolve_len = resolve_idx;
	instructions.rpath.resolve_path = resolve_path;
	if (using_global) {
		sce_bm_data.sce_bmi_global_array = NULL;
		sce_bm_data.sce_bmi_global_count = sce_bm_data.sce_bmi_global_capacity = 0;
		delete_sce_binary_instruction_array(sce_bm_data.sce_bmi_array);
	}
	else {
		sce_bm_data.sce_bmi_array = NULL;
		sce_bm_data.sce_bmi_count = sce_bm_data.sce_bmi_capacity = 0;
		delete_sce_binary_instruction_array(sce_bm_data.sce_bmi_global_array);
	}

	if (!sce_bm_data.is_error &&
		!resolve_local_label_positions(&instructions)) {
		sce_bm_data.is_error = true;
	}
	instructions.bytes.c_bytes_ = sce_bm_data.const_sections_name.buffer_;
	instructions.bytes.len_ = sce_bm_data.const_sections_name.len_;
	instructions.d_count = sce_bm_data.d_count;
	instructions.os_dy_link = sce_bm_data.os_dl;

	s_free(sce_bm_data.const_sections_name.buf_size);
	s_free(sce_bm_data.using_name.data_);
	//s_free(sce_bm_data.os_dl);
	delete_e_names(&sce_bm_data.e_list);
	if (is_error) *is_error = sce_bm_data.is_error;
	sce_built_bm_data_end_test(&sce_bm_data);
	return instructions;
}
static Sce_Ast_Node* global_statement_end(Sce_Ast_Node * now, Sce_Ast_Node * beg_, Sce_Using_Name_Lists * un){
	
	
	
	
	if(!now && beg_){
		if(un->global_func_decl_){
			now = un->global_func_decl_;
			beg_->left = un->global_func_decl_;
			beg_ = un->global_func_decl_tail_;
			un->global_func_decl_ = NULL;
		}
		if(un->another_){
			if(!now) now = un->another_;
			beg_->left = un->another_;
			un->another_ = NULL;
		}
	}
	return now;
}
void build_sce_binary_run_code_module(Sce_Create_Binary_Machine_Code_Data* sce_bm_data) {
	Sce_Ast_Node* right_ = sce_bm_data->ast_;
	Sce_Ast_Node* right__ = NULL;
	chain_global_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0,  append_new_const_str_data(&sce_bm_data->const_sections_name, global_label), E_SCE_BINARY_INST_NAME__));
	chain_global_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(1, 0, E_SCE_BINARY_INST_NAME_REPEAT__));
	sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);
	append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_one___, sizeof(ir_cd_one___));
	set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);
	
	sce_bm_data->now_->names_ = global_label;
	size_t start_index = sce_bm_data->sce_bmi_global_count - 1;
	/**
	*/
	
	while ((right_ = global_statement_end(right_, right__, &sce_bm_data->using_name))) {
		int i = 0;

		if (is_sce_ast_module(right_)) i = build_sce_binary_run_code_toplevel_statement(sce_bm_data, right_->right);
		else if (is_sce_ast_type(right_, E_Sce_Ast_Error)) {
			ir_compiler_error_debug(right_->data.buf);
			sce_bm_data->is_error = true;
		}
		else{
			ir_compiler_error_debug(build_ast_error);
			sce_bm_data->is_error = true;
		}
		if (sce_bm_data->is_error) {
			
			delete_sce_ast_node(sce_bm_data->using_name.expr_);
			delete_sce_ast_node(sce_bm_data->using_name.another_);
			delete_sce_ast_node(sce_bm_data->using_name.global_func_decl_);
			break;
		}
		if(sce_bm_data->using_name.expr_){
			Sce_Ast_Node * tmp_ = right_->left;
			right_->left = sce_bm_data->using_name.expr_;
			sce_bm_data->using_name.expr_tail_->left = tmp_;
			sce_bm_data->using_name.expr_ = NULL;
		}
		if(i == 1 && sce_bm_data->using_name.global_func_decl_){
			
			Sce_Ast_Node * tmp_ = right_;
			right_ = sce_bm_data->using_name.global_func_decl_;
			if(right__) right__->left = right_;
			sce_bm_data->using_name.global_func_decl_tail_->left = tmp_;
			sce_bm_data->using_name.global_func_decl_ = NULL;
			
			continue;
		}
		
		if(i == 2 && sce_bm_data->using_name.another_){

			Sce_Ast_Node * tmp_ = right_;
			right_ = sce_bm_data->using_name.another_;
			if(right__) right__->left = right_;
			sce_bm_data->using_name.another_tail_->left = tmp_;
			sce_bm_data->using_name.another_ = NULL;
			continue;
		}
		if(!right__){
			right__ = right_;
		}
		else right__ = right__->left;
		right_ = right_->left;
	}
	
	if (sce_bm_data->state_register_max_chain->max_registers) {
		insert_after_global(sce_bm_data, start_index,
			gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers, 0, E_SCE_BINARY_INST_ADD_STACK__));
		chain_global_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers, 0, E_SCE_BINARY_INST_SUB_STACK__));
	}
	sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);
	delete_now_nest(sce_bm_data);
}

static bool get_name_repeat_count(Sce_Ast_Node* meta, uint32_t* repeat_count) {
	if (!repeat_count) return false;
	*repeat_count = 0;
	if (!meta) return true;

	if (is_sce_ast_type(meta, E_Sce_Ast_Name_Once)) {
		*repeat_count = 1;
		return true;
	}
	if (!is_sce_ast_type(meta, E_Sce_Ast_Name_Repeat) || !meta->right)
		return is_sce_ast_type(meta, E_Sce_Ast_Name_Repeat);

	Sce_Ast_Node* count = meta->right;
	while (count && is_sce_ast_type(count, E_Sce_Ast_Pare))
		count = count->right;
	if (!count || !is_sce_ast_type(count, E_Sce_Ast_Int_Value) || !count->data.buf)
		return false;

	uint64_t value = *(const uint64_t*)count->data.buf;
	if (value > UINT32_MAX) return false;
	*repeat_count = (uint32_t)value;
	return true;
}

int build_sce_binary_run_code_toplevel_statement(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;
	sce_bm_data->end_ = UINT32_MAX;
	sce_bm_data->local_object_id = 0;
	
	if (is_sce_ast_type(ast, E_Sce_Ast_Name_Statement_Decl)) {
		if(sce_bm_data->using_name.global_func_decl_) return 1;

		if(sce_bm_data->using_name.another_) return 2;

		uint32_t repeat_count = 0;
		if (!get_name_repeat_count(ast->left, &repeat_count)) {
			ir_compiler_error_debug(repeat_count_grater_error, UINT32_MAX);
			sce_bm_data->is_error = true;
			return 0;
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_NAME__));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(repeat_count, 0, E_SCE_BINARY_INST_NAME_REPEAT__));
		set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);
		sce_bm_data->now_->names_ = ast->data.buf;
		append_event_name(&sce_bm_data->e_list, ast->data.buf);

		build_sce_binary_run_code_name(sce_bm_data, ast->right);


	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Link)) {
		build_sce_binary_run_code_function_link(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Expr)) {

		reset_sce_virtual_register(sce_bm_data);
		size_t first_generated = sce_bm_data->sce_bmi_count;
		
		(void)build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);

		for (size_t i = first_generated; i < sce_bm_data->sce_bmi_count; ++i) {
			Sce_Binary_Machine_Instructions* instruction = sce_bm_data->sce_bmi_array + i;
			if (!append_instruction_copy(&sce_bm_data->sce_bmi_global_array,
				&sce_bm_data->sce_bmi_global_count, &sce_bm_data->sce_bmi_global_capacity,
				instruction)) {
				ir_compiler_error_debug(ir_allocation_error);

				sce_bm_data->is_error = true;
				return 0;
			}
			memset(instruction, 0, sizeof(*instruction));
		}
		sce_bm_data->sce_bmi_count = first_generated;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Ope_Function_Decl)) {
		if(sce_bm_data->using_name.global_func_decl_) return 1;
		build_sce_binary_run_code_ope_function_decl(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Decl)) {
		if(sce_bm_data->using_name.global_func_decl_) return 1;
		build_sce_binary_run_code_function_decl(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Using_Dynamic_Link)){
		for(size_t i = 0; i < sce_bm_data->d_count; ++i){
			if(u8simple_strcmp(sce_bm_data->os_dl[i].path_, ast->data.buf))return 0;
		}
		if(!safety_realloc((void**)&sce_bm_data->os_dl, sce_bm_data->d_count, &sce_bm_data->d_cap, sizeof(Sce_Dynamic_Link))){
			ir_compiler_error_debug(ir_allocation_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		sce_bm_data->os_dl[sce_bm_data->d_count++].path_ = ast->data.buf;
		ast->data.buf = NULL;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Using_User_Event)){
		
		for(size_t i = 0; i < sce_bm_data->using_name.size_; ++i){
			if(simple_strcmp(sce_bm_data->using_name.data_[i].name_, ast->data.buf)){
				
				return 0;
			}

		}
		U8_String_Buffers fn;
		size_t len_ = strlen(ast->data.buf);
		init_u8_string_buffers(&fn, len_ + 4 + 1 + sce_bm_data->ridx);
		append_cchar_u8_string_basic(&fn, sce_bm_data->rpath, (uint32_t)sce_bm_data->ridx);
		append_u8_byte_u8_string_basic(&fn, ast->data.buf, len_);
		append_cchar_u8_string_basic(&fn, ".sce", 4);
		uint8_t * file = load_files(fn.str__);
		if(!file){
			ir_compiler_error_debug(sce_file_read_error, fn.str__);
			sce_bm_data->is_error = true;
			delete_u8_string_buffers(&fn);
			return 0;
		}

		Sce_Lexer_Token_Lists using_lexer_ = start_lexer_sce(file);
		s_free(file);
		using_lexer_.token_size = using_lexer_.token_index;
		using_lexer_.token_index = 0;
		Sce_Ast_Node* block_ = NULL;
		Sce_Ast_Node* dst_ = NULL;
		Sce_Ast_Node* func_decl_ = NULL;
		Sce_Ast_Node* func_decl_tail_ = NULL;
		Sce_Ast_Node* field_expr_ = NULL;
		Sce_Ast_Node* field_expr_tail_ = NULL;
		build_sce_ast_module(&using_lexer_, &block_, &dst_, &func_decl_, &func_decl_tail_, &field_expr_, &field_expr_tail_);
		delete_lexer_sce_lists(&using_lexer_);
		delete_u8_string_buffers(&fn);
		if(!safety_realloc((void**)&sce_bm_data->using_name.data_, sce_bm_data->using_name.size_, &sce_bm_data->using_name.cap_, sizeof(Sce_Binary_Symbols_Data))){
			ir_compiler_error_debug(ir_allocation_error);
			sce_bm_data->is_error = true;
			return 0;
		}

		sce_bm_data->using_name.data_[sce_bm_data->using_name.size_++].name_ = ast->data.buf;
		if(!sce_bm_data->using_name.global_func_decl_){
			sce_bm_data->using_name.global_func_decl_ = func_decl_;
			sce_bm_data->using_name.global_func_decl_tail_ = func_decl_tail_;
		}
		else{
			sce_bm_data->using_name.global_func_decl_tail_->left = func_decl_;
			if(func_decl_tail_) sce_bm_data->using_name.global_func_decl_tail_ = func_decl_tail_;
		}
		if(!sce_bm_data->using_name.another_){
			
			sce_bm_data->using_name.another_ = dst_;
			sce_bm_data->using_name.another_tail_ = block_;
			
		}
		else{
			sce_bm_data->using_name.another_tail_->left = dst_;
			if(block_) sce_bm_data->using_name.another_tail_ = block_;
			
		}

		sce_bm_data->using_name.expr_ = field_expr_;
		sce_bm_data->using_name.expr_tail_ = field_expr_tail_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);

		sce_bm_data->is_error = true;

	}

	return 0;
}

void build_sce_binary_run_code_name(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return;

	if (is_sce_ast_type(ast, E_Sce_Ast_Name_Statement)) {
		Sce_Ast_Node* right_ = ast;
		size_t last_inst_index = SIZE_MAX;
		size_t tmp_idx = sce_bm_data->sce_bmi_count - 1;
		while (right_) {
			build_sce_binary_run_code_sections(&last_inst_index, sce_bm_data, right_->right);
			if (sce_bm_data->is_error) break;
			right_ = right_->left;
		}

		if(last_inst_index != SIZE_MAX) tmp_idx = last_inst_index;
		if (sce_bm_data->state_register_max_chain->max_registers) {
			if (last_inst_index != SIZE_MAX) {
				insert_after_current(sce_bm_data, last_inst_index,
					gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers, 0, E_SCE_BINARY_INST_ADD_STACK__));
					last_inst_index++;
			}
			else {
				chain_sce_bmi_of_create_bm(sce_bm_data,
					gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers, 0, E_SCE_BINARY_INST_ADD_STACK__));
			}
		}
		
		insert_after_current(sce_bm_data, tmp_idx, gen_sce_bmi(0, EXIT_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));

		if (!SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_START_LABEL)) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, start_label), E_SCE_BINARY_INST_LABEL__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, MAIN_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		}
		if (!SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_MAIN_LABEL)) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, main_label), E_SCE_BINARY_INST_LABEL__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, MAIN_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		}
		if (!SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_END_LABEL)) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, end_label), E_SCE_BINARY_INST_LABEL__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, NEXT_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));

		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, exit_label), E_SCE_BINARY_INST_LABEL__));
		delete_now_nest(sce_bm_data);

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;

	}
}
static void insert_call_section_stack_instruction(Sce_Create_Binary_Machine_Code_Data * bd, size_t start_idx, size_t local_stack_size_){
	if(!local_stack_size_) return;
	for(size_t i = start_idx; i < bd->sce_bmi_count; ++i){
		if (bd->sce_bmi_array[i].sce_bmr_code == E_SCE_BINARY_INST_JMP__) {
			switch (bd->sce_bmi_array[i].ope2){
				case START_LLABEL_OPE_IDX:
				case MAIN_LLABEL_OPE_IDX:
				case END_LABEL_PREFIX_SIZE:
				case EXIT_LLABEL_OPE_IDX:
				{
				Sce_Binary_Machine_Instructions bi = bd->sce_bmi_array[i];
				bd->sce_bmi_array[i] = construct_sce_bmi(local_stack_size_, 0, E_SCE_BINARY_INST_SUB_STACK__);
				insert_after_current(bd, i, 
				gen_sce_bmi(bi.ope1, bi.ope2, bi.sce_bmr_code));
				if(bd->is_error) return;
				++i;
				}
				break;
				default:;
			}
		}
	}
}

void build_sce_binary_run_code_sections(size_t* last_inst_index_, Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return;
	sce_bm_data->sv_local_label = 0;
	empty_u8_byte_u8_string_bufferr(&sce_bm_data->now_nest_name_);
	sce_bm_data->now_function_name_size_ = 0;
	sce_bm_data->local_object_id = 0;

	if (is_sce_ast_type(ast, E_Sce_Ast_Start_Section_Decl)) {

		Sce_Ast_Node* left_ = ast;
		uint32_t obj_c_ = 0;
		uint32_t tmp_ = obj_c_;
		while (left_) {
			counter_var_decl(left_->right, &obj_c_, &tmp_);
			left_ = left_->left;
		}
		obj_c_ = tmp_;
		sce_bm_data->local_object_id = obj_c_;
		left_ = ast;

		SET_SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_START_LABEL);
		
		
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, start_label), E_SCE_BINARY_INST_LABEL__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
		append_cchar_u8_string_basic(&sce_bm_data->now_nest_name_, start_label, START_LABEL_PREFIX_SIZE);
		set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);
		sce_bm_data->now_->names_ = NULL;
		sce_bm_data->now_function_name_size_ = START_LABEL_PREFIX_SIZE;
		sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);

		size_t start_index = sce_bm_data->sce_bmi_count
			? sce_bm_data->sce_bmi_count - 1 : SIZE_MAX;
		while (left_) {

			build_sce_binary_run_code_expr_statement(sce_bm_data, left_->right);

			if (sce_bm_data->is_error) return;
			left_ = left_->left;
		}
		const size_t local_stack_size = sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id;
		if (sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id) {
			bool can_track_last = last_inst_index_ && *last_inst_index_ != SIZE_MAX &&
				*last_inst_index_ > start_index && !sce_bm_data->is_error;
			insert_after_current(sce_bm_data, start_index,
				gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK__));
			if (can_track_last && !sce_bm_data->is_error) ++*last_inst_index_;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK__));
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		insert_call_section_stack_instruction(sce_bm_data, start_index, local_stack_size);
		sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, MAIN_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		delete_now_nest(sce_bm_data);

	}
	
	else if (is_sce_ast_type(ast, E_Sce_Ast_Main_Section_Decl)) {
		
		Sce_Ast_Node* left_ = ast;
		uint32_t obj_c_ = 0;
		uint32_t tmp_ = obj_c_;
		while (left_) {
			counter_var_decl(left_->right, &obj_c_, &tmp_);
			left_ = left_->left;
		}
		obj_c_ = tmp_;
		sce_bm_data->local_object_id = obj_c_;
		left_ = ast;
		SET_SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_MAIN_LABEL);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, main_label), E_SCE_BINARY_INST_LABEL__));
		append_cchar_u8_string_basic(&sce_bm_data->now_nest_name_, main_label, MAIN_LABEL_PREFIX_SIZE);
		sce_bm_data->now_function_name_size_ = MAIN_LABEL_PREFIX_SIZE;
		set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);
		sce_bm_data->now_->names_ = NULL;
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));

		sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);
		size_t start_index = sce_bm_data->sce_bmi_count
			? sce_bm_data->sce_bmi_count - 1 : SIZE_MAX;
		while (left_) {
			build_sce_binary_run_code_expr_statement(sce_bm_data, left_->right);
			if (sce_bm_data->is_error) return;

			left_ = left_->left;
		}

		if (sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id) {
			bool can_track_last = last_inst_index_ && *last_inst_index_ != SIZE_MAX &&
				*last_inst_index_ > start_index && !sce_bm_data->is_error;
			insert_after_current(sce_bm_data, start_index,
				gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK__));
			if (can_track_last && !sce_bm_data->is_error) ++*last_inst_index_;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK__));

		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));

		sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, MAIN_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		delete_now_nest(sce_bm_data);

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_End_Section_Decl)) {
		
		Sce_Ast_Node* left_ = ast;
		uint32_t obj_c_ = 0;
		uint32_t tmp_ = obj_c_;
		
		while (left_) {
			counter_var_decl(left_->right, &obj_c_, &tmp_);
			left_ = left_->left;
		}
		obj_c_ = tmp_;
		sce_bm_data->local_object_id = obj_c_;
		left_ = ast;
		SET_SCE_HAS_PHASE_LABEL(sce_bm_data, HAS_END_LABEL);

		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, end_label), E_SCE_BINARY_INST_LABEL__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));

		append_cchar_u8_string_basic(&sce_bm_data->now_nest_name_, end_label, END_LABEL_PREFIX_SIZE);
		sce_bm_data->now_function_name_size_ = END_LABEL_PREFIX_SIZE;
		set_new_nest_object_chain(sce_bm_data, CHAIN_FILED_NAMES);
		sce_bm_data->now_->names_ = NULL;

		sce_bm_data->state_register_max_chain = new_chain_max_register(sce_bm_data->state_register_max_chain);
		size_t start_index = sce_bm_data->sce_bmi_count
			? sce_bm_data->sce_bmi_count - 1 : SIZE_MAX;
		while (left_) {
			build_sce_binary_run_code_expr_statement(sce_bm_data, left_->right);
			if (sce_bm_data->is_error) return;

			left_ = left_->left;
		}

		if (sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id) {
			bool can_track_last = last_inst_index_ && *last_inst_index_ != SIZE_MAX &&
				*last_inst_index_ > start_index && !sce_bm_data->is_error;
			insert_after_current(sce_bm_data, start_index,
				gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers, 0, E_SCE_BINARY_INST_ADD_STACK__));
			if (can_track_last && !sce_bm_data->is_error) ++*last_inst_index_;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->state_register_max_chain->max_registers + sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK__));

		}
		sce_bm_data->state_register_max_chain = delete_chain_max_register(sce_bm_data->state_register_max_chain);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, NEXT_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		delete_now_nest(sce_bm_data);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Expr)) {
		reset_sce_virtual_register(sce_bm_data);
		size_t first_generated = sce_bm_data->sce_bmi_count;
		build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
		if (sce_bm_data->sce_bmi_count > first_generated) {
			*last_inst_index_ = sce_bm_data->sce_bmi_count - 1;
		}
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Link)) {
		reset_sce_virtual_register(sce_bm_data);
		size_t first_generated = sce_bm_data->sce_bmi_count;
		build_sce_binary_run_code_function_link(sce_bm_data, ast);
		if (sce_bm_data->sce_bmi_count > first_generated) {
			*last_inst_index_ = sce_bm_data->sce_bmi_count - 1;
		}
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Ope_Function_Decl)) {

		build_sce_binary_run_code_ope_function_decl(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Decl)) {
		build_sce_binary_run_code_function_decl(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);

		sce_bm_data->is_error = true;

	}
	else {

	}
}


static void set_sce_append_nest_name(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, const char * nest_name) {
	int i = snprintf((char *)sce_bm_data->sv_local_label_buf, CONST_128_BYTE, nest_name, sce_bm_data->sv_local_label);
	append_u8_byte_u8_string_basic(&sce_bm_data->now_nest_name_, sce_bm_data->sv_local_label_buf, (size_t)i);
}
static bool is_ast_call_function(Sce_Ast_Node* ast) {
	if (!ast) return false;
	return is_sce_ast_type(ast, E_Sce_Ast_Call_Function);
}
static void access_members(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) ;
static void access_arrays_member(Sce_Create_Binary_Machine_Code_Data *sce_bm_data, Sce_Ast_Node * ast);
static bool access_static_members_basic(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast);
static bool access_static_members_basic(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return false;

	if(is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)){

		access_static_members_basic(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);
	}
	
	else if(is_sce_ast_type(ast, E_Sce_Ast_Iden)){

		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain* obj_ = NULL;
		Nest_Object_Chain * nest_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		if(nest_){

			if(obj_->local_stack_id){
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, obj_->local_stack_id, E_SCE_BINARY_INST_RRMOV__));	
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	
			}
			else if(nest_->names_ && nest_ != sce_bm_data->now_){
				/**
				 * r::i = 0;
				 * globals::r::i = 0;
				 * 
				*/

				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_GENERAL_REGISTER_MAX, append_new_const_str_data(&sce_bm_data->const_sections_name, nest_->names_), E_SCE_BINARY_INST_NMOV__));
				uint32_t now_ = now_sce_virtual_register(sce_bm_data);
				if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
				now_ = now_sce_virtual_register(sce_bm_data);
				if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	
			}
			else{
				ir_compiler_error_debug(undefined_name_error, value_);
				sce_bm_data->is_error = true;
			}
			return 0;
		}

		append_unconfirmed_symbols(&sce_bm_data->e_list, value_);
		if(value_) chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_NMOV__));
		uint32_t now_ = now_sce_virtual_register(sce_bm_data);
		if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {

		if(!is_sce_ast_type(ast->left, E_Sce_Ast_Iden)){
			build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
			
			uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
			}

			reset_sce_virtual_register(sce_bm_data);
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			size_t pos_=sce_bm_data->sce_bmi_count;
			sce_bm_data->local_object_id += now_sv_register_num;
			build_sce_binary_run_code_args(sce_bm_data, ast->right);
			sce_bm_data->local_object_id -= now_sv_register_num;
			uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
				insert_after_current(
					sce_bm_data, pos_,
					gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
				);
			}

			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_NFRMOV__));
			
			if(now_sv_register_num)			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
			if(now_sv_register_num)					
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				chain_sce_bmi_value_of_create_bm(
					sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
				);
			}
			if (now_sv_register_num) {
				if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
				set_sce_virtual_register(sce_bm_data, now_sv_register_num);
			}
			else sce_bm_data->sv_registers = 0;
			uint32_t 
			now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	

			return SCE_VIRTUAL_REGISTER_RETURN;
		}
		else{
			char* value_ = (char*)ast->left->data.buf;
			
			uint32_t now_svr_num = get_now_register(*sce_bm_data);
			if (now_svr_num) {
				if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
			}
			reset_sce_virtual_register(sce_bm_data);
			size_t pos_ = sce_bm_data->sce_bmi_count;
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			sce_bm_data->local_object_id += now_svr_num;
			build_sce_binary_run_code_args(sce_bm_data, ast->right);

			sce_bm_data->local_object_id -= now_svr_num;
			uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
				insert_after_current(
					sce_bm_data, pos_,
					gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
				);
			}
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__));
			if(now_svr_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0,E_SCE_BINARY_INST_ADD_SSTACK_POINT__ ));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
			if(now_svr_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
			if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
				size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
				chain_sce_bmi_value_of_create_bm(
					sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
				);
			}
			if (now_svr_num) {
				if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
				chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
				set_sce_virtual_register(sce_bm_data, now_svr_num);
			}
			uint32_t 
			now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	
		}
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) {

		access_arrays_member(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, right_, E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);

		sce_bm_data->is_error = true;
	}
	else {
		ir_compiler_error_debug(access_member_error);
		sce_bm_data->is_error = true;
	}
	return false;
}
static void access_arrays_member(Sce_Create_Binary_Machine_Code_Data *sce_bm_data, Sce_Ast_Node * ast){
	if (!ast) return;
	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) {
		access_arrays_member(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, right_, E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {
		char* value_ = (char*)ast->left->data.buf;
		
		uint32_t now_svr_num = get_now_register(*sce_bm_data);
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}
		reset_sce_virtual_register(sce_bm_data);
		size_t pos_ = sce_bm_data->sce_bmi_count;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		sce_bm_data->local_object_id += now_svr_num;
		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		sce_bm_data->local_object_id -= now_svr_num;
		uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
			insert_after_current(
				sce_bm_data, pos_,
				gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
			);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__));

		if(now_svr_num)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0,E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
		if(now_svr_num)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			chain_sce_bmi_value_of_create_bm(
				sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
			);
		}
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_svr_num);
		}

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	else{
		ir_compiler_error_debug(access_member_error);


		sce_bm_data->is_error = true;
	}
}
static void access_members_function(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast){
	if(!ast->left){
		ir_compiler_error_debug(function_call_syntax_error);
		sce_bm_data->is_error = true;
		return;
	}
	else if (is_sce_ast_type(ast->left, E_Sce_Ast_Iden)) {
		uint32_t new_ = new_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(new_, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));
		char* value_ = (char*)ast->left->data.buf;


		uint32_t now_svr_num = get_now_register(*sce_bm_data);
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}

		reset_sce_virtual_register(sce_bm_data);
		size_t pos_ = sce_bm_data->sce_bmi_count;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		sce_bm_data->local_object_id += now_svr_num;
		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		sce_bm_data->local_object_id -= now_svr_num;
		uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(
			SCE_VIRTUAL_REGISTER_RETURN, SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id + now_svr_num, E_SCE_BINARY_INST_RRMOV__
		));

		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
			insert_after_current(
				sce_bm_data, pos_,
				gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
			);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__));

		if(now_svr_num)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0,E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
		if(now_svr_num)
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			chain_sce_bmi_value_of_create_bm(
				sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
			);
		}
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_svr_num);
		}
		delete_sce_virtual_register(sce_bm_data);
		
	}
	else if (
		is_sce_ast_type(ast->left, E_Sce_Ast_List_Array_Access) || 
		is_sce_ast_type(ast->left, E_Sce_Ast_Static_Member_Access) || 
		is_sce_ast_type(ast->left, E_Sce_Ast_Member_Acess) || 
		is_sce_ast_type(ast->left, E_Sce_Ast_Call_Function) 
		) {

		access_members(sce_bm_data, ast->left);
		
		uint32_t now_sv_register_num = get_now_register(*sce_bm_data);
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}

		reset_sce_virtual_register(sce_bm_data);
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		size_t pos_=sce_bm_data->sce_bmi_count;
		sce_bm_data->local_object_id += now_sv_register_num;
		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		sce_bm_data->local_object_id -= now_sv_register_num;
		uint32_t res_argc_ = now_sce_virtual_register(sce_bm_data);
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			res_argc_ = SCE_VIRTUAL_REGISTER_MAX + tmp_stack;
			insert_after_current(
				sce_bm_data, pos_,
				gen_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_ADD_STACK__)
			);
		}

		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_NFRMOV__));
		
		if(now_sv_register_num)			
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, res_argc_, E_SCE_BINARY_INST_INDIRECT_CALL__));
		if(now_sv_register_num)					
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sv_register_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		if(now_sce_virtual_register(sce_bm_data) > SCE_VIRTUAL_REGISTER_RETURN){
			size_t tmp_stack = now_sce_virtual_register(sce_bm_data) - (SCE_VIRTUAL_REGISTER_RETURN + sce_bm_data->local_object_id);
			chain_sce_bmi_value_of_create_bm(
				sce_bm_data, construct_sce_bmi(tmp_stack, 0, E_SCE_BINARY_INST_SUB_STACK__)
			);
		}
		if (now_sv_register_num) {
			if (now_sv_register_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_sv_register_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sv_register_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_sv_register_num);
		}
		else sce_bm_data->sv_registers = 0;
		uint32_t 
		now_ = now_sce_virtual_register(sce_bm_data);
		if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_FILED_CHECKER__));	

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	else{
		ir_compiler_error_debug(access_member_error);
		sce_bm_data->is_error = true;
		return;
	}
}
static void access_members(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return;
	if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) {
		access_members(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) {
		access_static_members_basic(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {
		access_members_function(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) {

		access_arrays_member(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, right_, E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	else {
		ir_compiler_error_debug(access_member_error);
		sce_bm_data->is_error = true;
	}
}
static void access_member_basic(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return;
	if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) {
		
		access_member_basic(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) {
		access_static_members_basic(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * get_ = NULL;
		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &get_);

		if(get_ && get_->local_stack_id) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, get_->local_stack_id, E_SCE_BINARY_INST_RRMOV__));
			return;
		}
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);
			sce_bm_data->is_error = true;
			return;
		}
		if(chain_->names_) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
		}
		else chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MOV__));
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {
		assert(false);

		
	
		
		
		
		
		char* value_ = (char*)ast->left->data.buf;
		Object_Name_Chain * label_pos_ = NULL;
		Nest_Object_Chain* chain_ = search_label_name_in_nest_label_chain(sce_bm_data, value_, &label_pos_);
		
		uint32_t now_svr_num = get_now_register(*sce_bm_data);
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_SAVE_REGISTER_STACK__));
		}
		reset_sce_virtual_register(sce_bm_data);
		sce_bm_data->local_object_id += now_svr_num;

		build_sce_binary_run_code_args(sce_bm_data, ast->right);
		sce_bm_data->local_object_id -= now_svr_num;

		if(chain_->names_){
			if(label_pos_->overload == now_sce_virtual_register(sce_bm_data)) goto Found_Label;
			label_pos_ = label_pos_->next_;
			while(chain_){
				while(label_pos_){
					if(label_pos_->overload == now_sce_virtual_register(sce_bm_data)) goto Found_Label;
					label_pos_ = label_pos_->next_;
				}
				chain_ = chain_->next_;
			}
			return;
			Found_Label:
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__));
			if(now_svr_num)
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0, E_SCE_BINARY_INST_ADD_SSTACK_POINT__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, now_sce_virtual_register(sce_bm_data), E_SCE_BINARY_INST_INDIRECT_CALL__));
			if(now_svr_num)					
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_svr_num, 0, E_SCE_BINARY_INST_SUB_SSTACK_POINT__));
		
		}
		else chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_sce_virtual_register(sce_bm_data), 0, E_SCE_BINARY_INST_CALL__));
		if (now_svr_num) {
			if (now_svr_num >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_svr_num = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(now_svr_num, sce_bm_data->local_object_id, E_SCE_BINARY_INST_LOAD_REGISTER_STACK__));
			set_sce_virtual_register(sce_bm_data, now_svr_num);
		}
		
		
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	else {
		ir_compiler_error_debug(access_member_error);

		sce_bm_data->is_error = true;

	}
}

static void build_sce_binary_run_code_condition_expr(
	Sce_Create_Binary_Machine_Code_Data* sce_bm_data,
	Sce_Ast_Node* ast,
	const char* label_prefix,
	uint32_t target_label) {
	bool is_function = is_ast_call_function(ast);
	uint32_t ope1 = build_sce_binary_run_code_basic_iden(sce_bm_data, ast);
	set_sce_append_nest_name(sce_bm_data, label_prefix);
	if (ope1 == SCE_VIRTUAL_REGISTER_CMP_RETURN && !is_function) {
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(target_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
	}
	else {
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, 0, E_SCE_BINARY_INST_TEST__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(target_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
	}
}

static void build_sce_binary_run_code_for_body(
	Sce_Create_Binary_Machine_Code_Data* sce_bm_data,
	Sce_Ast_Node* body) {
	
	
	
	

	for (Sce_Ast_Node* statement = body; statement; statement = statement->left) {
		(void)build_sce_binary_run_code_expr_statement(sce_bm_data, statement->right);
		if (sce_bm_data->is_error) break;
	}
}

static char* create_for_temporary_name(
	Sce_Create_Binary_Machine_Code_Data* sce_bm_data,
	const char* prefix,
	uint32_t id) {
	char local_name[64];
	(void)snprintf(local_name, sizeof(local_name), "__%s_%u", prefix, id);
	return new_nest_symbol_name(local_name, sce_bm_data->now_->name_);
}

uint32_t build_sce_binary_run_code_expr_statement(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	reset_sce_virtual_register(sce_bm_data);
	if (!ast) return 0;

	if (is_sce_ast_type(ast, E_Sce_Ast_Start_Call_Section)) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, START_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Main_Call_Section)) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, MAIN_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_End_Call_Section)) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, END_LABEL_PREFIX_SIZE, E_SCE_BINARY_INST_JMP__));
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Exit_Call_Section)) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, EXIT_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Expr)) {
		
		int res = build_opt_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
		if (res == -2) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, 0, E_SCE_BINARY_INST_DELETE_REGISTER__));
		}
		else if(res != -1) build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_If)) {

		uint32_t label_id = sce_bm_data->sv_local_label++;
		build_sce_binary_run_code_condition_expr(sce_bm_data, ast->left, if_label_prefix, label_id);
		Sce_Binary_Machine_Instructions inst_ = construct_sce_bmi(0, label_id, E_SCE_BINARY_INST_LLABEL__);
		//set_new_nest_object_chain(sce_bm_data, sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
		set_new_nest_object_chain(sce_bm_data, "");
		sce_bm_data->now_->names_ = NULL;
		empty_from_pos_u8_byte_u8_string_bufferr(&sce_bm_data->now_nest_name_, (uint32_t)sce_bm_data->now_function_name_size_);

		Sce_Ast_Node* block_ = ast->right;
		sce_bm_data->end_ = UINT32_MAX;
		while (block_) {

			(void)build_sce_binary_run_code_expr_statement(sce_bm_data, block_->right);
			if (sce_bm_data->is_error) break;
			block_ = block_->left;
		}
		
		sce_bm_data->sv_local_label++;
		sce_bm_data->end_ = label_id + 1;
		sce_bm_data->beg_ = UINT32_MAX;
		chain_sce_bmi_value_of_create_bm(sce_bm_data, inst_);
		
		delete_now_nest(sce_bm_data);
		return 0;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Else_If)) {

		if(sce_bm_data->end_ == UINT32_MAX){
			sce_bm_data->is_error = true;
			return 0;
		}
		
		Sce_Binary_Machine_Instructions begi = sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count - 1];
		uint32_t tmp_ = sce_bm_data->end_;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count - 1] = construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_IMOV__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_TEST__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(tmp_, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		if(sce_bm_data->beg_ != UINT32_MAX) {
			uint32_t label_id = sce_bm_data->sv_local_label++;
			sce_bm_data->sce_bmi_array[sce_bm_data->beg_].ope1 = label_id;
			begi.ope2 = label_id;
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, begi);

		build_sce_binary_run_code_condition_expr(sce_bm_data, ast->left, if_label_prefix, tmp_);
		sce_bm_data->beg_ = sce_bm_data->sce_bmi_count - 1;
		Sce_Binary_Machine_Instructions inst_ = construct_sce_bmi(0, tmp_, E_SCE_BINARY_INST_LLABEL__);
		set_new_nest_object_chain(sce_bm_data, "");

		//set_new_nest_object_chain(sce_bm_data, sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
		sce_bm_data->now_->names_ = NULL;

		empty_from_pos_u8_byte_u8_string_bufferr(&sce_bm_data->now_nest_name_, (uint32_t)sce_bm_data->now_function_name_size_);
		Sce_Ast_Node* block_ = ast->right;
		tmp_ = sce_bm_data->end_;
		sce_bm_data->end_ = UINT32_MAX;
		uint32_t beg_ = sce_bm_data->beg_;
		while (block_) {
			(void)build_sce_binary_run_code_expr_statement(sce_bm_data, block_->right);
			if (sce_bm_data->is_error) break;
			block_ = block_->left;
		}
		sce_bm_data->end_ = tmp_;
		sce_bm_data->beg_ = beg_;
		chain_sce_bmi_value_of_create_bm(sce_bm_data, inst_);

		delete_now_nest(sce_bm_data);
		return 0;

	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Else)) {

		if(sce_bm_data->end_ == UINT32_MAX){
			ir_compiler_error_debug(ir_convert_inconsistent_error);
			sce_bm_data->is_error = true;
			
			return 0;
		}
		Sce_Binary_Machine_Instructions begi = sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count - 1];
		uint32_t tmp_ = sce_bm_data->end_;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count - 1] = construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_IMOV__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_TEST__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(tmp_, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		if(sce_bm_data->beg_ != UINT32_MAX) {
			uint32_t label_id = sce_bm_data->sv_local_label++;
			sce_bm_data->sce_bmi_array[sce_bm_data->beg_].ope1 = label_id;
			begi.ope2 = label_id;
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, begi);
		set_new_nest_object_chain(sce_bm_data, "");
		//set_new_nest_object_chain(sce_bm_data, sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
		sce_bm_data->now_->names_ = NULL;
		empty_from_pos_u8_byte_u8_string_bufferr(&sce_bm_data->now_nest_name_, (uint32_t)sce_bm_data->now_function_name_size_);
		Sce_Ast_Node* block_ = ast->right;
		sce_bm_data->end_ = UINT32_MAX;
		while (block_) {
			(void)build_sce_binary_run_code_expr_statement(sce_bm_data, block_->right);
			if (sce_bm_data->is_error) {
				break;
			}
			block_ = block_->left;
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(0, tmp_, E_SCE_BINARY_INST_LLABEL__));
		sce_bm_data->end_ = UINT32_MAX;
		delete_now_nest(sce_bm_data);
		return 0;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_While)) {
		uint32_t loop_label_id = sce_bm_data->sv_local_label++;
		Sce_Binary_Machine_Instructions inst1_ = construct_sce_bmi(0, loop_label_id, E_SCE_BINARY_INST_LLABEL__);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, inst1_);
		uint32_t exit_label_id = sce_bm_data->sv_local_label++;
		build_sce_binary_run_code_condition_expr(
			sce_bm_data, ast->left, end_while_label_prefix, exit_label_id);
		Sce_Binary_Machine_Instructions inst_ = construct_sce_bmi(0, exit_label_id, E_SCE_BINARY_INST_LLABEL__);
		//set_new_nest_object_chain(sce_bm_data,
		//	sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
		set_new_nest_object_chain(sce_bm_data, "");

		sce_bm_data->now_->names_ = NULL;
		
		empty_from_pos_u8_byte_u8_string_bufferr(&sce_bm_data->now_nest_name_, (uint32_t)sce_bm_data->now_function_name_size_);
		sce_bm_data->end_ = UINT32_MAX;

		Sce_Ast_Node* block_ = ast->right;
		size_t previous_exit_label_id = sce_bm_data->exit_label_id;
		size_t previous_all_break_exit_label_id = sce_bm_data->all_break_exit_label_id;
		sce_bm_data->exit_label_id = exit_label_id;
		if (sce_bm_data->all_break_exit_label_id == SIZE_MAX)
			sce_bm_data->all_break_exit_label_id = exit_label_id;
		
		while (block_) {
			(void)build_sce_binary_run_code_expr_statement(sce_bm_data, block_->right);
			if (sce_bm_data->is_error) break;
			block_ = block_->left;
		}
		sce_bm_data->exit_label_id = previous_exit_label_id;
		sce_bm_data->all_break_exit_label_id = previous_all_break_exit_label_id;
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(1, h_, E_SCE_BINARY_INST_IMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(1, 0, E_SCE_BINARY_INST_TEST__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(loop_label_id, 0, E_SCE_BINARY_INST_JMP__));
		
		chain_sce_bmi_value_of_create_bm(sce_bm_data, inst_);
		delete_now_nest(sce_bm_data);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_For)) {
		if (!ast->right || !is_sce_ast_type(ast->right, E_Sce_Ast_For_Clause) ||
			!ast->right->right || !is_sce_ast_type(ast->right->right, E_Sce_Ast_For_Body)) {
			ir_compiler_error_debug(for_syntax_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		set_new_nest_object_chain(sce_bm_data,
			(char *)sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
				
		sce_bm_data->now_->names_ = NULL;
		empty_from_pos_u8_byte_u8_string_bufferr(
			&sce_bm_data->now_nest_name_,
			(uint32_t)sce_bm_data->now_function_name_size_);
		
		if (ast->left) {
			reset_sce_virtual_register(sce_bm_data);
			(void)build_sce_binary_run_code_expr_ope(sce_bm_data, ast->left);
			if (sce_bm_data->is_error) return 0;
		}

		uint32_t loop_label = sce_bm_data->sv_local_label++;
		uint32_t exit_label_id = sce_bm_data->sv_local_label++;
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(0, loop_label, E_SCE_BINARY_INST_LLABEL__));
		if (ast->right->left)
			build_sce_binary_run_code_condition_expr(
				sce_bm_data, ast->right->left, end_while_label_prefix, exit_label_id);

		size_t previous_exit_label_id = sce_bm_data->exit_label_id;
		size_t previous_all_break_exit_label_id = sce_bm_data->all_break_exit_label_id;
		sce_bm_data->exit_label_id = exit_label_id;
		if (sce_bm_data->all_break_exit_label_id == SIZE_MAX)
			sce_bm_data->all_break_exit_label_id = exit_label_id;
		
		
		
		
		
		
		build_sce_binary_run_code_for_body(sce_bm_data, ast->right->right->right);
		sce_bm_data->exit_label_id = previous_exit_label_id;
		sce_bm_data->all_break_exit_label_id = previous_all_break_exit_label_id;
		if (sce_bm_data->is_error) return 0;

		if (ast->right->right->left) {
			reset_sce_virtual_register(sce_bm_data);
			(void)build_sce_binary_run_code_expr_ope(sce_bm_data, ast->right->right->left);
			if (sce_bm_data->is_error) return 0;
		}
		delete_now_nest(sce_bm_data);

		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				h_,
				E_SCE_BINARY_INST_IMOV__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				1,
				E_SCE_BINARY_INST_TEST__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,

			gen_sce_bmi(loop_label, 0, E_SCE_BINARY_INST_JMP__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(0, exit_label_id, E_SCE_BINARY_INST_LLABEL__));
		return 0;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_For_In)) {
		
		if (!ast->left || !is_sce_ast_type(ast->left, E_Sce_Ast_Var_Decl) ||
			!ast->right || !is_sce_ast_type(ast->right, E_Sce_Ast_For_Body)) {
			ir_compiler_error_debug(for_in_syntax_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		set_new_nest_object_chain(sce_bm_data,
		(char *)sce_bm_data->now_nest_name_.str__ + sce_bm_data->now_function_name_size_);
		sce_bm_data->now_->names_ = NULL;
		empty_from_pos_u8_byte_u8_string_bufferr(
		&sce_bm_data->now_nest_name_,
		(uint32_t)sce_bm_data->now_function_name_size_);
		const uint32_t temporary_id = sce_bm_data->sv_local_label++;
		char* array_name = create_for_temporary_name(sce_bm_data, "for_array", temporary_id);
		char* index_name = create_for_temporary_name(sce_bm_data, "for_index", temporary_id);
		if (!array_name || !index_name) {
			s_free(array_name);
			s_free(index_name);
			ir_compiler_error_debug(ir_allocation_error);

			sce_bm_data->is_error = true;
			return 0;
		}
		reset_sce_virtual_register(sce_bm_data);
		if(!sce_bm_data->local_object_id){
			s_free(array_name);
			s_free(index_name);
			ir_compiler_error_debug(ir_convert_inconsistent_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		sce_bm_data->is_error = set_new_object_name(sce_bm_data, array_name);
		if(sce_bm_data->is_error){
			ir_compiler_error_debug(already_name_value_error, array_name);
			s_free(array_name);
			s_free(index_name);
			return 0;
		}
		const uint32_t array_local_id = sce_bm_data->now_->object_->local_stack_id;
		sce_bm_data->is_error = set_new_object_name(sce_bm_data, index_name);
		if(sce_bm_data->is_error){
			ir_compiler_error_debug(already_name_value_error, index_name);
			s_free(array_name);
			s_free(index_name);
			return 0;
		}
		const uint32_t array_index_id = sce_bm_data->now_->object_->local_stack_id;
		const uint32_t array_iterator_id = build_sce_binary_run_code_basic_symbol_iden_and_decl(sce_bm_data, ast->left);
		if (sce_bm_data->is_error) {
			s_free(array_name);
			s_free(index_name);
			return 0;
		}
		uint32_t collection = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right->left);
/***
 * {	
 * 		opt ver
 * 		user define 
 * 		iterator_beg  it, array
 * 		iterator_end  it, array -> R128
 * 		not user define
 * 		iterator_get [SP+1], it, array
 * 		not user define
 * 		iterator_add it
 * 		not opt ver???
 * 		it = array.iterator();
 * 		it.end(); -> R128
 * 		[SP + 1] = it.next(); -> get and advance
 * 		
 * 
 * }
 * ITER = T.ITER();
 * u = T.NEXT();
 * 
 * FOR-IN
 * T
 * 
 * 
 * u = T.NEXT();
*/
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(array_local_id, collection, E_SCE_BINARY_INST_RMOV__));
		//uint32_t zero = new_sce_virtual_register(sce_bm_data);
		//uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(zero, cd_v_, E_SCE_BINARY_INST_IMOV__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_index_id, zero, E_SCE_BINARY_INST_RMOV__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(array_index_id, array_local_id, E_SCE_BINARY_INST_ACCESS_ITER_START__));
		/***
		 * ARRAY = COLLECTION
		 * ARRAY INDEX = 0
		 * ARRAY[ARRAY INDEX++]
		 * 
		*/
		if (sce_bm_data->is_error) {
			s_free(array_name);
			s_free(index_name);
			return 0;
		}
		uint32_t loop_label = sce_bm_data->sv_local_label++;
		uint32_t exit_label_id = sce_bm_data->sv_local_label++;
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(0, loop_label, E_SCE_BINARY_INST_LLABEL__));
		reset_sce_virtual_register(sce_bm_data);
		//uint32_t array_size = new_sce_virtual_register(sce_bm_data);
		/**
		 * ARRAY_SIZE = ARRAY.SIZE();
		 * CUREENT INDEX = 0;
		*/
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_size, array_local_id, E_SCE_BINARY_INST_ARRAY_SIZE__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_index_id, array_size, E_SCE_BINARY_INST_LS__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(/*IT*/array_index_id, /*ARRAY*/array_local_id, E_SCE_BINARY_INST_ACCESS_ITER_END__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(exit_label_id, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		size_t previous_exit_label_id = sce_bm_data->exit_label_id;
		size_t previous_all_break_exit_label_id = sce_bm_data->all_break_exit_label_id;
		sce_bm_data->exit_label_id = exit_label_id;
		if (sce_bm_data->all_break_exit_label_id == SIZE_MAX)
			sce_bm_data->all_break_exit_label_id = exit_label_id;
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_iterator_id, array_local_id, E_SCE_BINARY_INST_RRMOV__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_iterator_id, array_index_id, E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(array_index_id, array_local_id, E_SCE_BINARY_INST_ACCESS_ITER_NXT_));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(array_iterator_id, SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RRMOV__));

		build_sce_binary_run_code_for_body(sce_bm_data, ast->right->right);
		sce_bm_data->exit_label_id = previous_exit_label_id;
		sce_bm_data->all_break_exit_label_id = previous_all_break_exit_label_id;
		if (sce_bm_data->is_error) {
			s_free(array_name);
			s_free(index_name);
			return 0;
		}
		reset_sce_virtual_register(sce_bm_data);
		uint32_t increment = new_sce_virtual_register(sce_bm_data);
		//cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_one___, sizeof(int64_t));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(increment, cd_v_, E_SCE_BINARY_INST_IMOV__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_index_id, increment, E_SCE_BINARY_INST_ADD__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(array_index_id, 0, E_SCE_BINARY_INST_INC__));
		uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(increment, cd_v_, E_SCE_BINARY_INST_IMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, increment, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(increment, 0, E_SCE_BINARY_INST_TEST__));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(loop_label, 0, E_SCE_BINARY_INST_JMP__));
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(0, exit_label_id, E_SCE_BINARY_INST_LLABEL__));
		delete_now_nest(sce_bm_data);
		s_free(array_name);
		s_free(index_name);
		return 0;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Switch)) {
		typedef struct Sce_Switch_Case_Label {
			Sce_Ast_Node* switch_case;
			uint32_t label;
		} Sce_Switch_Case_Label;

		size_t case_count = 0;
		for (Sce_Ast_Node* item = ast->right; item; item = item->left)
			case_count++;

		Sce_Switch_Case_Label* cases = case_count
			? smart_calloc(Sce_Switch_Case_Label, case_count)
			: NULL;
		if (case_count && !cases) {
			ir_compiler_error_debug(ir_allocation_error);

			sce_bm_data->is_error = true;
			return 0;
		}

		uint32_t temporary_id = sce_bm_data->sv_local_label++;
		uint32_t exit_label_id = sce_bm_data->sv_local_label++;
		char* switch_value_name = create_for_temporary_name(
			sce_bm_data, "%switch_value", temporary_id);
		if (!switch_value_name) {
			s_free(cases);
			ir_compiler_error_debug(ir_allocation_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		if(!sce_bm_data->local_object_id){
			ir_compiler_error_debug(ir_convert_inconsistent_error);
			sce_bm_data->is_error = true;
			return 0;
		}
		sce_bm_data->is_error = set_new_object_name(sce_bm_data, switch_value_name);
		if(sce_bm_data->is_error){
			ir_compiler_error_debug(already_name_value_error, switch_value_name);
			return 0;
		}
		const uint32_t switch_value_local = sce_bm_data->now_->object_->local_stack_id;
		reset_sce_virtual_register(sce_bm_data);
		uint32_t switch_value = build_sce_binary_run_code_basic_iden(
			sce_bm_data, ast->left);
		//uint32_t switch_value_reference = new_sce_virtual_register(sce_bm_data);
		//chain_sce_bmi_of_create_bm(sce_bm_data,
			//gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, switch_value_name), E_SCE_BINARY_INST_ALLOC__));
		//chain_sce_bmi_of_create_bm(sce_bm_data,	gen_sce_bmi(switch_value_reference, switch_value_local, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(switch_value_local, switch_value, E_SCE_BINARY_INST_RMOV__));
		if (sce_bm_data->is_error) {
			s_free(switch_value_name);

			s_free(cases);
			return 0;
		}
		size_t case_index = 0;
		uint32_t default_label = exit_label_id;
		for (Sce_Ast_Node* item = ast->right; item; item = item->left, case_index++) {
			Sce_Ast_Node* switch_case = item->right;
			if (!switch_case) {
				ir_compiler_error_debug(switch_syntax_error);
				sce_bm_data->is_error = true;
				s_free(cases);
				return 0;
			}
			cases[case_index].switch_case = switch_case;
			cases[case_index].label = sce_bm_data->sv_local_label++;
			if (is_sce_ast_type(switch_case, E_Sce_Ast_Switch_Default)) {
				default_label = cases[case_index].label;
				continue;
			}
			if (is_sce_ast_type(switch_case, E_Sce_Ast_Error)) {
				ir_compiler_error_debug(switch_case->data.buf);
				sce_bm_data->is_error = true;
				s_free(switch_value_name);
				s_free(cases);
				return 0;
			}
			if (!is_sce_ast_type(switch_case, E_Sce_Ast_Switch_Case)) {
				ir_compiler_error_debug(switch_case_syntax_error);
				sce_bm_data->is_error = true;
				s_free(switch_value_name);

				s_free(cases);
				return 0;
			}

			for (Sce_Ast_Node* value_item = switch_case->left;
				value_item; value_item = value_item->left) {
				if (!is_sce_ast_type(value_item, E_Sce_Ast_Switch_Case_Value) ||
					!value_item->right) {
					sce_bm_data->is_error = true;
					s_free(switch_value_name);
					s_free(cases);
					return 0;
				}
				uint32_t next_value_label = sce_bm_data->sv_local_label++;
				reset_sce_virtual_register(sce_bm_data);
				uint32_t selector_register = new_sce_virtual_register(sce_bm_data);
				//char* selector_name = create_for_temporary_name(
				//	sce_bm_data, "%switch_value", temporary_id);
				
				//if (!selector_name) {
				//	ir_compiler_error_debug(ir_allocation_error);
				//
				//	sce_bm_data->is_error = true;
				//	s_free(cases);
				//	return 0;
				//}
				chain_sce_bmi_of_create_bm(sce_bm_data,	gen_sce_bmi(selector_register, switch_value_local, E_SCE_BINARY_INST_RRMOV__));
				//s_free(selector_name);

				uint32_t case_value_register = build_sce_binary_run_code_basic_iden(
					sce_bm_data, value_item->right);
				chain_sce_bmi_of_create_bm(sce_bm_data,
					gen_sce_bmi(selector_register, case_value_register, E_SCE_BINARY_INST_EQ__));
				chain_sce_bmi_of_create_bm(sce_bm_data,
					gen_sce_bmi(next_value_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
				bool is_ = false;
				uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));

				chain_sce_bmi_of_create_bm(sce_bm_data,
					gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
				chain_sce_bmi_of_create_bm(sce_bm_data,
					gen_sce_bmi(cases[case_index].label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
				chain_sce_bmi_value_of_create_bm(sce_bm_data,
					construct_sce_bmi(0, next_value_label, E_SCE_BINARY_INST_LLABEL__));
				if (sce_bm_data->is_error) {
					s_free(cases);
					s_free(switch_value_name);
					return 0;
				}
			}
		}
		bool is_ = false;
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));

		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(default_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));

		size_t previous_exit_label_id = sce_bm_data->exit_label_id;
		size_t previous_all_break_exit_label_id = sce_bm_data->all_break_exit_label_id;
		sce_bm_data->exit_label_id = exit_label_id;
		for (size_t i = 0; i < case_count; i++) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data,
				construct_sce_bmi(0, cases[i].label, E_SCE_BINARY_INST_LLABEL__));
			build_sce_binary_run_code_for_body(sce_bm_data, cases[i].switch_case->right);
			if (sce_bm_data->is_error) break;
		}
		sce_bm_data->exit_label_id = previous_exit_label_id;
		sce_bm_data->all_break_exit_label_id = previous_all_break_exit_label_id;
		chain_sce_bmi_value_of_create_bm(sce_bm_data,
			construct_sce_bmi(0, exit_label_id, E_SCE_BINARY_INST_LLABEL__));
		s_free(cases);
		s_free(switch_value_name);
		return 0;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_All_Break)) {
		if (sce_bm_data->all_break_exit_label_id == SIZE_MAX) {
			ir_compiler_error_debug("error: abreak statement is only valid inside a loop.\n");
			sce_bm_data->is_error = true;
			return 0;
		}
		uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				cd_v_,
				E_SCE_BINARY_INST_IMOV__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				1,
				E_SCE_BINARY_INST_TEST__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi((uint32_t)sce_bm_data->all_break_exit_label_id,
				NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		return 0;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Switch_Break)) {
		if (sce_bm_data->exit_label_id == SIZE_MAX) {
			ir_compiler_error_debug("error: break statement is only valid inside a loop.\n");
			sce_bm_data->is_error = true;
			return 0;
		}
		uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				cd_v_,
				E_SCE_BINARY_INST_IMOV__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi(
				SCE_VIRTUAL_REGISTER_RETURN,
				1,
				E_SCE_BINARY_INST_TEST__
			));
		
		chain_sce_bmi_of_create_bm(sce_bm_data,
			gen_sce_bmi((uint32_t)sce_bm_data->exit_label_id,
				NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		return 0;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Return)) {
		uint32_t ope1 = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		if(ope1 != SCE_VIRTUAL_REGISTER_RETURN)
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN, ope1, E_SCE_BINARY_INST_OMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, 0, E_SCE_BINARY_INST_RET__));
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {

		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	sce_bm_data->end_ = UINT32_MAX;
	return 0;
}

void build_sce_binary_run_code_args(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return;
	
	
	if (is_sce_ast_type(ast, E_Sce_Ast_Args)) {
		
		(void)build_sce_binary_run_code_args(sce_bm_data, ast->left);
		uint32_t value_register = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (value_register == SCE_VIRTUAL_REGISTER_RETURN) {
			chain_sce_bmi_of_create_bm(
				sce_bm_data,
				gen_sce_bmi(now_sce_virtual_register(sce_bm_data), value_register, E_SCE_BINARY_INST_RRMOV__)
			);
		}
		if(svr_range_checker(value_register, *sce_bm_data)){
			chain_sce_bmi_of_create_bm(
				sce_bm_data,
				gen_sce_bmi(new_sce_virtual_register(sce_bm_data), value_register, E_SCE_BINARY_INST_RRMOV__)
			);
		}
		return;
	}
	uint32_t value_register = build_sce_binary_run_code_basic_iden(sce_bm_data, ast);
	if (value_register == SCE_VIRTUAL_REGISTER_RETURN) {
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(now_sce_virtual_register(sce_bm_data), value_register, E_SCE_BINARY_INST_RRMOV__)
		);
	}
	if(svr_range_checker(value_register, *sce_bm_data)){
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(new_sce_virtual_register(sce_bm_data), value_register, E_SCE_BINARY_INST_RRMOV__)
		);
	}
}
static uint32_t build_sce_binary_run_code_conditional_value(
	Sce_Create_Binary_Machine_Code_Data* sce_bm_data,
	Sce_Ast_Node* ast) {
	if (ast && is_sce_ast_type(ast, E_Sce_Ast_Pare))
		return build_sce_binary_run_code_conditional_value(sce_bm_data, ast->right);
	if (ast && is_sce_ast_type(ast, E_Sce_Ast_Expr_Comma)) {
		(void)build_sce_binary_run_code_conditional_value(sce_bm_data, ast->left);
		return build_sce_binary_run_code_conditional_value(sce_bm_data, ast->right);
	}
	return build_sce_binary_run_code_basic_iden(sce_bm_data, ast);
}

static void build_sce_binary_run_code_logical_test(
	Sce_Create_Binary_Machine_Code_Data* sce_bm_data,
	Sce_Ast_Node* ast) {
	uint32_t value = build_sce_binary_run_code_basic_iden(sce_bm_data, ast);
	if (value != SCE_VIRTUAL_REGISTER_CMP_RETURN)
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(value, 0, E_SCE_BINARY_INST_TEST__));
}











uint32_t build_sce_binary_run_code_expr_ope(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast)return 0;

	if (is_sce_ast_type(ast, E_Sce_Ast_Logical_And)) {
		uint32_t false_label = sce_bm_data->sv_local_label++;
		uint32_t done_label = sce_bm_data->sv_local_label++;

		build_sce_binary_run_code_logical_test(sce_bm_data, ast->left);
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(false_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		build_sce_binary_run_code_logical_test(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(false_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		bool is_ = true;
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(done_label, 0, E_SCE_BINARY_INST_JMP__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(0, false_label, E_SCE_BINARY_INST_LLABEL__));
		is_ = false;
		h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(0, done_label, E_SCE_BINARY_INST_LLABEL__));
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Logical_Or)) {
		uint32_t true_label = sce_bm_data->sv_local_label++;
		uint32_t done_label = sce_bm_data->sv_local_label++;

		build_sce_binary_run_code_logical_test(sce_bm_data, ast->left);
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, SCE_VIRTUAL_REGISTER_CMP_RETURN, E_SCE_BINARY_INST_NOTL__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(true_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));

		build_sce_binary_run_code_logical_test(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, SCE_VIRTUAL_REGISTER_CMP_RETURN, E_SCE_BINARY_INST_NOTL__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(true_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		bool is_ = false;
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(done_label, 0, E_SCE_BINARY_INST_JMP__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(0, true_label, E_SCE_BINARY_INST_LLABEL__));
		is_ = false;
		h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(0, done_label, E_SCE_BINARY_INST_LLABEL__));
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Value_Select)) {
		uint32_t candidate_count = 0;
		for (Sce_Ast_Node* item = ast->right; item; item = item->left)
			candidate_count++;

		uint32_t selector = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t index_register = new_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(index_register, selector, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(index_register, candidate_count, E_SCE_BINARY_INST_SLT_IDX__));

		uint32_t result_register = new_sce_virtual_register(sce_bm_data);
		uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_zero___, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(result_register, cd_v_, E_SCE_BINARY_INST_IMOV__));
		uint32_t candidate_index_register = new_sce_virtual_register(sce_bm_data);
		uint32_t done_label = sce_bm_data->sv_local_label++;

		int64_t candidate_index = 1;
		for (Sce_Ast_Node* item = ast->right; item; item = item->left, candidate_index++) {
			uint32_t miss_label = sce_bm_data->sv_local_label++;
			cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &candidate_index, sizeof(int64_t));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(candidate_index_register, cd_v_, E_SCE_BINARY_INST_IMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(index_register, candidate_index_register, E_SCE_BINARY_INST_EQ__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(miss_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
			bool is_ = false;
			uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
			uint32_t value_register = build_sce_binary_run_code_basic_iden(sce_bm_data, item->right);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(result_register, value_register, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, h_, E_SCE_BINARY_INST_BMOV__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(done_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, miss_label, E_SCE_BINARY_INST_LLABEL__));
		}

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, done_label, E_SCE_BINARY_INST_LLABEL__));
		return result_register;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Conditional)) {
		if (!ast->right || !is_sce_ast_type(ast->right, E_Sce_Ast_Conditional_Arms)) {
			ir_compiler_error_debug(ternary_expression_syntax_error);

			sce_bm_data->is_error = true;
			return 0;
		}

		uint32_t condition = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t result_register = new_sce_virtual_register(sce_bm_data);
		uint32_t false_label = sce_bm_data->sv_local_label++;
		uint32_t done_label = sce_bm_data->sv_local_label++;

		if (condition == SCE_VIRTUAL_REGISTER_CMP_RETURN) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(false_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		}
		else {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(condition, 0, E_SCE_BINARY_INST_TEST__));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(false_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		}

		uint32_t value_register = build_sce_binary_run_code_conditional_value(sce_bm_data, ast->right->left);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(result_register, value_register, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(done_label, NORMAL_LLABEL_OPE_IDX, E_SCE_BINARY_INST_JMP__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, false_label, E_SCE_BINARY_INST_LLABEL__));

		value_register = build_sce_binary_run_code_conditional_value(sce_bm_data, ast->right->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(result_register, value_register, E_SCE_BINARY_INST_RRMOV__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, done_label, E_SCE_BINARY_INST_LLABEL__));
		return result_register;
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_Call_Function)) {
		
		

		
		
		
		
		return build_sce_binary_run_code_call_function(sce_bm_data, ast);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) {
		access_static_members_basic(sce_bm_data, ast->left);

		access_members(sce_bm_data, ast->right);

		(void)new_sce_virtual_register(sce_bm_data);
		return SCE_VIRTUAL_REGISTER_RETURN;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) {
		
		access_member_basic(sce_bm_data, ast->left);
		access_members(sce_bm_data, ast->right);
		(void)new_sce_virtual_register(sce_bm_data);
		return SCE_VIRTUAL_REGISTER_RETURN;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Stack_Value)) {
		Sce_Ast_Node* left_ = ast;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		while (left_) {
			build_sce_binary_run_code_const_basic_iden(sce_bm_data, left_->right);
			left_ = left_->left;
		}
		
		uint32_t ope2 = now_sce_virtual_register(sce_bm_data);
		if(sce_bm_data->local_object_id)					
		
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK_POINT__));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, ope2, E_SCE_BINARY_INST_STKMOV__));
		if(sce_bm_data->local_object_id)					
		
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK_POINT__));

		return ope1;
	}
		
	if (is_sce_ast_type(ast, E_Sce_Ast_Stack_Pop)) {
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		if(svr_range_checker(left_, *sce_bm_data)){
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = ope1;
		}
		new_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, 0, E_SCE_BINARY_INST_STKR__));
		
		delete_sce_virtual_registers(sce_bm_data, 1);
		return left_;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) {
		uint32_t left_ = build_sce_binary_run_code_basic_array_symbol_iden(sce_bm_data, ast->left);
		if(svr_range_checker(left_, *sce_bm_data)){
			uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = ope1;
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;
		delete_sce_virtual_registers(sce_bm_data, 1);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Value)) {
		Sce_Ast_Node* left_ = ast;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		while (left_) {
			build_sce_binary_run_code_const_basic_iden(sce_bm_data, left_->right);
			left_ = left_->left;
		}
		uint32_t ope2 = now_sce_virtual_register(sce_bm_data);
		if(sce_bm_data->local_object_id)
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_ADD_STACK_POINT__));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, ope2, E_SCE_BINARY_INST_AMOV__));
		if(sce_bm_data->local_object_id)					
		
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->local_object_id, 0, E_SCE_BINARY_INST_SUB_STACK_POINT__));
		
		return ope1;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Pare)) {

		return build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Equal)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_EQ__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
		delete_sce_virtual_registers(sce_bm_data, 1);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Not_Equal)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_NEQ__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
		delete_sce_virtual_registers(sce_bm_data, 1);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Less_Equal)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_LSEQ__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Grater_Equal)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_GTEQ__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Less)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_LS__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
		
		delete_sce_virtual_registers(sce_bm_data, 1);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Grater)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->left);
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_GT__));
		//delete_sce_local_test_virtual_registers(sce_bm_data, left_);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;
		
		delete_sce_virtual_registers(sce_bm_data, 1);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Var_Decl)) {
		
		char* value_ = (char*)ast->data.buf;
		sce_bm_data->is_error = set_new_object_name(sce_bm_data, value_);
		if (sce_bm_data->is_error) {
			ir_compiler_error_debug(already_name_value_error, value_);
			sce_bm_data->is_error = true;

			return 0;
		}
		if(!sce_bm_data->now_->object_->local_stack_id) chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0,  append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ALLOC__));

		sce_bm_data->is_error = false;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Assigment)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden_and_decl(sce_bm_data, ast->left);
		if (sce_bm_data->is_error) return 0;
		Sce_Binary_Machine_Instructions bi_ = {0};
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right); 
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_RMOV__));
		if (sce_bm_data->is_error) return 0;
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Add_Assigment)) {
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		Sce_Binary_Machine_Instructions bi_ = { 0 };
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				left_ = bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return 0;
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_ADD__));

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Sub_Assigment)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		Sce_Binary_Machine_Instructions bi_ = { 0 };
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return 0;
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_SUB__));

		//delete_sce_virtual_registers(sce_bm_data, 1);
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Mul_Assigment)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		Sce_Binary_Machine_Instructions bi_ = { 0};
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return 0;
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_MUL__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Div_Assigment)) {
		
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		Sce_Binary_Machine_Instructions bi_ = { 0 };
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return 0;
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_DIV__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Mod_Assigment)) {
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		Sce_Binary_Machine_Instructions bi_ = { 0 };
		int is_access_memory_ = 0;
		if(sce_bm_data->sce_bmi_array[sce_bm_data->sce_bmi_count- 1].sce_bmr_code == E_SCE_BINARY_INST_ACCESS_ARRAY_MEMORY__){
			bi_ = sce_bm_data->sce_bmi_array[--sce_bm_data->sce_bmi_count];
			is_access_memory_ = 1;
			if(bi_.ope2 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			else if(!(svr_range_checker(bi_.ope2, *sce_bm_data))) {
				new_sce_virtual_register(sce_bm_data);
				bi_.ope2 = now_sce_virtual_register(sce_bm_data);
			}
			if(bi_.ope1 == SCE_VIRTUAL_REGISTER_RETURN) {
				new_sce_virtual_register(sce_bm_data);
				chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), SCE_VIRTUAL_REGISTER_RETURN, E_SCE_BINARY_INST_RMOV__));
				bi_.ope1 = now_sce_virtual_register(sce_bm_data);
			}
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		if (sce_bm_data->is_error) return 0;
		if(is_access_memory_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, bi_);
			delete_sce_local_test_virtual_registers(sce_bm_data, bi_.ope2);
		}
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_MOD__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Left_Shift)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_SHL__));
		if (sce_bm_data->is_error) return 0;

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

		//delete_sce_virtual_register(sce_bm_data);


	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Right_Shift)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_SHR__));
		if (sce_bm_data->is_error) return 0;

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

		delete_sce_virtual_register(sce_bm_data);


		}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Bit_And)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_AND__));
		if (sce_bm_data->is_error) return 0;
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

		delete_sce_virtual_register(sce_bm_data);


	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Bit_Or)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_OR__));
		if (sce_bm_data->is_error) return 0;

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

		delete_sce_virtual_register(sce_bm_data);

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Bit_Xor)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_XOR__));
		if (sce_bm_data->is_error) return 0;
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;
		delete_sce_virtual_register(sce_bm_data);

	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Bit_Not)) {
		uint32_t operand = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(operand, operand, E_SCE_BINARY_INST_NOT__));
		return operand;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Bit_Not_Logic)) {
		uint32_t operand = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(
			sce_bm_data,
			gen_sce_bmi(SCE_VIRTUAL_REGISTER_CMP_RETURN, operand, E_SCE_BINARY_INST_NOTL__)
		);
		return SCE_VIRTUAL_REGISTER_CMP_RETURN;

	}
	else if(is_sce_ast_type(ast, E_Sce_Ast_Post_Increment)){
		
		//i++;
		//
		uint32_t ope1 = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->left);
		if(!ope1)ope1 = new_sce_virtual_register(sce_bm_data);
		//uint32_t ope2 = new_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, left_, E_SCE_BINARY_INST_RMRMOV__));
		//uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_one___, sizeof(int64_t));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope2, cd_v_, E_SCE_BINARY_INST_IMOV__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, ope2, E_SCE_BINARY_INST_ADD__));
		//delete_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(left_, now_sce_virtual_register(sce_bm_data), E_SCE_BINARY_INST_INC__));
		
		delete_sce_local_test_virtual_registers(sce_bm_data, left_);


		return ope1;
		delete_sce_virtual_register(sce_bm_data);
		delete_sce_virtual_register(sce_bm_data);
		
	}
	else if(is_sce_ast_type(ast, E_Sce_Ast_Pre_Increment)){
		uint32_t left_ = build_sce_binary_run_code_basic_symbol_iden(sce_bm_data, ast->right);
		//uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		//uint32_t cd_v_ = append_new_const_data(&sce_bm_data->const_sections_name, &ir_cd_one___, sizeof(int64_t));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(left_, now_sce_virtual_register(sce_bm_data), E_SCE_BINARY_INST_INC__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, cd_v_, E_SCE_BINARY_INST_IMOV__));
		//chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, ope1, E_SCE_BINARY_INST_ADD__));
		//delete_sce_virtual_register(sce_bm_data);
		return left_;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Add)) {
		/**
		 * 
		 * 
		 * 
		*/
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		if(!left_){
			left_ = new_sce_virtual_register(sce_bm_data);
			bool is_ = false;
			uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, h_, E_SCE_BINARY_INST_BMOV__));
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_ADD__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Sub)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);
		if(!left_){
			bool is_ = false;
			uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, &is_, sizeof(bool));
			left_ = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, h_, E_SCE_BINARY_INST_BMOV__));
			
		}
		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_SUB__));

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

		//delete_sce_virtual_register(sce_bm_data);

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Mul)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_MUL__));
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Div)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_DIV__));

		
		delete_sce_local_test_virtual_registers(sce_bm_data, right_);

		return left_;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Mod)) {
		uint32_t left_ = build_sce_binary_run_code_basic_const_iden(sce_bm_data, ast->left);

		uint32_t right_ = build_sce_binary_run_code_basic_iden(sce_bm_data, ast->right);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(left_, right_, E_SCE_BINARY_INST_MOD__));

		delete_sce_local_test_virtual_registers(sce_bm_data, right_);
		return left_;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	return sce_bm_data->sv_registers;
}
uint32_t build_sce_binary_run_code_function_value_basic(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if(!ast){
		ir_compiler_error_debug(build_ast_error);
		sce_bm_data->is_error = true;
		return 0;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(SCE_VIRTUAL_REGISTER_RETURN,  append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_FFMOV__));
		return SCE_VIRTUAL_REGISTER_RETURN;
	}
	else{
		ir_compiler_error_debug(function_literal_error);
		sce_bm_data->is_error = true;
	}
	return 0;
}
uint32_t build_sce_binary_run_code_name_value(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if(!ast){
		ir_compiler_error_debug(build_ast_error);
		sce_bm_data->is_error = true;
		return 0;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		uint32_t ope1_ = new_sce_virtual_register(sce_bm_data);
		append_unconfirmed_symbols(&sce_bm_data->e_list, ast->data.buf);

		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1_, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_NMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
	}
	else ir_compiler_error_debug(name_literal_error);
	sce_bm_data->is_error = true;
	return 0;
}

uint32_t build_sce_binary_run_code_function_value(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if(!ast){
		return 0;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) {
		access_static_members_basic(sce_bm_data, ast->left);
		return build_sce_binary_run_code_function_value_basic(sce_bm_data, ast->right);

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) {
		
		access_member_basic(sce_bm_data, ast->left);

		return build_sce_binary_run_code_function_value_basic(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		
		Object_Name_Chain * obj_;
		Nest_Object_Chain* chain_ = search_label_name_in_nest_label_chain(sce_bm_data, value_, &obj_);
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);
			sce_bm_data->is_error = true;
			return 0;
		}
		if(chain_->names_ && chain_ != sce_bm_data->now_){
			/**
			 * 
			*/
			uint32_t ope1_ = new_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1_, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), ope1_, E_SCE_BINARY_INST_FILED_CHECKER__));	
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1_, append_new_const_str_data(&sce_bm_data->const_sections_name, ast->data.buf), E_SCE_BINARY_INST_FFMOV__));
		}
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
		sce_bm_data->is_error = true;
	}
	
	return 0;
}
#define is_global_field_symbol(chain____) (chain____).names_

uint32_t build_sce_binary_run_code_basic_array_symbol_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;

	if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * obj_;
		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);

			sce_bm_data->is_error = true;
			return 0;
		}
		if(obj_->local_stack_id) return obj_->local_stack_id;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		
		if(is_global_field_symbol(*chain_) && chain_ != sce_bm_data->now_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	

			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));	
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MOV__));
		
		return ope1;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	if (is_sce_ast_type(ast, E_Sce_Ast_Stack_Pop))  return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);
			sce_bm_data->is_error = true;
		}
		return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);
			sce_bm_data->is_error = true;
		}
		return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	}
	if(is_sce_ast_type(ast, E_Sce_Ast_Call_Function)){
		uint32_t i = build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
		return i;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
	}
	else ir_compiler_error_debug(left_hand_value_error);

	sce_bm_data->is_error = true;

	return 0;
}

uint32_t build_sce_binary_run_code_basic_symbol_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;
	if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * obj_;
		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);

			sce_bm_data->is_error = true;
			return 0;
		}
		if(obj_->local_stack_id) return obj_->local_stack_id;
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		
		if(is_global_field_symbol(*chain_) && chain_ != sce_bm_data->now_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1,  append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	

			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1,  append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));	
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1,  append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MOV__));
		
		return ope1;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	//if (is_sce_ast_type(ast, E_Sce_Ast_Stack_Pop))  return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);
			sce_bm_data->is_error = true;
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), build_sce_binary_run_code_expr_ope(sce_bm_data, ast), E_SCE_BINARY_INST_RRMOV__));
		return now_sce_virtual_register(sce_bm_data);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);
			sce_bm_data->is_error = true;
		}
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), build_sce_binary_run_code_expr_ope(sce_bm_data, ast), E_SCE_BINARY_INST_RRMOV__));
		return now_sce_virtual_register(sce_bm_data);
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
	}
	else ir_compiler_error_debug(left_hand_value_error);

	sce_bm_data->is_error = true;

	return 0;
}

uint32_t build_sce_binary_run_code_basic_symbol_iden_and_decl(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;
	if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * obj_;
		
		Nest_Object_Chain * chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		


		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error);
			sce_bm_data->is_error = true;
			return 0;
		}

		if(obj_->local_stack_id) {
			return obj_->local_stack_id;
		}
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);

		if(chain_->names_ && chain_ != sce_bm_data->now_){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
			
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MOV__));
		return ope1;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Var_Decl)) {

		char* value_ = (char*)ast->data.buf;
		sce_bm_data->is_error = set_new_object_name(sce_bm_data, value_);
		if (sce_bm_data->is_error) {
			ir_compiler_error_debug(already_name_value_error, value_);

			sce_bm_data->is_error = true;

			return 0;
		}
		if(sce_bm_data->local_object_id) {
			chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(sce_bm_data->now_->object_->local_stack_id, 0, E_SCE_BINARY_INST_VMOV__));
			return sce_bm_data->now_->object_->local_stack_id;
		}
		char* nest_value_ = new_nest_symbol_name(value_, sce_bm_data->now_->name_);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(0, append_new_const_str_data(&sce_bm_data->const_sections_name, nest_value_), E_SCE_BINARY_INST_ALLOC__));
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1,  append_new_const_str_data(&sce_bm_data->const_sections_name,nest_value_), E_SCE_BINARY_INST_MOV__));
		s_free(nest_value_);
		return ope1;
		
	}

	if (is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access))  return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
	if (is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);
			sce_bm_data->is_error = true;
		}
		uint32_t left_ = build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
		if(is_register_return(left_)){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = now_sce_virtual_register(sce_bm_data);
		}
		return left_;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Member_Acess))  {
		if(is_sce_ast_type(ast->right, E_Sce_Ast_Call_Function)){
			ir_compiler_error_debug(left_assignment_error);

			sce_bm_data->is_error = true;
		}
		uint32_t left_ = build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
		if(is_register_return(left_)){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = now_sce_virtual_register(sce_bm_data);
		}
		return left_;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Error)) {
		ir_compiler_error_debug(ast->data.buf);
	}
	else ir_compiler_error_debug(left_assignment_error);
	sce_bm_data->is_error = true;
	return 0;
}

uint32_t build_sce_binary_run_code_const_basic_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;
	if (is_sce_ast_type(ast, E_Sce_Ast_Bool_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(int64_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_BMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Char_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(uint8_t));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_CMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Int_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(int64_t));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_IMOV__));
		
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Float_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(float));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_FMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Double_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(double));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_DMOV__));
		return sce_bm_data->sv_registers;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_String_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, strlen(ast->data.buf) + 1);

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_SMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Name_Value)) {
		return build_sce_binary_run_code_name_value(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Value)) {
		return build_sce_binary_run_code_function_value(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;

		Object_Name_Chain * obj_;
		
		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);
			sce_bm_data->is_error = true;
			return 0;
		}
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);

		if(obj_->local_stack_id) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, obj_->local_stack_id, E_SCE_BINARY_INST_RRMOV__));
			return ope1;
		}
		
		if(chain_->names_ && chain_ != sce_bm_data->now_){
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_RMRMOV__));
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MRMOV__));
		return sce_bm_data->sv_registers;
	}
	else {
		uint32_t ope1 = build_sce_binary_run_code_expr_ope(sce_bm_data, ast);

		if(ope1 == SCE_VIRTUAL_REGISTER_RETURN){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), ope1, E_SCE_BINARY_INST_RMOV__));
		}
		
		if(svr_range_checker(ope1, *sce_bm_data)){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(new_sce_virtual_register(sce_bm_data), ope1, E_SCE_BINARY_INST_RRMOV__));
		}
		if(is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_RMRMOV__));
		if(is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_RMRMOV__));

		return ope1;
	}
}
uint32_t build_sce_binary_run_code_basic_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;
	if (is_sce_ast_type(ast, E_Sce_Ast_Bool_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(bool));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_BMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Char_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(uint8_t));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_CMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Int_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(int64_t));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_IMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Float_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(float));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_FMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Double_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(double));
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_DMOV__));
		return sce_bm_data->sv_registers;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_String_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, strlen(ast->data.buf) + 1);
		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_SMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Name_Value)) {
		return build_sce_binary_run_code_name_value(sce_bm_data, ast->right);

	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Value)) {

		return build_sce_binary_run_code_function_value(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * obj_;
		
		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);
		
		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);
			sce_bm_data->is_error = true;
			return 0;
		}
		/**
		 * 
		*/

		if(obj_->local_stack_id) {
			
			return obj_->local_stack_id;
		}
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);


		if(chain_->names_ && chain_ != sce_bm_data->now_){
			

			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, chain_->names_), E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	
			
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MOV__));
		return sce_bm_data->sv_registers;
	}
	else return build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
}

uint32_t build_sce_binary_run_code_basic_const_iden(Sce_Create_Binary_Machine_Code_Data* sce_bm_data, Sce_Ast_Node* ast) {
	if (!ast) return 0;

	if (is_sce_ast_type(ast, E_Sce_Ast_Bool_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(bool));

		chain_sce_bmi_of_create_bm(sce_bm_data, gen_sce_bmi(ope1, h_, E_SCE_BINARY_INST_BMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Char_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(uint8_t));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_CMOV__));
		return sce_bm_data->sv_registers;
	}
	if (is_sce_ast_type(ast, E_Sce_Ast_Int_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(int64_t));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_IMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Float_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);

		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(float));

		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_FMOV__));
		return sce_bm_data->sv_registers;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_Double_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, sizeof(double));
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_DMOV__));
		return sce_bm_data->sv_registers;
	}

	else if (is_sce_ast_type(ast, E_Sce_Ast_String_Value)) {
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);
		uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, ast->data.buf, strlen(ast->data.buf) + 1);
		chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_SMOV__));
		return sce_bm_data->sv_registers;
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Function_Value)) {
		return build_sce_binary_run_code_function_value(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Name_Value)) {
		return build_sce_binary_run_code_name_value(sce_bm_data, ast->right);
	}
	else if (is_sce_ast_type(ast, E_Sce_Ast_Iden)) {
		char* value_ = (char*)ast->data.buf;
		Object_Name_Chain * obj_;

		Nest_Object_Chain* chain_ = search_object_name_in_nest_object_chain(sce_bm_data, value_, &obj_);

		if (!chain_) {
			ir_compiler_error_debug(not_defined_name_value_error, value_);
			sce_bm_data->is_error = true;
			return 0;
		}
		uint32_t ope1 = new_sce_virtual_register(sce_bm_data);

		if(obj_->local_stack_id) {
			/**
			 * rmov svr1, 
			 * rmov svr1, svr129
			*/
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, obj_->local_stack_id, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_RMMOV__));
			return ope1;
		}
		if(chain_->names_ && chain_ != sce_bm_data->now_){
			uint32_t h_ = append_new_const_data(&sce_bm_data->const_sections_name, chain_->names_, u8strlen_u32(chain_->names_) + 1);
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, h_, E_SCE_BINARY_INST_NMOV__));
			uint32_t now_ = now_sce_virtual_register(sce_bm_data);
			if(now_ >= SCE_VIRTUAL_GENERAL_REGISTER_MAX) now_ = SCE_VIRTUAL_GENERAL_REGISTER_MAX;
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_, ope1, E_SCE_BINARY_INST_FILED_CHECKER__));	
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, 0, E_SCE_BINARY_INST_RMMOV__));
			
		}
		else chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(ope1, append_new_const_str_data(&sce_bm_data->const_sections_name, value_), E_SCE_BINARY_INST_MMOV__));
		return sce_bm_data->sv_registers;
	}
	else {
		uint32_t left_ = build_sce_binary_run_code_expr_ope(sce_bm_data, ast);
		if(ast->left && is_sce_ast_type(ast->left, E_Sce_Ast_Std_Object_Cast)){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RMOV__));
			return now_sce_virtual_register(sce_bm_data);
		}
		if(is_sce_ast_type(ast, E_Sce_Ast_Member_Acess)) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = now_sce_virtual_register(sce_bm_data);
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(left_, 0, E_SCE_BINARY_INST_RMMOV__));
			return left_;
		}
		if(is_sce_ast_type(ast, E_Sce_Ast_Static_Member_Access)) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(left_, 0, E_SCE_BINARY_INST_RMRMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			left_ = now_sce_virtual_register(sce_bm_data);
			return left_;
		}
		if(is_sce_ast_type(ast, E_Sce_Ast_List_Array_Access)) chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(left_, 0, E_SCE_BINARY_INST_RMMOV__));
		if(svr_range_checker(left_, *sce_bm_data)){
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(new_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), 0, E_SCE_BINARY_INST_RMMOV__));
			
			left_ = now_sce_virtual_register(sce_bm_data);
		}
		if(is_register_return(left_)) {
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), left_, E_SCE_BINARY_INST_RRMOV__));
			chain_sce_bmi_value_of_create_bm(sce_bm_data, construct_sce_bmi(now_sce_virtual_register(sce_bm_data), 0, E_SCE_BINARY_INST_RMMOV__));
			
			left_ = now_sce_virtual_register(sce_bm_data);
		}
		return left_;
	}
}
