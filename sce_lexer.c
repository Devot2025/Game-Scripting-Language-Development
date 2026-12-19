#include "sce_lexer.h"

const Sce_Lexer_Token_Definition sce_lexer_reserved_token_matrix[] = {
	{ "using", E_Sce_Lexer_Keyword },//0
	{ "link", E_Sce_Lexer_Keyword },//1
	{ "while", E_Sce_Lexer_Keyword },//2
	{ "for", E_Sce_Lexer_Keyword },//3
	{ "switch", E_Sce_Lexer_Keyword },//4
	{ "case", E_Sce_Lexer_Keyword },//5
	{ "default", E_Sce_Lexer_Keyword },//6
	{ "break", E_Sce_Lexer_Keyword },//7
	{ "abreak", E_Sce_Lexer_Keyword },//8
	{ "if", E_Sce_Lexer_Keyword },//9
	{ "else", E_Sce_Lexer_Keyword },//10
	{ "name", E_Sce_Lexer_Keyword },//11
	{ "next", E_Sce_Lexer_Keyword },//12
	{ "start", E_Sce_Lexer_Keyword },//13
	{ "main", E_Sce_Lexer_Keyword },//14
	{ "end", E_Sce_Lexer_Keyword },//15
	{ "exit", E_Sce_Lexer_Keyword },//16
	{ "once", E_Sce_Lexer_Keyword },//17
	{ "repeat", E_Sce_Lexer_Keyword },//18
	{ "bool", E_Sce_Lexer_Keyword },//19
	{ "char", E_Sce_Lexer_Keyword },//20
	{ "int", E_Sce_Lexer_Keyword },//21
	{ "float", E_Sce_Lexer_Keyword },//22
	{ "double", E_Sce_Lexer_Keyword },//23
	{ "str", E_Sce_Lexer_Keyword },//24
	{ "vec2", E_Sce_Lexer_Keyword },//25
	{ "vec3", E_Sce_Lexer_Keyword },//26
	{ "vec4", E_Sce_Lexer_Keyword },//27
	{ "quat", E_Sce_Lexer_Keyword },//28
	{ "obj", E_Sce_Lexer_Keyword },//29
	{ "return", E_Sce_Lexer_Keyword },
	{ "ope", E_Sce_Lexer_Keyword },
	{ "false", E_Sce_Lexer_Bool_Literal },
	{ "true", E_Sce_Lexer_Bool_Literal },
	{ "__bytecode__", E_Sce_Lexer_Keyword },
	{ NULL, E_Sce_Lexer_NULL }
};

const char* const sce_lexer_two_byte_operator_matrix[] = {
	"==", "!=", "+=", "-=", "*=", "/=", "%=", "<=", ">=", "&&", "||",
	"^=", "|=", "&=", "++", "--", "<<", ">>", "::", "??",
	NULL
};

static bool token_matches_definition(const uint8_t* token, const char* definition) {
	return simple_strcmp((const char*)token, definition);
}

static void set_lexer_token_start(Sce_Lexer_Source_Position* source_position) {
	source_position->token_line = source_position->line;
	source_position->token_column = source_position->column;
}

void init_lexer_sce_lists(Sce_Lexer_Token_Lists* sce_token_lists, uint32_t size__) {
	if (size__ < SCE_REQUIRE_DEFAULT_SIZE) size__ = SCE_REQUIRE_DEFAULT_SIZE;
	sce_token_lists->tokens = smart_malloc(Sce_Lexer_Token, size__);
	sce_token_lists->token_size = size__;
	sce_token_lists->token_index = 0;
}

void delete_lexer_sce_lists(Sce_Lexer_Token_Lists* sce_token_lists) {
	for (uint32_t i = 0; i < sce_token_lists->token_index; ++i) {
		delete_u8_string_buffers(&(*(sce_token_lists->tokens + i)).sce_token_str);
	}
	s_free(sce_token_lists->tokens);
	sce_token_lists->token_index = 0;
	sce_token_lists->token_size = 0;
}

static bool is_sce_token_literals(const uint8_t* sce_token) {
	for (const Sce_Lexer_Token_Definition* definition = sce_lexer_reserved_token_matrix;
		definition->text;
		++definition) {
		if (definition->type == E_Sce_Lexer_Bool_Literal &&
			token_matches_definition(sce_token, definition->text)) return true;
	}
	return false;
}
#define IS_NOTATION (0x1)
#define IS_MANTISSA (0x1 << 2)
#define IS_FLOAT (0x1 << 3)
#define is_exp_notation(exp___, n___) (exp___ & n___)
static int is_str_exponential_notation_start(const uint8_t * sce_token){
	uint8_t exp_notation = 0x0;
	if (!is_u8byte_digit(*sce_token)) {
		if (*sce_token == '.') exp_notation |= IS_FLOAT;
		else return -1;
		++sce_token;
	}

	while (*sce_token){

		if(*sce_token == '.'){
			if(is_exp_notation(exp_notation, IS_FLOAT) || is_exp_notation(exp_notation, IS_NOTATION))return -2;
			exp_notation |= IS_FLOAT;
		}
		else if (*sce_token == 'e') {
			//1e
			//1.e
			if(is_exp_notation(exp_notation, IS_NOTATION)) return -3;
			if(!is_exp_notation(exp_notation, IS_MANTISSA)) return -5;
			exp_notation |= IS_NOTATION;
		}
		else if (!is_u8byte_digit(*sce_token)) {
			return -4;
		}
		else exp_notation |= IS_MANTISSA;
		sce_token++;
	}

	return is_exp_notation(exp_notation, IS_NOTATION) ? 1 : 0;
}
static bool is_str_exponential_notation(Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode_, U8_String_Buffers* stack_buffers, uint8_t byte_, Sce_Lexer_Source_Position* const source_position){

	int res_ = is_str_exponential_notation_start(stack_buffers->str__);

	bool resb_ = false;
	if(res_ < -1){
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Error_Value_Literal, source_position);
	}
	else if(res_ < 1){
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
	}
	else{
		append_u8_byte_u8_string_buffer(stack_buffers, byte_);
		*now_mode_ = E_Sce_Lexer_Exp_Notation_Mode;
		resb_ = true;
	}

	set_lexer_token_start(source_position);

	return resb_;
}

bool is_sce_token_keyword(const uint8_t* sce_token) {
	for (const Sce_Lexer_Token_Definition* definition = sce_lexer_reserved_token_matrix;
		definition->text;
		++definition) {
		if (definition->type == E_Sce_Lexer_Keyword &&
			token_matches_definition(sce_token, definition->text)) return true;
	}
	return false;
}


int is_sce_token_value(const uint8_t* sce_token) {
	bool is_float = false;
	if (!is_u8byte_digit(*sce_token)) {
		if (*sce_token == '.') is_float = true;
		else return 0;
		/*12/17*/
		++sce_token;
	}

	while (*sce_token) {
		if (*sce_token == '.') {

			if (is_float)return -1;

			is_float = true;
		}
		else if (!is_u8byte_digit(*sce_token)) {
			return -1;
		}
		sce_token++;
	}
	return 1;
}

Sce_Lexer_Type get_lexer_token_type(const uint8_t* sce_token) {
	if (is_sce_token_keyword(sce_token)) return E_Sce_Lexer_Keyword;
	int err__ = is_sce_token_value(sce_token);
	if (err__ == -1)return E_Sce_Lexer_Error_Value_Literal;
	if (err__ == 1)return E_Sce_Lexer_Value_Literal;
	if (is_sce_token_literals(sce_token)) return E_Sce_Lexer_Bool_Literal;
	return E_Sce_Lexer_Iden;
}

void append_lexer_token_lists(
	Sce_Lexer_Token_Lists* sce_token_lists,
	U8_String_Buffers* stack_buffers,
	Sce_Lexer_Type sce_lexer_type,
	const Sce_Lexer_Source_Position* source_position
) {
	if (stack_buffers->index__ == 0)return;
	if (sce_lexer_type == E_Sce_Lexer_NULL) sce_lexer_type = get_lexer_token_type(stack_buffers->str__);
	size_t tmp_size = sce_token_lists->token_size;
	if (!safety_realloc((void **)&sce_token_lists->tokens, sce_token_lists->token_index, &tmp_size, sizeof(Sce_Lexer_Token))) return;
	sce_token_lists->token_size = (uint32_t)tmp_size;

	(*(sce_token_lists->tokens + sce_token_lists->token_index)).sce_token_str.str__ = (uint8_t*)dupalloc(stack_buffers->str__, stack_buffers->size__ * sizeof(uint8_t));
	(*(sce_token_lists->tokens + sce_token_lists->token_index)).sce_token_str.index__ = stack_buffers->index__;
	(*(sce_token_lists->tokens + sce_token_lists->token_index)).sce_token_str.size__ = stack_buffers->size__;
	(*(sce_token_lists->tokens + sce_token_lists->token_index)).line = source_position->token_line;
	(*(sce_token_lists->tokens + sce_token_lists->token_index)).column = source_position->token_column;
	
	(*(sce_token_lists->tokens + sce_token_lists->token_index++)).sce_token_type = sce_lexer_type;
	empty_u8_byte_u8_string_bufferr(stack_buffers);
}
Sce_Lexer_Token_Lists start_lexer_sce(const uint8_t* sce_code) {
	Sce_Lexer_Mode now_mode = E_Sce_Lexer_Normal_Mode;
	U8_String_Buffers stack_buffers;
	Sce_Lexer_Token_Lists sce_lexer_token_lists;
	Sce_Lexer_Source_Position source_position = { 1, 1, 1, 1 };
	init_u8_string_buffers(&stack_buffers, 20);
	init_lexer_sce_lists(&sce_lexer_token_lists, 20);
	if (!sce_lexer_token_lists.tokens) {
		delete_u8_string_buffers(&stack_buffers);
		return sce_lexer_token_lists;
	}
	bool literal_sub_modes = false;
	bool previous_was_carriage_return = false;
	while (*sce_code) {
		uint8_t byte_ = *sce_code;
		if (now_mode == E_Sce_Lexer_Normal_Mode && stack_buffers.index__ == 0)
			set_lexer_token_start(&source_position);
		if (now_mode == E_Sce_Lexer_Normal_Mode) split_normal_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &literal_sub_modes, &source_position);
		else if (now_mode == E_Sce_Lexer_Operator_Mode) { if (!split_operator_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position))continue; }
		else if (now_mode == E_Sce_Lexer_Exp_Notation_Mode) { split_exp_notation_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position); }
		else if (now_mode == E_Sce_Lexer_Exp_Notation_Proccess_Mode) { if(split_exp_notation_sce_token_process(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position))continue; }
		else if (now_mode == E_Sce_Lexer_Dot_Mode) { if (split_dot_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position)) continue; }
		else if (now_mode == E_Sce_Lexer_Stack_Mode) { split_stack_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position); }
		else if (now_mode == E_Sce_Lexer_Start_String_Mode) { split_start_string_sce_token(byte_, &now_mode, &stack_buffers); }
		else if (now_mode == E_Sce_Lexer_Next_String_Mode) { if (split_next_string_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position))continue; }
		else if (now_mode == E_Sce_Lexer_Doll_String_Mode) split_doll_string_sce_token(byte_, &now_mode, &stack_buffers);
		else if (now_mode == E_Sce_Lexer_Start_Char_Mode) split_char_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position);
		else if (now_mode == E_Sce_Lexer_Doll_Char_Mode) split_doll_char_sce_token(byte_, &now_mode, &stack_buffers);
		else if (now_mode == E_Sce_Lexer_Next_Char_Mode) split_next_sce_token(byte_, &sce_lexer_token_lists, &now_mode, &stack_buffers, &source_position);
		else if (now_mode == E_Sce_Comment_Mode) split_comment_sce_token(byte_, &now_mode);
		else if (now_mode == E_Sce_Line_Comment_Mode) split_line_comment_sce_token(byte_, &now_mode);
		else if (now_mode == E_Sce_Multi_Line_Comment_Start_Mode) split_multi_line_comment_sce_token(byte_, &now_mode);
		else if (now_mode == E_Sce_Multi_Line_Comment_End_Mode) split_end_multi_line_comment_sce_token(byte_, &now_mode);
		else {
			tmp_printf_e("Error Log : Lexer Mode %d is Invalid ", now_mode);
			assert(false);
		}
		if (byte_ == '\r') {
			++source_position.line;
			source_position.column = 1;
			previous_was_carriage_return = true;
		}
		else if (byte_ == '\n') {
			if (!previous_was_carriage_return) ++source_position.line;
			source_position.column = 1;
			previous_was_carriage_return = false;
		}
		else {
			++source_position.column;
			previous_was_carriage_return = false;
		}
		sce_code++;

	}
	if (now_mode == E_Sce_Lexer_Next_String_Mode) {
		if (!stack_buffers.index__) append_u8_byte_u8_string_buffer(&stack_buffers, '\0');
		append_lexer_token_lists(&sce_lexer_token_lists, &stack_buffers, E_Sce_Lexer_Str_Literal, &source_position);
	}
	else if (now_mode == E_Sce_Lexer_Next_Char_Mode)
		append_lexer_token_lists(
			&sce_lexer_token_lists,
			&stack_buffers,
			stack_buffers.index__ == 1 ? E_Sce_Lexer_Char_Literal : E_Sce_Lexer_Error_Value_Literal,
			&source_position
		);
	else if (now_mode == E_Sce_Lexer_Start_String_Mode || now_mode == E_Sce_Lexer_Doll_String_Mode)
		append_lexer_token_lists(&sce_lexer_token_lists, &stack_buffers, E_Sce_Lexer_Error_Value_Literal, &source_position);
	else
		append_lexer_token_lists(&sce_lexer_token_lists, &stack_buffers, E_Sce_Lexer_NULL, &source_position);

	delete_u8_string_buffers(&stack_buffers);
	return sce_lexer_token_lists;
}

void split_normal_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, bool * array_literal_mode, Sce_Lexer_Source_Position* source_position) {
	if (u8byte_cstr__(sce_byte__, ";(){}")) {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Punchcute, source_position);
	}
	else if (u8byte_cstr__(sce_byte__, "+-")) {
		if(is_str_exponential_notation(sce_lexer_token_lists, now_mode__, stack_buffers, sce_byte__, source_position)) return;
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		*now_mode__ = E_Sce_Lexer_Operator_Mode;
	}
	else if (u8byte_cstr__(sce_byte__, "=*%/&|^~<>!:?")) {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		*now_mode__ = E_Sce_Lexer_Operator_Mode;
	}
	else if (u8byte_cstr__(sce_byte__, ",[]")) {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Operator, source_position);
	}
	else if (sce_byte__ == '\"') {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Start_String_Mode;
	}
	else if (sce_byte__ == '\'') {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Start_Char_Mode;
	}
	else if (sce_byte__ == '`') {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		set_lexer_token_start(source_position);
		if (*array_literal_mode) {
			append_u8_byte_u8_string_buffer(stack_buffers, '}');
			append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Punchcute, source_position);
		}
		else {
			append_u8_byte_u8_string_buffer(stack_buffers, '{');
			append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Punchcute, source_position);
		}
		*array_literal_mode = !*array_literal_mode;
	}
	else if (sce_byte__ == '.') {
		*now_mode__ = E_Sce_Lexer_Dot_Mode;
	}
	else if (sce_byte__ == '@') *now_mode__ = E_Sce_Comment_Mode;
	else if (u8byte_cstr__(sce_byte__, " \n\r\b	")) append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
	else append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
}
bool split_exp_notation_sce_token_process(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers,Sce_Lexer_Source_Position* source_position)  {
	if(is_u8byte_digit(sce_byte__)){
		/*ADVANCE*/
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		set_lexer_token_start(source_position);
		return false;
	}
	else if(u8byte_cstr__(sce_byte__, ",[]+-=*%/&|^~<>!:?\"\'`@.;(){} \n\r\b	")){
		/*NOT ADVANCE*/
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Value_Literal, source_position);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
		return true;
	}
	else{
		/*ERROR AND ADVANCE*/
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Error_Value_Literal, source_position);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
		return false;
	}
}
void split_exp_notation_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, Sce_Lexer_Source_Position* source_position) {
	if(is_u8byte_digit(sce_byte__)){
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Exp_Notation_Proccess_Mode;
	}
	else{
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Error_Value_Literal, source_position);
		set_lexer_token_start(source_position);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
	}
}

bool split_test_operator_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, const Sce_Lexer_Source_Position* source_position) {
	append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
	bool is_two_byte__ = false;
	for (const char* const* operator_text = sce_lexer_two_byte_operator_matrix;
		*operator_text;
		++operator_text) {
		if (token_matches_definition(stack_buffers->str__, *operator_text)) {
			is_two_byte__ = true;
			break;
		}
	}
	*now_mode__ = E_Sce_Lexer_Normal_Mode;
	U8_String_Buffers tmp_str_buffer = move_u8_byte_u8_string_bufferr(stack_buffers, is_two_byte__ ? 2 : 1);
	
	append_lexer_token_lists(sce_lexer_token_lists, &tmp_str_buffer, E_Sce_Lexer_Operator, source_position);
	delete_u8_string_buffers(&tmp_str_buffer);
	return is_two_byte__;
}
bool split_operator_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, const Sce_Lexer_Source_Position* source_position) {
	append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
	bool is_two_byte__ = false;
	for (const char* const* operator_text = sce_lexer_two_byte_operator_matrix;
		*operator_text;
		++operator_text) {
		if (token_matches_definition(stack_buffers->str__, *operator_text)) {
			is_two_byte__ = true;
			break;
		}
	}
	*now_mode__ = E_Sce_Lexer_Normal_Mode;
	U8_String_Buffers tmp_str_buffer = move_u8_byte_u8_string_bufferr(stack_buffers, is_two_byte__ ? 2 : 1);
	
	append_lexer_token_lists(sce_lexer_token_lists, &tmp_str_buffer, E_Sce_Lexer_Operator, source_position);
	delete_u8_string_buffers(&tmp_str_buffer);
	return is_two_byte__;
}
bool split_stack_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, Sce_Lexer_Source_Position* source_position) {
	if(sce_byte__ == '.'){
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		source_position->token_line = source_position->line;
		source_position->token_column = source_position->column - 1;
		append_cchar_u8_string(stack_buffers, "...");
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Operator, source_position);
	}
	else{
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Error_Value_Literal, source_position);		
	}
	*now_mode__ = E_Sce_Lexer_Normal_Mode;
	return false;
}
bool split_dot_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, Sce_Lexer_Source_Position* source_position) {
	if (is_u8byte_utf8words(sce_byte__)) {
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_NULL, source_position);
		source_position->token_line = source_position->line;
		source_position->token_column = source_position->column - 1;
		append_u8_byte_u8_string_buffer(stack_buffers, '.');
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Operator, source_position);
	}
	else if(sce_byte__ == '.'){
		*now_mode__ = E_Sce_Lexer_Stack_Mode;
		return false;
	}
	else {
		append_u8_byte_u8_string_buffer(stack_buffers, '.');
	}
	*now_mode__ = E_Sce_Lexer_Normal_Mode;
	return true;
}
void split_char_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, const Sce_Lexer_Source_Position* source_position) {
	if (sce_byte__ == '\\') *now_mode__ = E_Sce_Lexer_Doll_Char_Mode;
	else if (sce_byte__ == '\'') {
		append_u8_byte_u8_string_buffer(stack_buffers, '\0');
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Error_Value_Literal, source_position);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
	}
	
	else {
		*now_mode__ = E_Sce_Lexer_Next_Char_Mode;
		append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
	}
}

void split_next_sce_token(const uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, const Sce_Lexer_Source_Position* source_position) {
	if (sce_byte__ == '\'') {
		append_lexer_token_lists(
			sce_lexer_token_lists,
			stack_buffers,
			stack_buffers->index__ == 1 ? E_Sce_Lexer_Char_Literal : E_Sce_Lexer_Error_Value_Literal,
			source_position
		);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
	}
	else {
		
	}
}

void split_doll_char_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers) {
	if (sce_byte__ == 'n') sce_byte__ = '\n';
	else if (sce_byte__ == 'b') sce_byte__ = '\b';
	else if (sce_byte__ == 'r') sce_byte__ = '\r';
	else if (sce_byte__ == 't') sce_byte__ = '\t';
	else if (sce_byte__ == 'o') sce_byte__ = EOF;
	else if (sce_byte__ != '\\' && sce_byte__ != '\'') {
		append_u8_byte_u8_string_buffer(stack_buffers, '\\');
	}
	append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
	*now_mode__ = E_Sce_Lexer_Next_Char_Mode;
}

void split_start_string_sce_token(const uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers) {
	if (sce_byte__ == '\\') *now_mode__ = E_Sce_Lexer_Doll_String_Mode;
	else if (sce_byte__ == '\"') *now_mode__ = E_Sce_Lexer_Next_String_Mode;
	
	else append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
}

void split_doll_string_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers) {
	if (sce_byte__ == '\\') sce_byte__ = '\\';
	else if (sce_byte__ == 'n') sce_byte__ = '\n';
	else if (sce_byte__ == 'b') sce_byte__ = '\b';
	else if (sce_byte__ == 'r') sce_byte__ = '\r';
	else if (sce_byte__ == 't') sce_byte__ = '\t';
	else if (sce_byte__ == 'o') sce_byte__ = EOF;
	else if (sce_byte__ == '"') sce_byte__ = '\"';
	append_u8_byte_u8_string_buffer(stack_buffers, sce_byte__);
	*now_mode__ = E_Sce_Lexer_Start_String_Mode;
}
bool split_next_string_sce_token(uint8_t sce_byte__, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Lexer_Mode* now_mode__, U8_String_Buffers* stack_buffers, const Sce_Lexer_Source_Position* source_position) {
	if (sce_byte__ == '\"') *now_mode__ = E_Sce_Lexer_Start_String_Mode;
	else if (sce_byte__ != '\n' && sce_byte__ != '\r' && sce_byte__ != '\b' && sce_byte__ != '\t' && sce_byte__ !=  ' ') {
		if (stack_buffers->index__ == 0) append_u8_byte_u8_string_buffer(stack_buffers, '\0');
		append_lexer_token_lists(sce_lexer_token_lists, stack_buffers, E_Sce_Lexer_Str_Literal, source_position);
		*now_mode__ = E_Sce_Lexer_Normal_Mode;
		return true;
	}
	return false;
}

void split_comment_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__) {
	if (sce_byte__ == ':') *now_mode__ = E_Sce_Multi_Line_Comment_Start_Mode;
	else *now_mode__ = E_Sce_Line_Comment_Mode;
}
void split_line_comment_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__) {
	if (sce_byte__ == '\n') *now_mode__ = E_Sce_Lexer_Normal_Mode;
}

void split_multi_line_comment_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__) {
	if (sce_byte__ == ':') *now_mode__ = E_Sce_Multi_Line_Comment_End_Mode;
}

void split_end_multi_line_comment_sce_token(uint8_t sce_byte__, Sce_Lexer_Mode* now_mode__) {
	if (sce_byte__ == '@') *now_mode__ = E_Sce_Lexer_Normal_Mode;
	else *now_mode__ = E_Sce_Multi_Line_Comment_Start_Mode;
}