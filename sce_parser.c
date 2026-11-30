#include "sce_parser.h"
#include <errno.h>
#include <float.h>
#include <limits.h>

#define SCE_TOKEN(text) ((const uint8_t*)(text))

static Sce_Ast_Node* allocate_sce_ast_node(void) {
	return smart_calloc(Sce_Ast_Node, 1);
}
static Sce_Ast_Node* create_sce_parser_error(uint32_t line, const char* message);

static bool create_keyword_cast_ast(Sce_Ast_Node ** left, const uint8_t * name_, uint32_t line_){
	bool res = false;
	const uint64_t offset_ = 19;
	const uint64_t size_ = offset_ + 10;
	for(uint64_t i = offset_; i < size_; ++i){
		if(simple_strcmp(name_, sce_lexer_reserved_token_matrix[i].text)){
			i -= offset_;
			*left = create_sce_ast_node_at(NULL, NULL, &i, sizeof(uint64_t), E_Sce_Ast_Std_Object_Cast, line_);
			res = true;
			break;
		}
	}
	return res;
}
Sce_Ast_Node* create_sce_bool_literal_ast(Sce_Lexer_Token* sce_lexer_token) {
	bool bool_value = true;
	if (simple_strcmp((const char*)sce_lexer_token->sce_token_str.str__, "false")) bool_value = false;

	return create_sce_ast_node_at(NULL, NULL, &bool_value, sizeof(bool), E_Sce_Ast_Bool_Value, sce_lexer_token->line);
}

Sce_Ast_Node* create_sce_value_literal_ast(Sce_Lexer_Token* sce_lexer_token) {
	bool is_float = false;
	for (uint8_t* buf = sce_lexer_token->sce_token_str.str__; *buf; ++buf) if (*buf == '.') is_float = true;
	if (is_float) {
		char* end = NULL;
		errno = 0;
		double d = strtod((const char*)sce_lexer_token->sce_token_str.str__, &end);
		if (errno == ERANGE || !end || *end != '\0')
			return create_sce_ast_node_at(NULL, NULL, "error: invalid floating-point literal", sizeof("error: invalid floating-point literal"), E_Sce_Ast_Error, sce_lexer_token->line);
		if (d > FLT_MAX) return create_sce_ast_node_at(NULL, NULL, &d, sizeof(double), E_Sce_Ast_Double_Value, sce_lexer_token->line);
		else {
			float f = (float)d;
			return create_sce_ast_node_at(NULL, NULL, &f, sizeof(float), E_Sce_Ast_Float_Value, sce_lexer_token->line);
		}
	}
	else {
		char* end = NULL;
		errno = 0;
		unsigned long long value = strtoull((const char*)sce_lexer_token->sce_token_str.str__, &end, 10);
		if (errno == ERANGE || !end || *end != '\0' || value > (unsigned long long)INT64_MAX)
			return create_sce_ast_node_at(NULL, NULL, "error: integer literal is out of range", sizeof("error: integer literal is out of range"), E_Sce_Ast_Error, sce_lexer_token->line);
		uint64_t d = (uint64_t)value;
		return create_sce_ast_node_at(NULL, NULL, &d, sizeof(uint64_t), E_Sce_Ast_Int_Value, sce_lexer_token->line);
	}
}

static bool is_ast_source_leaf(Sce_Ast_Type type) {
	return type == E_Sce_Ast_Iden ||
		type == E_Sce_Ast_Bool_Value ||
		type == E_Sce_Ast_Char_Value ||
		type == E_Sce_Ast_Int_Value ||
		type == E_Sce_Ast_Float_Value ||
		type == E_Sce_Ast_Double_Value ||
		type == E_Sce_Ast_String_Value ||
		type == E_Sce_Ast_Function_Value ||
		type == E_Sce_Ast_Name_Statement_Decl ||
		type == E_Sce_Ast_Parameter_Args_Decl ||
		type == E_Sce_Ast_Var_Decl ||
		type == E_Sce_Ast_Function_Link ||
		type == E_Sce_Ast_Ope_Function_Decl ||
		type == E_Sce_Ast_Function_Decl;
}

static bool is_ast_list_node(Sce_Ast_Type type) {
	return type == E_Sce_Ast_Global_Modules_Statement ||
		type == E_Sce_Ast_Modules_Statement ||
		type == E_Sce_Ast_Name_Statement ||
		type == E_Sce_Ast_Start_Section_Decl ||
		type == E_Sce_Ast_Main_Section_Decl ||
		type == E_Sce_Ast_End_Section_Decl ||
		type == E_Sce_Ast_If_Section ||
		type == E_Sce_Ast_Else_If_Section ||
		type == E_Sce_Ast_Else_Section ||
		type == E_Sce_Ast_While_Section ||
		type == E_Sce_Ast_Switch_Case_List ||
		type == E_Sce_Ast_Switch_Statement ||
		type == E_Sce_Ast_Switch_Case_Value ||
		type == E_Sce_Ast_For_Clause ||
		type == E_Sce_Ast_For_Body ||
		type == E_Sce_Ast_Selection_Item ||
		type == E_Sce_Ast_Args ||
		type == E_Sce_Ast_List_Array_Value;
}

static uint32_t assign_ast_source_lines(Sce_Ast_Node* ast, uint32_t fallback_line) {
	if (!ast) return 0;

	uint32_t left_line = assign_ast_source_lines(ast->left, fallback_line);
	uint32_t right_line = assign_ast_source_lines(ast->right, left_line ? left_line : fallback_line);
	if (ast->line || is_ast_source_leaf(ast->data.ast_type)) return ast->line;

	if (is_ast_list_node(ast->data.ast_type))
		ast->line = right_line ? right_line : left_line;
	else
		ast->line = left_line ? left_line : right_line;
	if (!ast->line) ast->line = fallback_line;
	return ast->line;
}

Sce_Ast_Type get_lexer_expect_consume_sce(Sce_Lexer_Type lexer_type, Sce_Lexer_Token_Lists* sce_lexer_token_lists, const uint8_t** sce_ast_tokes, const Sce_Ast_Type* sce_ast_types, const uint32_t size_) {
	for (uint32_t i = 0; i < size_; ++i) if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, lexer_type, sce_ast_tokes[i])) return sce_ast_types[i];
	return E_Sce_Ast_NULL;
}

Sce_Ast_Type get_expect_consume_sce_mul_div_mod(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("*"), SCE_TOKEN("/"), SCE_TOKEN("%")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Mul, E_Sce_Ast_Div, E_Sce_Ast_Mod
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}

Sce_Ast_Type get_expect_consume_sce_add_sub(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("+"), SCE_TOKEN("-")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Add, E_Sce_Ast_Sub
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}

Sce_Ast_Type get_expect_consume_sce_assigment(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("="), SCE_TOKEN("+="), SCE_TOKEN("-="), SCE_TOKEN("*="), SCE_TOKEN("/="), SCE_TOKEN("%="),
		SCE_TOKEN("&="), SCE_TOKEN("^="), SCE_TOKEN("|=")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Assigment, E_Sce_Ast_Add_Assigment, E_Sce_Ast_Sub_Assigment, E_Sce_Ast_Mul_Assigment, E_Sce_Ast_Div_Assigment, E_Sce_Ast_Mod_Assigment,
		E_Sce_Ast_Bit_And_Assigment, E_Sce_Ast_Bit_Xor_Assigment, E_Sce_Ast_Bit_Or_Assigment
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}

Sce_Ast_Type get_expect_consume_sce_shifts(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("<<"), SCE_TOKEN(">>")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Left_Shift, E_Sce_Ast_Right_Shift
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}
Sce_Ast_Type get_expect_consume_sce_equals(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("=="), SCE_TOKEN("!=")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Equal, E_Sce_Ast_Not_Equal
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}

Sce_Ast_Type get_expect_consume_sce_relatives(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	const uint8_t* tokens[] = {
		SCE_TOKEN("<"), SCE_TOKEN(">"), SCE_TOKEN("<="), SCE_TOKEN(">=")
	};
	const Sce_Ast_Type ast_type[] = {
		E_Sce_Ast_Less, E_Sce_Ast_Grater, E_Sce_Ast_Less_Equal, E_Sce_Ast_Grater_Equal
	};
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, sce_lexer_token_lists, tokens, ast_type, sizeof(tokens) / sizeof(tokens[0]));
}
static Sce_Ast_Node* build_sce_ast_resolve_module(Sce_Lexer_Token_Lists* sce_lexer_token_lists) ;

Sce_Ast_Node* start_build_sce_ast(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	for (uint32_t i = 0; i < sce_lexer_token_lists->token_index; ++i) {
		if (sce_lexer_token_lists->tokens[i].sce_token_type == E_Sce_Lexer_Error_Value_Literal) {
			return create_sce_ast_node_at(NULL, NULL, "error: malformed literal", sizeof("error: malformed literal"), E_Sce_Ast_Error, sce_lexer_token_lists->tokens[i].line);
		}
	}
	return build_sce_ast_resolve_module(sce_lexer_token_lists);
}

static Sce_Ast_Node* build_sce_ast_resolve_module(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	sce_lexer_token_lists->token_size = sce_lexer_token_lists->token_index;
	sce_lexer_token_lists->token_index = 0;
	Sce_Ast_Node* block_ = NULL;
	Sce_Ast_Node* dst_ = NULL;
	Sce_Ast_Node* func_decl_ = NULL;
	Sce_Ast_Node* func_decl_tail_ = NULL;
	Sce_Ast_Node* field_expr_ = NULL;
	Sce_Ast_Node* field_expr_tail_ = NULL;
	build_sce_ast_module(sce_lexer_token_lists, &block_, &dst_, &func_decl_, &func_decl_tail_, &field_expr_, &field_expr_tail_);
	if (func_decl_) {
		func_decl_tail_->left = dst_;
		dst_ = func_decl_;
	}
	if (field_expr_) {
		field_expr_tail_->left = dst_;
		dst_ = field_expr_;
	}
	if (dst_) assign_ast_source_lines(dst_, 1);
	return dst_;
}
void build_sce_ast_module(Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Node ** block_, Sce_Ast_Node** dst_, Sce_Ast_Node** func_decl_, Sce_Ast_Node** func_decl_tail_, Sce_Ast_Node** field_expr_, Sce_Ast_Node** field_expr_tail_) {

	while (sce_lexer_token_lists->token_index < sce_lexer_token_lists->token_size) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) break;
		Sce_Ast_Node* right_ = build_sce_ast_toplevel_statement(sce_lexer_token_lists);
		left_->left = NULL;
		set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Global_Modules_Statement);

		if (right_) {
			left_->right = right_;

			if (is_sce_ast_type(right_, E_Sce_Ast_Expr) || is_sce_ast_type(right_, E_Sce_Ast_Using_User_Event)) {

				if (!*field_expr_) {

					*field_expr_ = *field_expr_tail_ = left_;
				}
				else {
					(*field_expr_tail_)->left = left_;
					*field_expr_tail_ = left_;
				}
			}
			else if (is_sce_ast_type(right_, E_Sce_Ast_Function_Decl)) {

				if (!*func_decl_) {

					*func_decl_ = *func_decl_tail_ = left_;
				}
				else {
					(*func_decl_tail_)->left = left_;
					*func_decl_tail_ = left_;
				}
			}
			else {
				if (!*dst_) {

					*dst_ = *block_ = left_;
				}
				else {
					(*block_)->left = left_;
					*block_ = left_;
				}
			}
		}
		else {
			left_->right = NULL;
			if (!*field_expr_) {
				*field_expr_ = *field_expr_tail_ = left_;
			}
			else {
				(*field_expr_tail_)->left = left_;
				*field_expr_tail_ = left_;
			}
		}
	}
	
}

int get_end_block_process(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (sce_lexer_token_lists->token_index >= sce_lexer_token_lists->token_size) return -1;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "}")) return 0;
	return 1;
}
Sce_Ast_Node* build_sce_ast_expr_statement(Sce_Ast_Node* ast, Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";")) {
		left_->left = ast;
		left_->right = NULL;
		set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Expr);
	}
	else {

		left_->left = ast;
		left_->right = NULL;
		set_up_sce_ast_node(left_, "error : expect to ';' after expr.", sizeof("error : expect to ';' after expr."), E_Sce_Ast_Error);
		consume_sce_token_lists(sce_lexer_token_lists);

	}
	return left_;
}
Sce_Ast_Node* build_sce_ast_toplevel_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	if ((left_ = build_ast_sce_block(sce_lexer_token_lists))) return left_;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";"))	return build_sce_ast_null_statement(sce_lexer_token_lists);
	if ((left_ = build_sce_ast_toplevel_keyword(sce_lexer_token_lists))) return left_;
	consume_sce_token_lists(sce_lexer_token_lists);

	return NULL;
}

Sce_Ast_Node* build_sce_ast_loop_in_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	if ((left_ = build_ast_sce_block(sce_lexer_token_lists))) return left_;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";"))	return build_sce_ast_null_statement(sce_lexer_token_lists);
	if ((left_ = build_sce_ast_loop_in_keyword(sce_lexer_token_lists))) return left_;
	left_ = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	return build_sce_ast_expr_statement(left_, sce_lexer_token_lists);
}
Sce_Ast_Node* build_sce_ast_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	Sce_Ast_Node* left_;
	if ((left_ = build_ast_sce_block(sce_lexer_token_lists))) return left_;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";"))	return build_sce_ast_null_statement(sce_lexer_token_lists);
	if ((left_ = build_sce_ast_keyword(sce_lexer_token_lists))) return left_;
	left_ = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	return build_sce_ast_expr_statement(left_, sce_lexer_token_lists);
}

static Sce_Ast_Node* build_sce_ast_break(Sce_Lexer_Token_Lists* token_lists) {
	Sce_Lexer_Token* keyword = peek_sce_token_lists(token_lists);
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Keyword, "break"))
		return NULL;

	Sce_Ast_Node* node = allocate_sce_ast_node();
	if (!node) return NULL;
	node->data.ast_type = E_Sce_Ast_Switch_Break;
	node->line = keyword ? keyword->line : 0;
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";"))
		set_up_sce_ast_node(node, "error: expect ';' after break.", sizeof("error: expect ';' after break."), E_Sce_Ast_Error);
	return node;
}

static Sce_Ast_Node* build_sce_ast_all_break(Sce_Lexer_Token_Lists* token_lists) {
	Sce_Lexer_Token* keyword = peek_sce_token_lists(token_lists);
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Keyword, "abreak"))
		return NULL;

	Sce_Ast_Node* node = allocate_sce_ast_node();
	if (!node) return NULL;
	node->data.ast_type = E_Sce_Ast_All_Break;
	node->line = keyword ? keyword->line : 0;
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";"))
		set_up_sce_ast_node(node, "error: expect ';' after abreak.", sizeof("error: expect ';' after abreak."), E_Sce_Ast_Error);
	return node;
}

Sce_Ast_Node* build_ast_sce_block(Sce_Lexer_Token_Lists* ast) {
	return NULL;
}

Sce_Ast_Node* build_sce_ast_base_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	if ((left_ = build_ast_sce_block(sce_lexer_token_lists))) return left_;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";"))	return build_sce_ast_null_statement(sce_lexer_token_lists);
	if ((left_ = build_sce_ast_base_keyword(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_base_if(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_while(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_for(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_switch(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_all_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_return(sce_lexer_token_lists))) return left_;
	left_ = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	return build_sce_ast_expr_statement(left_, sce_lexer_token_lists);
}



Sce_Ast_Node* build_sce_ast_null_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left = allocate_sce_ast_node();
	if (!left) return NULL;
	left->data.buf = left->left = left->right = NULL;
	left->data.ast_type = E_Sce_Ast_Expr;
	return left;
}

#define SET_ERROR_NODE(node, err_literal)\
set_up_sce_ast_node(node,err_literal, sizeof(err_literal), E_Sce_Ast_Error);
typedef Sce_Ast_Node* (*Sce_Ast_Block_Parser)(
	int*,
	Sce_Lexer_Token_Lists*,
	Sce_Ast_Type
);

static Sce_Ast_Node* build_sce_ast_else_with_parser(
	Sce_Lexer_Token_Lists* sce_lexer_token_lists,
	Sce_Ast_Block_Parser parse_block
) {
	Sce_Ast_Node* else_node = allocate_sce_ast_node();
	if (!else_node) return NULL;

	else_node->left = NULL;
	else_node->data.buf = NULL;
	else_node->data.ast_type = E_Sce_Ast_Else;

	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
		int error_code = 0;
		else_node->right = parse_block(&error_code, sce_lexer_token_lists, E_Sce_Ast_Else_Section);
		if (error_code == 0) return else_node;

		Sce_Ast_Node* error_node = allocate_sce_ast_node();
		if (!error_node) return NULL;
		error_node->left = NULL;
		error_node->right = else_node;
		SET_ERROR_NODE(error_node, "error : extpect to '}' after block.");
		return error_node;
	}

	else_node->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	return build_sce_ast_expr_statement(else_node, sce_lexer_token_lists);
}

Sce_Ast_Node* build_sce_ast_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	return build_sce_ast_else_with_parser(sce_lexer_token_lists, build_sce_ast_block_process);
}
Sce_Ast_Node* build_sce_ast_return(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "return")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";")) {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) return NULL;
			left_->left = left_->right = NULL;
			left_->data.buf = NULL;
			left_->data.ast_type = E_Sce_Ast_Return;
			return left_;
		}
		else {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) return NULL;
			left_->left = build_sce_ast_expr_conmma(sce_lexer_token_lists);
			left_->right = NULL;
			if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";")) {
				set_up_sce_ast_node(left_, "error : expect to ';' after expr.", sizeof("error : expect to ';' after expr."), E_Sce_Ast_Error);
				consume_sce_token_lists(sce_lexer_token_lists);
			}
			else{
				left_->data.ast_type = E_Sce_Ast_Return;
				left_->data.buf = NULL;
			}
			return left_;

		}
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_while(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "while")) {
		return build_sce_ast_while_process(sce_lexer_token_lists);
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_while_process(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	Sce_Ast_Node* right_ = allocate_sce_ast_node();
	if (!right_) return NULL;

	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "(")) {
		Sce_Ast_Node* left_ = build_sce_ast_expr_conmma(sce_lexer_token_lists);
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {
			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
				right_->data.ast_type = E_Sce_Ast_While;
				right_->left = left_;
				right_->data.buf = NULL;

				int error_code;
				Sce_Ast_Node* block_ = build_sce_ast_loop_process(&error_code, sce_lexer_token_lists, E_Sce_Ast_While_Section);
				right_->right = block_;
				if (error_code == 0) return right_;
				else {
					Sce_Ast_Node* rleft_ = allocate_sce_ast_node();
					if (!rleft_) return NULL;
					rleft_->left = NULL;
					rleft_->right = right_;
					SET_ERROR_NODE(rleft_, "error : extpect to '}' after block.");
					return rleft_;
				}
			}
			else {
				right_->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);
				right_->left = left_;
				right_->data.ast_type = E_Sce_Ast_While;
				right_->data.buf = NULL;
				return build_sce_ast_expr_statement(right_, sce_lexer_token_lists);
			}
		}
		else {
			right_->left = NULL;
			right_->right = left_;
			SET_ERROR_NODE(right_, "error : extpect to ')' after while condition.");
			return right_;
		}
	}
	SET_ERROR_NODE(right_, "error : extpect to '(' after while.");
	right_->left = NULL;
	right_->right = NULL;
	return right_;
}

static Sce_Ast_Node* create_for_variable(Sce_Lexer_Token_Lists* token_lists) {
		Sce_Lexer_Token* identifier = peek_sce_token_lists(token_lists);
		if (!identifier || identifier->sce_token_type != E_Sce_Lexer_Iden)
			return create_sce_parser_error(identifier ? identifier->line : 0, "error: expected variable name in for loop.");
		Sce_Ast_Node * dst_ = create_sce_ast_node_at(NULL, NULL,
		identifier->sce_token_str.str__, 
		identifier->sce_token_str.index__ + 1, E_Sce_Ast_Var_Decl, identifier->line);
		consume_sce_token_lists(token_lists);
		return dst_;
}
static Sce_Ast_Node* create_for_header_assignment(Sce_Lexer_Token_Lists* token_lists) {
	Sce_Ast_Node* variable = create_for_variable(token_lists);
	if (!variable || is_sce_ast_type(variable, E_Sce_Ast_Error)) return variable;
	
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, "="))
		return variable;

	Sce_Ast_Node* assignment = allocate_sce_ast_node();
	if (!assignment) {
		delete_sce_ast_node(variable);
		return NULL;
	}

	assignment->left = variable;

	assignment->right = build_sce_ast_assigment(token_lists);
	
	assignment->data.ast_type = E_Sce_Ast_Assigment;
	assignment->data.buf = NULL;
	assignment->line = variable->line;
	return assignment;
}

Sce_Ast_Node* build_sce_ast_for(Sce_Lexer_Token_Lists* token_lists) {
			Sce_Lexer_Token* for_token = peek_sce_token_lists(token_lists);
			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Keyword, "for"))
				return NULL;
			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, "("))
				return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected '(' after for.");

			Sce_Ast_Node* initializer = NULL;
			bool declares_variable = expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Keyword, "obj");
			if (declares_variable) {
				initializer = create_for_header_assignment(token_lists);
				if (!initializer || is_sce_ast_type(initializer, E_Sce_Ast_Error)) return initializer;

				Sce_Lexer_Token* in_token = peek_sce_token_lists(token_lists);
				if (in_token && in_token->sce_token_type == E_Sce_Lexer_Iden &&
					simple_strcmp((const char*)in_token->sce_token_str.str__, "in")) {
					consume_sce_token_lists(token_lists);
					Sce_Ast_Node* collection = build_sce_ast_assigment(token_lists);
					if (!collection) {
						delete_sce_ast_node(initializer);
						return create_sce_parser_error(in_token->line, "error: expected array expression after in.");
					}
					if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ")")) {
						delete_sce_ast_node(initializer);
						delete_sce_ast_node(collection);
						return create_sce_parser_error(in_token->line, "error: expected ')' after for-in header.");
					}
					Sce_Ast_Node* body = NULL;
					int error_code = 0;
					if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, "{")) {
						delete_sce_ast_node(initializer);
						delete_sce_ast_node(collection);
						return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected '{' after for-in header.");
					}
					body = build_sce_ast_loop_process(&error_code, token_lists, E_Sce_Ast_While_Section);
					if (error_code != 0) {
						delete_sce_ast_node(initializer);
						delete_sce_ast_node(collection);
						delete_sce_ast_node(body);
						return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected '}' after for-in body.");
					}
					Sce_Ast_Node* loop_body = allocate_sce_ast_node();
					Sce_Ast_Node* loop = allocate_sce_ast_node();
					if (!loop_body || !loop) {
						s_free(loop_body);
						s_free(loop);
						delete_sce_ast_node(initializer);
						delete_sce_ast_node(collection);
						delete_sce_ast_node(body);
						return NULL;
					}
					loop_body->left = collection;
					loop_body->right = body;
					loop_body->data.ast_type = E_Sce_Ast_For_Body;
					loop->left = initializer;
					loop->right = loop_body;
					loop->data.ast_type = E_Sce_Ast_For_In;
					loop->line = for_token ? for_token->line : 0;
					return loop;
				}
			}
			else if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";")) {
				initializer = build_sce_ast_assigment(token_lists);
				if (!initializer || !expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";")) {
					delete_sce_ast_node(initializer);
					return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected ';' after for initializer.");
				}
			}
			else {
				goto parse_for_condition;
			}

			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";")) {
				delete_sce_ast_node(initializer);
				return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected ';' after for initializer.");
			}

		parse_for_condition:;
			Sce_Ast_Node* condition = NULL;
			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";")) {
				condition = build_sce_ast_assigment(token_lists);
				if (!condition || !expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ";")) {
					delete_sce_ast_node(initializer);
					delete_sce_ast_node(condition);
					return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected ';' after for condition.");
				}
			}

			Sce_Ast_Node* step = NULL;
			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ")")) {
				step = build_sce_ast_assigment(token_lists);
				if (!step || !expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ")")) {
					delete_sce_ast_node(initializer);
					delete_sce_ast_node(condition);
					delete_sce_ast_node(step);
					return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected ')' after for step.");
				}
			}

			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, "{")) {
				delete_sce_ast_node(initializer);
				delete_sce_ast_node(condition);
				delete_sce_ast_node(step);
				return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected '{' after for header.");
			}
			int error_code = 0;
			Sce_Ast_Node* body = build_sce_ast_loop_process(&error_code, token_lists, E_Sce_Ast_While_Section);
			if (error_code != 0) {
				delete_sce_ast_node(initializer);
				delete_sce_ast_node(condition);
				delete_sce_ast_node(step);
				delete_sce_ast_node(body);
				return create_sce_parser_error(for_token ? for_token->line : 0, "error: expected '}' after for body.");
			}

			Sce_Ast_Node* loop_body = allocate_sce_ast_node();
			Sce_Ast_Node* clause = allocate_sce_ast_node();
			Sce_Ast_Node* loop = allocate_sce_ast_node();
			if (!loop_body || !clause || !loop) {
				s_free(loop_body);
				s_free(clause);
				s_free(loop);
				delete_sce_ast_node(initializer);
				delete_sce_ast_node(condition);
				delete_sce_ast_node(step);
				delete_sce_ast_node(body);
				return NULL;
			}
			loop_body->left = step;
			loop_body->right = body;
			loop_body->data.ast_type = E_Sce_Ast_For_Body;
			clause->left = condition;
			clause->right = loop_body;
			clause->data.ast_type = E_Sce_Ast_For_Clause;
			loop->left = initializer;
			loop->right = clause;
			loop->data.ast_type = E_Sce_Ast_For;
			loop->line = for_token ? for_token->line : 0;
			return loop;
}

static Sce_Ast_Node* build_sce_ast_if_else_with_parser(
	Sce_Lexer_Token_Lists* sce_lexer_token_lists,
	Sce_Ast_Type if_else_type,
	Sce_Ast_Block_Parser parse_block
) {
	Sce_Ast_Node* if_node = allocate_sce_ast_node();
	if (!if_node) return NULL;

	if_node->left = NULL;
	if_node->right = NULL;
	if_node->data.buf = NULL;
	if_node->data.ast_type = if_else_type;

	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "(")) {
		SET_ERROR_NODE(if_node, "error : extpect to '(' after if.");
		return if_node;
	}

	if_node->left = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {
		if_node->right = if_node->left;
		if_node->left = NULL;
		SET_ERROR_NODE(if_node, "error : extpect to ')' after if condition.");
		return if_node;
	}

	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
		int error_code = 0;
		if_node->right = parse_block(
			&error_code,
			sce_lexer_token_lists,
			if_else_type == E_Sce_Ast_If ? E_Sce_Ast_If_Section : E_Sce_Ast_Else_If_Section
		);
		if (error_code == 0) return if_node;

		Sce_Ast_Node* error_node = allocate_sce_ast_node();
		if (!error_node) return NULL;
		error_node->left = NULL;
		error_node->right = if_node;
		SET_ERROR_NODE(error_node, "error : extpect to '}' after block.");
		return error_node;
	}

	if_node->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);
	return build_sce_ast_expr_statement(if_node, sce_lexer_token_lists);
}

Sce_Ast_Node* build_sce_ast_loop_in_if_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type if_else_type) {
	return build_sce_ast_if_else_with_parser(sce_lexer_token_lists, if_else_type, build_sce_ast_loop_process);
}

Sce_Ast_Node* build_sce_ast_loop_in_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	return build_sce_ast_else_with_parser(sce_lexer_token_lists, build_sce_ast_loop_process);
}

Sce_Ast_Node* build_sce_ast_if_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type if_else_type) {
	return build_sce_ast_if_else_with_parser(sce_lexer_token_lists, if_else_type, build_sce_ast_block_process);
}

Sce_Ast_Node* build_sce_ast_base_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	return build_sce_ast_else_with_parser(sce_lexer_token_lists, build_sce_ast_base_block_process);
}
Sce_Ast_Node* build_sce_ast_base_if_else(Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type if_else_type) {
	return build_sce_ast_if_else_with_parser(sce_lexer_token_lists, if_else_type, build_sce_ast_base_block_process);
}
Sce_Ast_Node* build_sce_ast_loop_in_if(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) {
		return build_sce_ast_loop_in_if_else(sce_lexer_token_lists, E_Sce_Ast_If);
	}
	else if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "else")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) return build_sce_ast_loop_in_if_else(sce_lexer_token_lists, E_Sce_Ast_Else_If);
		return build_sce_ast_loop_in_else(sce_lexer_token_lists);
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_if(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) {
		return build_sce_ast_if_else(sce_lexer_token_lists, E_Sce_Ast_If);
	}
	else if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "else")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) return build_sce_ast_if_else(sce_lexer_token_lists, E_Sce_Ast_Else_If); 
		return build_sce_ast_else (sce_lexer_token_lists);
	}
	return NULL;
}

Sce_Ast_Node* build_sce_ast_base_if(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) {
		return build_sce_ast_base_if_else(sce_lexer_token_lists, E_Sce_Ast_If);
	}
	else if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "else")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "if")) return build_sce_ast_if_else(sce_lexer_token_lists, E_Sce_Ast_Else_If);
		return build_sce_ast_base_else(sce_lexer_token_lists);
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_base_bytecode_keyword(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "__bytecode__")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
			int error_code = 0;
			Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
			if(sce_lexer_token->sce_token_type != E_Sce_Lexer_Str_Literal){
				left_->left = left_->right = NULL;
				set_up_sce_ast_node(left_, "error : expect to strings after {.", sizeof("error : expect to strings after {"), E_Sce_Ast_Error);
				return left_;
			}
			set_up_sce_ast_node(left_, sce_lexer_token->sce_token_str.str__, sce_lexer_token->sce_token_str.index__, E_Sce_Ast_Bytecode_Section);
			consume_sce_token_lists(sce_lexer_token_lists);
			if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "}")) {
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) {
					delete_sce_ast_node(left_);
					return NULL;
				}
				set_up_sce_ast_node(right_, "error : expect to '}' after block.", sizeof("error : expect to '}' after block."), E_Sce_Ast_Error);
				right_->left = NULL;
				right_->right = left_;
				return right_;
			}
			return left_;
		}
		else {
			delete_sce_ast_node(left_);
			return create_sce_parser_error(peek_sce_token_lists(sce_lexer_token_lists)->line,
				"error: expect '{' after __bytecode__.");
		}
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_base_keyword(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "obj")) {
		return build_sce_ast_iden_decl(sce_lexer_token_lists);
	}

	return NULL;
}

Sce_Ast_Node* build_sce_ast_loop_in_keyword(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	if ((left_ = build_sce_ast_base_keyword(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_base_bytecode_keyword(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_loop_in_if(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_while(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_for(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_switch(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_all_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_call_section_statement(sce_lexer_token_lists))) return left_;

	return NULL;
}

Sce_Ast_Node* build_sce_ast_keyword(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	if ((left_ = build_sce_ast_base_keyword(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_base_bytecode_keyword(sce_lexer_token_lists))) return left_;

	if ((left_ = build_sce_ast_if(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_while(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_for(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_switch(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_all_break(sce_lexer_token_lists))) return left_;
	if ((left_ = build_sce_ast_call_section_statement(sce_lexer_token_lists))) return left_;

	return NULL;
}

static bool token_is(Sce_Lexer_Token* token, Sce_Lexer_Type type, const char* text) {
	return token && token->sce_token_type == type &&
		simple_strcmp((const char*)token->sce_token_str.str__, text);
}

static Sce_Ast_Node* create_sce_parser_error(uint32_t line, const char* message) {
	Sce_Ast_Node* error = create_sce_ast_node_at(
		NULL,
		NULL,
		(void*)message,
		strlen(message) + 1,
		E_Sce_Ast_Error,
		line
	);
	return error;
}

Sce_Ast_Node* build_sce_ast_switch(Sce_Lexer_Token_Lists* token_lists) {
	Sce_Lexer_Token* keyword = peek_sce_token_lists(token_lists);
	if (!token_is(keyword, E_Sce_Lexer_Keyword, "switch")) return NULL;
	consume_sce_token_lists(token_lists);

	Sce_Ast_Node* node = allocate_sce_ast_node();
	if (!node) return NULL;
	node->data.ast_type = E_Sce_Ast_Switch;
	node->line = keyword->line;
	

	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, "(")) {
		delete_sce_ast_node(node);
		return create_sce_parser_error(keyword->line, "error: expect '(' after switch.");
	}
	node->left = build_sce_ast_expr_conmma(token_lists);
	if (!node->left ||
		!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, ")")) {
		delete_sce_ast_node(node);
		return create_sce_parser_error(keyword->line, "error: expect ')' after switch expression.");
	}
	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Punchcute, "{")) {
		delete_sce_ast_node(node);
		return create_sce_parser_error(keyword->line, "error: expect '{' after switch expression.");
	}

	Sce_Ast_Node* case_tail = NULL;
	bool has_default = false;
	while (token_lists->token_index < token_lists->token_size) {
		Sce_Lexer_Token* token = peek_sce_token_lists(token_lists);
		if (token_is(token, E_Sce_Lexer_Punchcute, "}")) {
			consume_sce_token_lists(token_lists);
			return node;
		}

		bool is_case = token_is(token, E_Sce_Lexer_Keyword, "case");
		bool is_default = token_is(token, E_Sce_Lexer_Keyword, "default");
		if (!is_case && !is_default) {
			delete_sce_ast_node(node);
			return create_sce_parser_error(token ? token->line : keyword->line, "error: expect 'case' or 'default' in switch.");
		}
		if (is_default && has_default) {
			delete_sce_ast_node(node);
			return create_sce_parser_error(token->line, "error: duplicate default label in switch.");
		}

		consume_sce_token_lists(token_lists);
		Sce_Ast_Node* switch_case = allocate_sce_ast_node();
		if (!switch_case) {
			delete_sce_ast_node(node);
			return NULL;
		}
		switch_case->data.ast_type = is_case ? E_Sce_Ast_Switch_Case : E_Sce_Ast_Switch_Default;
		switch_case->line = token->line;
		if (is_case) {
			Sce_Ast_Node* value_tail = NULL;
			do {
				Sce_Ast_Node* value = build_sce_ast_assigment(token_lists);
				if (!value) {
					delete_sce_ast_node(switch_case);
					delete_sce_ast_node(node);
					return create_sce_parser_error(token->line, "error: expect a value after 'case'.");
				}
				Sce_Ast_Node* value_item = allocate_sce_ast_node();
				if (!value_item) {
					delete_sce_ast_node(value);
					delete_sce_ast_node(switch_case);
					delete_sce_ast_node(node);
					return NULL;
				}
				value_item->right = value;
				value_item->data.ast_type = E_Sce_Ast_Switch_Case_Value;
				if (value_tail) value_tail->left = value_item;
				else switch_case->left = value_item;
				value_tail = value_item;
			} while (expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, ","));

			if (!switch_case->left) {
				delete_sce_ast_node(switch_case);
				delete_sce_ast_node(node);
				return create_sce_parser_error(token->line, "error: expect a value after 'case'.");
			}
		}
		else {
			has_default = true;
		}
		if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, ":")) {
			delete_sce_ast_node(switch_case);
			delete_sce_ast_node(node);
			return create_sce_parser_error(token->line, "error: expect ':' after switch label.");
		}

		Sce_Ast_Node* statement_tail = NULL;
		while (token_lists->token_index < token_lists->token_size) {
			Sce_Lexer_Token* next = peek_sce_token_lists(token_lists);
			if (token_is(next, E_Sce_Lexer_Punchcute, "}") ||
				token_is(next, E_Sce_Lexer_Keyword, "case") ||
				token_is(next, E_Sce_Lexer_Keyword, "default"))
				break;

			uint32_t previous_index = token_lists->token_index;
			Sce_Ast_Node* statement = build_sce_ast_statement(token_lists);
			if (!statement || token_lists->token_index == previous_index) {
				delete_sce_ast_node(statement);
				delete_sce_ast_node(switch_case);
				delete_sce_ast_node(node);
				return create_sce_parser_error(next ? next->line : token->line, "error: invalid statement in switch case.");
			}
			Sce_Ast_Node* statement_item = allocate_sce_ast_node();
			if (!statement_item) {
				delete_sce_ast_node(statement);
				delete_sce_ast_node(switch_case);
				delete_sce_ast_node(node);
				return NULL;
			}
			statement_item->right = statement;
			statement_item->data.ast_type = E_Sce_Ast_Switch_Statement;
			if (statement_tail) statement_tail->left = statement_item;
			else switch_case->right = statement_item;
			statement_tail = statement_item;
		}

		Sce_Ast_Node* case_item = allocate_sce_ast_node();
		if (!case_item) {
			delete_sce_ast_node(switch_case);
			delete_sce_ast_node(node);
			return NULL;
		}
		case_item->right = switch_case;
		case_item->data.ast_type = E_Sce_Ast_Switch_Case_List;
		if (case_tail) case_tail->left = case_item;
		else node->right = case_item;
		case_tail = case_item;
	}

	delete_sce_ast_node(node);
	return create_sce_parser_error(keyword->line, "error: expect '}' after switch body.");
}

Sce_Ast_Node* build_sce_ast_name_meta(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (!expect_advance_consume_sce_token_lists(
		sce_lexer_token_lists, E_Sce_Lexer_Operator, ":"))
		return NULL;

	Sce_Lexer_Token* meta_token = peek_sce_token_lists(sce_lexer_token_lists);
	Sce_Ast_Node* meta = allocate_sce_ast_node();
	if (!meta) return NULL;
	meta->left = NULL;
	meta->right = NULL;
	meta->line = meta_token ? meta_token->line : 0;

	if (expect_advance_consume_sce_token_lists(
		sce_lexer_token_lists, E_Sce_Lexer_Keyword, "repeat")) {
		meta->data.ast_type = E_Sce_Ast_Name_Repeat;
		if (expect_advance_consume_sce_token_lists(
			sce_lexer_token_lists, E_Sce_Lexer_Operator, "=")) {
			meta->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);
			if (!meta->right) {
				delete_sce_ast_node(meta);
				return create_sce_parser_error(
					meta_token ? meta_token->line : 0,
					"error: expect a repeat count after '='.");
			}
		}
		return meta;
	}

	if (expect_advance_consume_sce_token_lists(
		sce_lexer_token_lists, E_Sce_Lexer_Keyword, "once")) {
		meta->data.ast_type = E_Sce_Ast_Name_Once;
		return meta;
	}

	set_up_sce_ast_node(meta, "error: expect 'repeat' or 'once' after ':'.",
		sizeof("error: expect 'repeat' or 'once' after ':'."), E_Sce_Ast_Error);
	return meta;
}
Sce_Lexer_Token* build_sce_ast_using_name(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Lexer_Token* now_token = peek_sce_token_lists(sce_lexer_token_lists);
	if (!now_token) return NULL;
	switch (now_token->sce_token_type) {
	case E_Sce_Lexer_Str_Literal:
		return now_token;
		break;
	default:
		break;
	}
	return NULL;
}

Sce_Ast_Node* build_sce_ast_using_event(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "<")) return NULL;
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	
	set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Using_User_Event);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")) {
		left_->right = NULL;
		return left_;
	}

	Sce_Lexer_Token * l_ = build_sce_ast_using_name(sce_lexer_token_lists);

	set_up_sce_ast_node(left_, l_->sce_token_str.str__, l_->sce_token_str.index__ + 1, E_Sce_Ast_Using_User_Event);
	consume_sce_token_lists(sce_lexer_token_lists);
	
	Sce_Ast_Node* tail_ = left_;
	while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ",")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")) {
			return left_;
		}
		Sce_Lexer_Token * l_ = build_sce_ast_using_name(sce_lexer_token_lists);
		if(!l_) {
			consume_sce_token_lists(sce_lexer_token_lists);
			break;
		}
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)return left_;
		tail_->left = right_;
		right_->left = NULL;
		right_->right = NULL;
		set_up_sce_ast_node(right_, l_->sce_token_str.str__, l_->sce_token_str.index__ + 1, E_Sce_Ast_Using_User_Event);
		consume_sce_token_lists(sce_lexer_token_lists);
		tail_ = right_;
	}
	static const uint8_t error_array[] = "error : expect to '>'.";
	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")){
		set_up_sce_ast_node(left_, error_array, sizeof(error_array), E_Sce_Ast_Error);
		consume_sce_token_lists(sce_lexer_token_lists);
	}

	return left_;
}

Sce_Ast_Node* build_sce_ast_using_dl_sys(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "<")) return NULL;
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	
	set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Using_Dynamic_Link);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")) {
		left_->right = NULL;
		return left_;
	}

	Sce_Lexer_Token * l_ = build_sce_ast_using_name(sce_lexer_token_lists);

	set_up_sce_ast_node(left_, l_->sce_token_str.str__, l_->sce_token_str.index__ + 1, E_Sce_Ast_Using_Dynamic_Link);
	consume_sce_token_lists(sce_lexer_token_lists);
	
	Sce_Ast_Node* tail_ = left_;
	while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ",")) {
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")) {
			return left_;
		}
		Sce_Lexer_Token * l_ = build_sce_ast_using_name(sce_lexer_token_lists);
		if(!l_) {
			consume_sce_token_lists(sce_lexer_token_lists);
			break;
		}
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)return left_;
		tail_->left = right_;
		right_->left = NULL;
		right_->right = NULL;
		set_up_sce_ast_node(right_, l_->sce_token_str.str__, l_->sce_token_str.index__ + 1, E_Sce_Ast_Using_User_Event);
		consume_sce_token_lists(sce_lexer_token_lists);
		tail_ = right_;
	}
	static const uint8_t error_array[] = "error : expect to '>'.";
	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ">")){
		set_up_sce_ast_node(left_, error_array, sizeof(error_array), E_Sce_Ast_Error);
		consume_sce_token_lists(sce_lexer_token_lists);
	}

	return left_;
}

Sce_Ast_Node* build_sce_ast_using(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "::")) return NULL;
	Sce_Lexer_Token* now_token = peek_sce_token_lists(sce_lexer_token_lists);
	if (!now_token) return NULL;
	if (now_token->sce_token_type != E_Sce_Lexer_Iden) return NULL;
	if (simple_strcmp("event", now_token->sce_token_str.str__)) {
		consume_sce_token_lists(sce_lexer_token_lists);
		Sce_Ast_Node* left_ = build_sce_ast_using_event(sce_lexer_token_lists);
		if (!left_) {
			consume_sce_token_lists(sce_lexer_token_lists);
			return NULL;
		}
		return left_;
	}
	if (simple_strcmp("dl_sys", now_token->sce_token_str.str__)) {
		consume_sce_token_lists(sce_lexer_token_lists);
		Sce_Ast_Node* left_ = build_sce_ast_using_dl_sys(sce_lexer_token_lists);
		if (!left_) {
			consume_sce_token_lists(sce_lexer_token_lists);
			return NULL;
		}
		return left_;
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_toplevel_keyword(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "obj")) {
		return build_sce_ast_iden_decl(sce_lexer_token_lists);
	}
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "__bytecode__")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
			int error_code = 0;
			Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
			if(sce_lexer_token->sce_token_type != E_Sce_Lexer_Str_Literal){
				left_->left = left_->right = NULL;
				set_up_sce_ast_node(left_, "error : expect to strings after {.", sizeof("error : expect to strings after {"), E_Sce_Ast_Error);
				return left_;
			}
			set_up_sce_ast_node(left_, sce_lexer_token->sce_token_str.str__, sce_lexer_token->sce_token_str.index__, E_Sce_Ast_Bytecode_Section);
			consume_sce_token_lists(sce_lexer_token_lists);
			if (error_code != 0) {
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) {
					delete_sce_ast_node(left_);
					return NULL;
				}
				set_up_sce_ast_node(right_, "error : expect to '}' after block.", sizeof("error : expect to '}' after block."), E_Sce_Ast_Error);
				right_->left = NULL;
				right_->right = left_;
				return right_;
			}
			return left_;
		}
		else {
			delete_sce_ast_node(left_);
			return create_sce_parser_error(peek_sce_token_lists(sce_lexer_token_lists)->line,
				"error: expect '{' after __bytecode__.");
		}
	}
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "name")) {
		Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
		if (!sce_lexer_token) return NULL;
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		set_up_sce_ast_node(left_, sce_lexer_token->sce_token_str.str__, sce_lexer_token->sce_token_str.index__ + 1, E_Sce_Ast_Name_Statement_Decl);
		left_->line = sce_lexer_token->line;

		consume_sce_token_lists(sce_lexer_token_lists);
		left_->left = build_sce_ast_name_meta(sce_lexer_token_lists);
		if (left_->left && is_sce_ast_type(left_->left, E_Sce_Ast_Error)) {
			Sce_Ast_Node* meta_error = left_->left;
			left_->left = NULL;
			delete_sce_ast_node(left_);
			return meta_error;
		}
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
			int error_code = 0;
			Sce_Ast_Node* block_ = build_sce_ast_name_statement(&error_code, sce_lexer_token_lists);
			left_->right = block_;
			if (error_code != 0) {
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) {
					delete_sce_ast_node(left_);
					return NULL;
				}
				set_up_sce_ast_node(right_, "error : expect to '}' after block.", sizeof("error : expect to '}' after block."), E_Sce_Ast_Error);
				right_->left = NULL;
				right_->right = left_;
				return right_;
			}
			return left_;
		}
		else {
			delete_sce_ast_node(left_);
			return create_sce_parser_error(sce_lexer_token->line,
				"error: expect '{' after name declaration.");
		}
	}
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "using")) {
		Sce_Ast_Node * left_ = build_sce_ast_using(sce_lexer_token_lists);
		
		if (!left_) return NULL;

		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";")) {

			return left_;
		}
		else {

			Sce_Ast_Node * right_ = allocate_sce_ast_node();
			if(!right_) return NULL;
			right_->left = right_;
			right_->right = left_;
			set_up_sce_ast_node(right_, "error : expect to ';' after expr.", sizeof("error : expect to ';' after expr."), E_Sce_Ast_Error);
			
			consume_sce_token_lists(sce_lexer_token_lists);

			return right_;
		}
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_name_statement(int* error_code, Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* block_ = allocate_sce_ast_node();
	Sce_Ast_Node* dst_ = block_;
	if (!block_) return NULL;
	block_->data.ast_type = E_Sce_Ast_Name_Statement;
	block_->data.buf = NULL;
	block_->left = NULL;
	block_->right = NULL;
	uint8_t has_section = 0x0;

	Sce_Ast_Node* field_expr_ = NULL;
	Sce_Ast_Node* field_expr_tail_ = NULL;
	while ((*error_code = get_end_block_process(sce_lexer_token_lists)) > 0) {

		Sce_Ast_Node* right_ = NULL;
		if (block_->right) {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) break;
			right_ = build_sce_ast_name_field_statement(sce_lexer_token_lists);
			if (right_ && is_sce_ast_type(right_, E_Sce_Ast_Expr)) {
				if (!field_expr_tail_) {
					field_expr_tail_ = left_;
					field_expr_tail_->left = NULL;
					field_expr_tail_->right = right_;
					field_expr_tail_->data.ast_type = E_Sce_Ast_Name_Statement;
					field_expr_tail_->data.buf = NULL;
					field_expr_ = field_expr_tail_;
				}
				else {
					left_->data.ast_type = E_Sce_Ast_Name_Statement;
					left_->data.buf = NULL;
					left_->right = right_;
					left_->left = NULL;
					field_expr_tail_->left = left_;
					field_expr_tail_ = left_;
				}
			}
			else {
				left_->left = NULL;
				left_->right = right_;

				left_->data.buf = NULL;
				left_->data.ast_type = E_Sce_Ast_Name_Statement;
				block_->left = left_;
				block_ = left_;
			}
		}
		else {
			block_->right = build_sce_ast_name_field_statement(sce_lexer_token_lists);
			right_ = block_->right;
		}
		if (right_) {
			if (right_->data.ast_type == E_Sce_Ast_Start_Section_Decl) {
				if (has_section & (1 << 0)) {
					set_up_sce_ast_node(block_, "error : redefined start section.", sizeof("error : redefined start section."), E_Sce_Ast_Error);
					break;
				}
				has_section |= 1 << 0;
			}
			else if (right_->data.ast_type == E_Sce_Ast_End_Section_Decl) {
				if (has_section & (1 << 1)) {

					set_up_sce_ast_node(block_, "error : redefined end section.", sizeof("error : redefined end section."), E_Sce_Ast_Error);
					break;
				}

				has_section |= 1 << 1;
			}
			else if (right_->data.ast_type == E_Sce_Ast_Main_Section_Decl) {
				if (has_section & (1 << 2)) {

					set_up_sce_ast_node(block_, "error : redefined main section.", sizeof("error : redefined main section."), E_Sce_Ast_Error);
					break;
				}

				has_section |= 1 << 2;
			}
		}
	}
	if (field_expr_) {
		if (dst_->right && is_sce_ast_type(dst_->right, E_Sce_Ast_Expr)) {
			Sce_Ast_Node* now_ = dst_;
			dst_ = dst_->left;
			now_->left = field_expr_;
			field_expr_ = now_;

		}
		field_expr_tail_->left = dst_;
		dst_ = field_expr_;
	}

	return dst_;
}
Sce_Ast_Node* build_sce_ast_name_field_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "obj")) return build_sce_ast_iden_decl(sce_lexer_token_lists);
	Sce_Ast_Node* left_ = build_sce_ast_section_statement(sce_lexer_token_lists);

	if (left_) return left_;
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";"))	return build_sce_ast_null_statement(sce_lexer_token_lists);
	consume_sce_token_lists(sce_lexer_token_lists);
	return NULL;
}
Sce_Ast_Node* build_sce_ast_call_section_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "exit")) return build_sce_ast_call_section(E_Sce_Ast_Exit_Call_Section, sce_lexer_token_lists);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "start")) return build_sce_ast_call_section(E_Sce_Ast_Start_Call_Section, sce_lexer_token_lists);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "main")) return build_sce_ast_call_section(E_Sce_Ast_Main_Call_Section, sce_lexer_token_lists);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "end")) return build_sce_ast_call_section(E_Sce_Ast_End_Call_Section, sce_lexer_token_lists);
	return NULL;
}
Sce_Ast_Node* build_sce_ast_call_section(Sce_Ast_Type sce_ast_call_section_type, Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ";")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		left_->left = NULL;
		left_->right = NULL;
		left_->data.ast_type = sce_ast_call_section_type;
		left_->data.buf = NULL;
		return left_;
	}
	else {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		left_->left = NULL;
		left_->right = NULL;
		set_up_sce_ast_node(left_, "error : extpect to ';' after block.", sizeof("error : extpect to ';' after block."), E_Sce_Ast_Error);
		return left_;
	}
}

Sce_Ast_Node* build_sce_ast_section_statement(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "start"))
		return build_sce_ast_block(E_Sce_Ast_Start_Section_Decl, sce_lexer_token_lists);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "end"))
		return build_sce_ast_block(E_Sce_Ast_End_Section_Decl, sce_lexer_token_lists);
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "main"))
		return build_sce_ast_block(E_Sce_Ast_Main_Section_Decl, sce_lexer_token_lists);
	return NULL;
}

Sce_Ast_Node* build_sce_ast_block(Sce_Ast_Type sce_ast_section_type, Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
		int error_code = 0;
		Sce_Ast_Node* block_ = build_sce_ast_block_process(&error_code, sce_lexer_token_lists, sce_ast_section_type);
		if (error_code == 0) return block_;
		else {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) return NULL;
			left_->left = NULL;
			left_->right = block_;
			set_up_sce_ast_node(left_, "error : extpect to '}' after block.", sizeof("error : extpect to '}' after block."), E_Sce_Ast_Error);
			return left_;
		}
	}
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	left_->right = NULL;
	set_up_sce_ast_node(left_, "error : extpect to '{' or ';' after block.", sizeof("error : extpect to '{' or ';' after block."), E_Sce_Ast_Error);
	return left_;
}

Sce_Ast_Node* build_sce_ast_base_block(Sce_Ast_Type sce_ast_section_type, Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
		int error_code = 0;
		Sce_Ast_Node* block_ = build_sce_ast_base_block_process(&error_code, sce_lexer_token_lists, sce_ast_section_type);
		if (error_code == 0) return block_;
		else {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) return NULL;
			left_->left = NULL;
			left_->right = block_;
			set_up_sce_ast_node(left_, "error : extpect to '}' after block.", sizeof("error : extpect to '}' after block."), E_Sce_Ast_Error);
			return left_;
		}
	}
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	left_->right = NULL;
	set_up_sce_ast_node(left_, "error : extpect to '{' or ';' after block.", sizeof("error : extpect to '{' or ';' after block."), E_Sce_Ast_Error);
	return left_;
}

Sce_Ast_Node* build_sce_ast_loop_process(int* error_code, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type sce_ast_block_type) {
	Sce_Ast_Node* block_ = allocate_sce_ast_node();
	Sce_Ast_Node* dst_ = block_;
	if (!block_) return NULL;
	block_->data.ast_type = sce_ast_block_type;
	block_->data.buf = NULL;
	block_->left = NULL;
	block_->right = NULL;
	while ((*error_code = get_end_block_process(sce_lexer_token_lists)) > 0) {
		if (block_->right) {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) break;
			Sce_Ast_Node* right_ = build_sce_ast_loop_in_statement(sce_lexer_token_lists);
			left_->left = NULL;
			left_->right = right_;

			left_->data.buf = NULL;
			left_->data.ast_type = sce_ast_block_type;
			block_->left = left_;
			block_ = left_;
		}
		else {
			block_->right = build_sce_ast_loop_in_statement(sce_lexer_token_lists);
		}
	}
	return dst_;
}
Sce_Ast_Node* build_sce_ast_block_process(int* error_code, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type sce_ast_block_type) {
	Sce_Ast_Node* block_ = allocate_sce_ast_node();
	Sce_Ast_Node* dst_ = block_;
	if (!block_) return NULL;
	block_->data.ast_type = sce_ast_block_type;
	block_->data.buf = NULL;
	block_->left = NULL;
	block_->right = NULL;
	while ((*error_code = get_end_block_process(sce_lexer_token_lists)) > 0) {
		if (block_->right) {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) break;
			Sce_Ast_Node* right_ = build_sce_ast_statement(sce_lexer_token_lists);
			left_->left = NULL;
			left_->right = right_;

			left_->data.buf = NULL;
			left_->data.ast_type = sce_ast_block_type;
			block_->left = left_;
			block_ = left_;
		}
		else {
			block_->right = build_sce_ast_statement(sce_lexer_token_lists);
		}
	}
	return dst_;
}

Sce_Ast_Node* build_sce_ast_base_block_process(int* error_code, Sce_Lexer_Token_Lists* sce_lexer_token_lists, Sce_Ast_Type sce_ast_block_type) {
	Sce_Ast_Node* block_ = allocate_sce_ast_node();
	Sce_Ast_Node* dst_ = block_;

	if (!block_) return NULL;
	block_->data.ast_type = sce_ast_block_type;
	block_->data.buf = NULL;
	block_->left = NULL;
	block_->right = NULL;
	while ((*error_code = get_end_block_process(sce_lexer_token_lists)) > 0) {
		if (block_->right) {
			Sce_Ast_Node* left_ = allocate_sce_ast_node();
			if (!left_) break;
			Sce_Ast_Node* right_ = build_sce_ast_base_statement(sce_lexer_token_lists);
			left_->left = NULL;
			left_->right = right_;

			left_->data.buf = NULL;
			left_->data.ast_type = sce_ast_block_type;
			block_->left = left_;
			block_ = left_;
		}
		else {
			block_->right = build_sce_ast_base_statement(sce_lexer_token_lists);
		}
	}
	return dst_;
}

Sce_Ast_Node* build_sce_ast_function_args(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_ = NULL;
	Sce_Ast_Node* dst_ = NULL;
	do {
		if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "obj")) break;
		Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
		if (!sce_lexer_token)break;

		if (sce_lexer_token->sce_token_type == E_Sce_Lexer_Iden) {
			if (left_) {
				Sce_Ast_Node* right_;
				right_ = allocate_sce_ast_node();
				if (!right_) break;
				right_->left = right_->right = NULL;
				left_->left = right_;
				set_up_sce_ast_node(right_, sce_lexer_token->sce_token_str.str__, sce_lexer_token->sce_token_str.index__ + 1, E_Sce_Ast_Parameter_Args_Decl);
				right_->line = sce_lexer_token->line;
				left_ = right_;
			}
			else {

				left_ = allocate_sce_ast_node();
				if (!left_) break;
				left_->left = left_->right = NULL;
				set_up_sce_ast_node(left_, sce_lexer_token->sce_token_str.str__, sce_lexer_token->sce_token_str.index__ + 1, E_Sce_Ast_Parameter_Args_Decl);
				left_->line = sce_lexer_token->line;
				dst_ = left_;
			}
			consume_sce_token_lists(sce_lexer_token_lists);

		}
		else {
			Sce_Ast_Node* right_;
			right_ = allocate_sce_ast_node();
			if (!right_) break;
			right_->left = dst_;
			right_->right = NULL;
			set_up_sce_ast_node(right_, "error : expect to iden after parameter obj.", sizeof("error : expect to iden after parameter obj."), E_Sce_Ast_Error);
			dst_ = right_;
			break;
		}
	} while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, ","));

	return dst_;
}

Sce_Ast_Node* build_sce_ast_iden_decl(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
	if (!sce_lexer_token) return NULL;
	left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	if (sce_lexer_token->sce_token_type == E_Sce_Lexer_Iden) {

		left_->data.buf = (uint8_t*)dupalloc(sce_lexer_token->sce_token_str.str__, sizeof(uint8_t) * (sce_lexer_token->sce_token_str.index__ + 1));

		left_->line = sce_lexer_token->line;
		consume_sce_token_lists(sce_lexer_token_lists);
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "=")) {
			left_->left = left_->right = NULL;
			left_->data.ast_type = E_Sce_Ast_Var_Decl;
			Sce_Ast_Node* right_ = allocate_sce_ast_node();
			if (!right_) return left_;
			set_up_sce_ast_node(right_, NULL, 0, E_Sce_Ast_Assigment);
			right_->left = left_;
			right_->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);

			left_ = right_;
		}
		else if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "(")) {
			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {
				left_->left = left_->right = NULL;
			}
			else {

				left_->right = build_sce_ast_function_args(sce_lexer_token_lists);

				if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {

					Sce_Ast_Node* right_ = allocate_sce_ast_node();
					if (!right_) return left_;
					right_->left = left_;
					right_->right = NULL;
					set_up_sce_ast_node(right_, "error : extpect to ')' after block.", sizeof("error : extpect to ')' after block."), E_Sce_Ast_Error);
					return right_;
				}
			}
			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "ope")) {
				Sce_Lexer_Token * lt_ = peek_sce_token_lists(sce_lexer_token_lists);
				
				if(lt_->sce_token_type != E_Sce_Lexer_Operator){
					set_up_sce_ast_node(left_, "error : extpect to '}' after block.", sizeof("error : extpect to operator after ope keyword."), E_Sce_Ast_Error);
					return left_;
				}
				Sce_Ast_Node * dst_ = allocate_sce_ast_node();
						if(!dst_) return left_;
				left_->data.ast_type = E_Sce_Ast_Function_Decl;
						
				dst_->left = left_;
				dst_->left->line = lt_->line;
				dst_->right = NULL;

				set_up_sce_ast_node(dst_, lt_->sce_token_str.str__, lt_->sce_token_str.index__ + 1, E_Sce_Ast_Ope_Function_Decl);

				consume_sce_token_lists(sce_lexer_token_lists);

				if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
					int error_code = 0;
					Sce_Ast_Node* block_ = build_sce_ast_base_block_process(&error_code, sce_lexer_token_lists, E_Sce_Ast_Modules_Statement);
					if (error_code == 0) {
						left_->left = block_;
						return dst_;
					}
					else {
						Sce_Ast_Node* right_ = allocate_sce_ast_node();
						if (!right_) return NULL;
						right_->left = dst_;
						right_->right = block_;
						set_up_sce_ast_node(right_, "error : extpect to '}' after block.", sizeof("error : extpect to '}' after block."), E_Sce_Ast_Error);
						return dst_;
					}
				}
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) return NULL;
				right_->left = dst_;
				right_->right = NULL;
				set_up_sce_ast_node(right_, "error : extpect to '{' or ';' after block.", sizeof("error : extpect to '{' or ';' after block."), E_Sce_Ast_Error);
				return dst_;
			}
			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Keyword, "link")) {
				left_->data.ast_type = E_Sce_Ast_Function_Link;
				left_->left = build_sce_ast_memebers(sce_lexer_token_lists);
				if (!expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ";")) {
					Sce_Ast_Node* right_ = allocate_sce_ast_node();
					
					right_->left = left_;
					right_->right = NULL;
					set_up_sce_ast_node(left_, "error : expect to ';' after expr.", sizeof("error : expect to ';' after expr."), E_Sce_Ast_Error);
					consume_sce_token_lists(sce_lexer_token_lists);
					left_ = right_;
				}
				return left_;
			}
				left_->data.ast_type = E_Sce_Ast_Function_Decl;
				if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
					int error_code = 0;
					Sce_Ast_Node* block_ = build_sce_ast_base_block_process(&error_code, sce_lexer_token_lists, E_Sce_Ast_Modules_Statement);

					if (error_code == 0) {
						left_->left = block_;
						return left_;
					}
					else {
						Sce_Ast_Node* right_ = allocate_sce_ast_node();
						if (!right_) return NULL;
						right_->left = left_;
						right_->right = block_;
						set_up_sce_ast_node(right_, "error : extpect to '}' after block.", sizeof("error : extpect to '}' after block."), E_Sce_Ast_Error);
						return right_;
					}
				}
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) return NULL;
				right_->left = left_;
				right_->right = NULL;
				set_up_sce_ast_node(right_, "error : extpect to '{' or ';' after block.", sizeof("error : extpect to '{' or ';' after block."), E_Sce_Ast_Error);
				return right_;
		}
		else {
			left_->left = left_->right = NULL;

			left_->data.ast_type = E_Sce_Ast_Var_Decl;
		}
	}
	else {
		set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_NULL);
		left_->left = left_->right = NULL;
	}
	return build_sce_ast_expr_statement(left_, sce_lexer_token_lists);
}

Sce_Ast_Node* build_sce_ast_instance_obj_hepler(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_;
	Sce_Lexer_Token* sce_lexer_token = peek_sce_token_lists(sce_lexer_token_lists);
	if (!sce_lexer_token) return NULL;
	left_ = allocate_sce_ast_node();
	if (!left_) return NULL;

	if (sce_lexer_token->sce_token_type == E_Sce_Lexer_Iden) {
		left_->data.buf = (uint8_t*)dupalloc(sce_lexer_token->sce_token_str.str__, sizeof(uint8_t) * (sce_lexer_token->sce_token_str.index__ + 1));
		left_->line = sce_lexer_token->line;
		consume_sce_token_lists(sce_lexer_token_lists);
		
		left_->data.ast_type = E_Sce_Ast_Instance_Obj;
		if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "{")) {
			int error_code = 0;
			Sce_Ast_Node* block_ = build_sce_ast_base_block_process(&error_code, sce_lexer_token_lists, E_Sce_Ast_Instance_Parameter);
			if (error_code == 0) {
				left_->left = block_;
				return left_;
			}
			else {
				Sce_Ast_Node* right_ = allocate_sce_ast_node();
				if (!right_) return NULL;
				right_->left = left_;
				right_->right = block_;
				set_up_sce_ast_node(right_, "error : extpect to '}' after block.", sizeof("error : extpect to '}' after block."), E_Sce_Ast_Error);
				return right_;
			}
		}
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_) return NULL;
		right_->left = left_;
		right_->right = NULL;
		set_up_sce_ast_node(right_, "error : extpect to '{' after obj isnatnce symbol.", sizeof("error : extpect to '{' after obj isnatnce symbol."), E_Sce_Ast_Error);
		return right_;
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_instance_obj(Sce_Lexer_Token_Lists* src_ans_token_list) {
	
	if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Keyword, "obj")) {
		Sce_Ast_Node* block_ = allocate_sce_ast_node();
		if (!block_) return NULL;

		Sce_Ast_Node* right_ = build_sce_ast_instance_obj_hepler(src_ans_token_list);
		block_->right = right_;
		block_->left = NULL;
		block_->data.ast_type = E_Sce_Ast_Instance_Obj;
		block_->data.buf = NULL;
		return block_;
	}
	return NULL;
}
Sce_Ast_Node* build_sce_ast_expr_conmma(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* left_ = build_sce_ast_assigment(src_ans_token_list);
	while (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, ",")) {
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)break;
		right_->left = left_;
		right_->data.ast_type = E_Sce_Ast_Expr_Comma;
		right_->data.buf = NULL;

		right_->right = build_sce_ast_assigment(src_ans_token_list);
		left_ = right_;
	}
	return left_;
}

typedef Sce_Ast_Node* (*Sce_Ast_Expression_Parser)(Sce_Lexer_Token_Lists*);
typedef Sce_Ast_Type (*Sce_Ast_Operator_Parser)(Sce_Lexer_Token_Lists*);

static Sce_Ast_Node* build_sce_ast_logical_or(Sce_Lexer_Token_Lists* token_lists);
static Sce_Ast_Node* build_sce_ast_conditional(Sce_Lexer_Token_Lists* token_lists);

static Sce_Ast_Type get_expect_consume_sce_bit_or(Sce_Lexer_Token_Lists* token_lists) {
	const uint8_t* tokens[] = { SCE_TOKEN("|") };
	const Sce_Ast_Type types[] = { E_Sce_Ast_Bit_Or };
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, token_lists, tokens, types, 1);
}

static Sce_Ast_Type get_expect_consume_sce_bit_xor(Sce_Lexer_Token_Lists* token_lists) {
	const uint8_t* tokens[] = { SCE_TOKEN("^") };
	const Sce_Ast_Type types[] = { E_Sce_Ast_Bit_Xor };
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, token_lists, tokens, types, 1);
}

static Sce_Ast_Type get_expect_consume_sce_bit_and(Sce_Lexer_Token_Lists* token_lists) {
	const uint8_t* tokens[] = { SCE_TOKEN("&") };
	const Sce_Ast_Type types[] = { E_Sce_Ast_Bit_And };
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, token_lists, tokens, types, 1);
}

static Sce_Ast_Type get_expect_consume_sce_logical_and(Sce_Lexer_Token_Lists* token_lists) {
	const uint8_t* tokens[] = { SCE_TOKEN("&&") };
	const Sce_Ast_Type types[] = { E_Sce_Ast_Logical_And };
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, token_lists, tokens, types, 1);
}

static Sce_Ast_Type get_expect_consume_sce_logical_or(Sce_Lexer_Token_Lists* token_lists) {
	const uint8_t* tokens[] = { SCE_TOKEN("||") };
	const Sce_Ast_Type types[] = { E_Sce_Ast_Logical_Or };
	return get_lexer_expect_consume_sce(E_Sce_Lexer_Operator, token_lists, tokens, types, 1);
}

#undef SCE_TOKEN

static Sce_Ast_Node* build_sce_ast_binary_expression(
	Sce_Ast_Expression_Parser parse_operand,
	Sce_Ast_Operator_Parser parse_operator,
	Sce_Lexer_Token_Lists* token_lists
) {
	Sce_Ast_Node* left = parse_operand(token_lists);
	Sce_Ast_Type operator_type;

	while ((operator_type = parse_operator(token_lists)) != E_Sce_Ast_NULL) {
		Sce_Ast_Node* operation = allocate_sce_ast_node();
		if (!operation) break;

		operation->left = left;
		operation->data.ast_type = operator_type;
		operation->data.buf = NULL;
		operation->right = parse_operand(token_lists);
		left = operation;
	}
	return left;
}

Sce_Ast_Node* build_sce_ast_assigment(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* left_ = build_sce_ast_conditional(src_ans_token_list);
	Sce_Ast_Type tmp_;
	while ((tmp_ = get_expect_consume_sce_assigment(src_ans_token_list))) {
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)break;
		right_->left = left_;
		right_->data.ast_type = tmp_;
		right_->data.buf = NULL;

		right_->right = build_sce_ast_assigment(src_ans_token_list);
		left_ = right_;
	}
	return left_;
}

Sce_Ast_Node* build_sce_ast_bit_or(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_bit_xor, get_expect_consume_sce_bit_or, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_bit_xor(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_bit_and, get_expect_consume_sce_bit_xor, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_bit_and(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_equals, get_expect_consume_sce_bit_and, src_ans_token_list);
}

static Sce_Ast_Node* build_sce_ast_logical_and(Sce_Lexer_Token_Lists* token_lists) {
	return build_sce_ast_binary_expression(build_sce_ast_bit_or, get_expect_consume_sce_logical_and, token_lists);
}

static Sce_Ast_Node* build_sce_ast_logical_or(Sce_Lexer_Token_Lists* token_lists) {
	return build_sce_ast_binary_expression(build_sce_ast_logical_and, get_expect_consume_sce_logical_or, token_lists);
}

static Sce_Ast_Node* build_sce_ast_conditional(Sce_Lexer_Token_Lists* token_lists) {
	Sce_Ast_Node* condition = build_sce_ast_logical_or(token_lists);
	Sce_Lexer_Token* select_token = peek_sce_token_lists(token_lists);

	if (expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, "??")) {

		Sce_Ast_Node* choices = NULL;
		Sce_Ast_Node* choices_tail = NULL;
		Sce_Ast_Node* value = build_sce_ast_assigment(token_lists);
		if (!value) {
			delete_sce_ast_node(condition);
			return NULL;
		}
		do {
			Sce_Ast_Node* item = allocate_sce_ast_node();
			if (!item) {
				delete_sce_ast_node(condition);
				delete_sce_ast_node(choices);
				delete_sce_ast_node(value);
				return NULL;
			}
			item->right = value;
			item->data.ast_type = E_Sce_Ast_Selection_Item;
			if (choices_tail) choices_tail->left = item;
			else choices = item;
			choices_tail = item;

			if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, ",")) break;
			value = build_sce_ast_assigment(token_lists);
			if (!value) {
				delete_sce_ast_node(condition);
				delete_sce_ast_node(choices);
				return NULL;
			}
		} while (true);

		Sce_Ast_Node* selection = allocate_sce_ast_node();
		if (!selection) {
			delete_sce_ast_node(condition);
			delete_sce_ast_node(choices);
			return NULL;
		}
		selection->left = condition;
		selection->right = choices;
		selection->data.buf = NULL;
		selection->data.ast_type = E_Sce_Ast_Value_Select;
		selection->line = select_token ? select_token->line : 0;
		condition = selection;
	}

	Sce_Lexer_Token* question_token = peek_sce_token_lists(token_lists);

	if (!expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, "?"))
		return condition;

	Sce_Ast_Node* choices = NULL;
	Sce_Ast_Node* choices_tail = NULL;
	Sce_Ast_Node* value = build_sce_ast_assigment(token_lists);
	if (!value) {
		delete_sce_ast_node(condition);
		return NULL;
	}
	Sce_Ast_Node* item = allocate_sce_ast_node();
	if (!item) {
		delete_sce_ast_node(condition);
		delete_sce_ast_node(value);
		return NULL;
	}
	item->right = value;
	item->data.ast_type = E_Sce_Ast_Selection_Item;
	choices = choices_tail = item;

	while (expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, ",")) {
		value = build_sce_ast_assigment(token_lists);
		item = allocate_sce_ast_node();
		if (!value || !item) {
			delete_sce_ast_node(condition);
			delete_sce_ast_node(choices);
			delete_sce_ast_node(value);
			s_free(item);
			return NULL;
		}
		item->right = value;
		item->data.ast_type = E_Sce_Ast_Selection_Item;
		choices_tail->left = item;
		choices_tail = item;
	}

	if (expect_advance_consume_sce_token_lists(token_lists, E_Sce_Lexer_Operator, ":")) {
		Sce_Ast_Node* true_value = NULL;
		Sce_Ast_Node* choice_item = choices;
		while (choice_item) {
			Sce_Ast_Node* next = choice_item->left;
			Sce_Ast_Node* arm = choice_item->right;
			choice_item->right = NULL;
			s_free(choice_item);
			if (!true_value) {
				true_value = arm;
			} else {
				Sce_Ast_Node* comma = allocate_sce_ast_node();
				if (!comma) {
					delete_sce_ast_node(condition);
					delete_sce_ast_node(true_value);
					delete_sce_ast_node(arm);
					delete_sce_ast_node(next);
					return NULL;
				}
				comma->left = true_value;
				comma->right = arm;
				comma->data.ast_type = E_Sce_Ast_Expr_Comma;
				true_value = comma;
			}
			choice_item = next;
		}
		Sce_Ast_Node* arms = allocate_sce_ast_node();
		Sce_Ast_Node* conditional = allocate_sce_ast_node();
		if (!arms || !conditional) {
			s_free(arms);
			s_free(conditional);
			delete_sce_ast_node(condition);
			delete_sce_ast_node(true_value);
			return NULL;
		}
		arms->left = true_value;
		arms->right = build_sce_ast_conditional(token_lists);
		arms->data.buf = NULL;
		arms->data.ast_type = E_Sce_Ast_Conditional_Arms;
		conditional->left = condition;
		conditional->right = arms;
		conditional->data.buf = NULL;
		conditional->data.ast_type = E_Sce_Ast_Conditional;
		conditional->line = question_token ? question_token->line : 0;
		return conditional;
	}

	Sce_Ast_Node* selection = allocate_sce_ast_node();
	if (!selection) {
		delete_sce_ast_node(condition);
		delete_sce_ast_node(choices);
		return NULL;
	}
	selection->left = condition;
	selection->right = choices;
	selection->data.buf = NULL;
	selection->data.ast_type = E_Sce_Ast_Selection;
	selection->line = question_token ? question_token->line : 0;
	
	return selection;
}

Sce_Ast_Node* build_sce_ast_equals(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_relatives, get_expect_consume_sce_equals, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_relatives(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_shifts, get_expect_consume_sce_relatives, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_shifts(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_add_sub, get_expect_consume_sce_shifts, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_add_sub(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_mul_div_mod, get_expect_consume_sce_add_sub, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_mul_div_mod(Sce_Lexer_Token_Lists* src_ans_token_list) {
	return build_sce_ast_binary_expression(build_sce_ast_sign_symbol, get_expect_consume_sce_mul_div_mod, src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_sign_symbol(Sce_Lexer_Token_Lists* src_ans_token_list) {
	if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "++")) {
		Sce_Ast_Node* node = allocate_sce_ast_node();
		if (!node) return NULL;
		node->left = NULL;
		node->data.ast_type = E_Sce_Ast_Pre_Increment;
		node->data.buf = NULL;
		node->right = build_sce_ast_sign_symbol(src_ans_token_list);
		return node;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "--")) {
		Sce_Ast_Node* node = allocate_sce_ast_node();
		if (!node) return NULL;
		node->left = NULL;
		node->data.ast_type = E_Sce_Ast_Pre_Decrement;
		node->data.buf = NULL;
		node->right = build_sce_ast_sign_symbol(src_ans_token_list);
		return node;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "::")) {
		Sce_Ast_Node* node = allocate_sce_ast_node();
		if (!node) return NULL;
		node->left = NULL;
		node->data.ast_type = E_Sce_Ast_Name_Value;
		node->data.buf = NULL;
		node->right = build_sce_ast_sign_symbol(src_ans_token_list);
		return node;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "%")) {
		Sce_Ast_Node* node = allocate_sce_ast_node();
		if (!node) return NULL;
		node->left = NULL;
		node->data.ast_type = E_Sce_Ast_Function_Value;
		node->data.buf = NULL;
		node->right = build_sce_ast_sign_symbol(src_ans_token_list);
		return node;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "+")) {
		Sce_Ast_Node* node = allocate_sce_ast_node();
		if (!node) return NULL;
		node->left = NULL;
		node->data.ast_type = E_Sce_Ast_Unary_Plus;
		node->data.buf = NULL;
		node->right = build_sce_ast_sign_symbol(src_ans_token_list);
		return node;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "-")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_)return NULL;
		Sce_Ast_Node* right_ = build_sce_ast_memebers(src_ans_token_list);
		left_->data.ast_type = E_Sce_Ast_Sub;
		left_->data.buf = NULL;
		left_->right = right_;
		return left_;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "~")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_)return NULL;
		Sce_Ast_Node* right_ = build_sce_ast_sign_symbol(src_ans_token_list);
		left_->data.ast_type = E_Sce_Ast_Bit_Not;
		left_->right = right_;
		return left_;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "!")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_)return NULL;
		Sce_Ast_Node* right_ = build_sce_ast_sign_symbol(src_ans_token_list);
		left_->data.ast_type = E_Sce_Ast_Bit_Not_Logic;
		left_->right = right_;
		return left_;
	}
	else return build_sce_ast_memebers(src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_memebers(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* left_ = build_sce_ast_array_access(src_ans_token_list);
	Sce_Lexer_Token* operator_token = peek_sce_token_lists(src_ans_token_list);
	while (token_is(operator_token, E_Sce_Lexer_Operator, ".") ||
		token_is(operator_token, E_Sce_Lexer_Operator, "::")) {
		bool is_static_access = token_is(operator_token, E_Sce_Lexer_Operator, "::");
		uint32_t operator_line = operator_token->line;
		consume_sce_token_lists(src_ans_token_list);
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)break;
		right_->left = left_;
		
		right_->data.ast_type = is_static_access
			? E_Sce_Ast_Static_Member_Access
			: E_Sce_Ast_Member_Acess;
		right_->data.buf = NULL;
		right_->right = build_sce_ast_array_access(src_ans_token_list);
		right_->line = operator_line;
		left_ = right_;
		operator_token = peek_sce_token_lists(src_ans_token_list);
	}
	
	for (;;) {
		Sce_Lexer_Token* operator_token = peek_sce_token_lists(src_ans_token_list);
		if (!operator_token || operator_token->sce_token_type != E_Sce_Lexer_Operator) break;
		bool increment = simple_strcmp((const char*)operator_token->sce_token_str.str__, "++");
		bool decrement = simple_strcmp((const char*)operator_token->sce_token_str.str__, "--");
		if (!increment && !decrement) break;
		consume_sce_token_lists(src_ans_token_list);
		Sce_Ast_Node* operation = allocate_sce_ast_node();
		if (!operation) break;
		operation->left = left_;
		operation->right = NULL;
		operation->data.buf = NULL;
		operation->data.ast_type = increment ? E_Sce_Ast_Post_Increment : E_Sce_Ast_Post_Decrement;
		left_ = operation;
	}
	return left_;
}

Sce_Ast_Node* build_sce_ast_args_functions(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* left_ = build_sce_ast_assigment(src_ans_token_list);
	if (!left_) return NULL;

	while (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, ",")) {
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)break;
		right_->left = left_;
		right_->data.ast_type = E_Sce_Ast_Args;
		right_->data.buf = NULL;

		right_->right = build_sce_ast_assigment(src_ans_token_list);

		left_ = right_;
	}
	return left_;
}

Sce_Ast_Node* build_sce_ast_stack_pop(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {

	Sce_Ast_Node* left_ = build_sce_ast_call_functions(sce_lexer_token_lists);

	while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "...")) {
		Sce_Ast_Node* right_ = smart_calloc(Sce_Ast_Node, 1);
		if (!right_)break;
		right_->left = left_;
		right_->right = NULL;
		set_up_sce_ast_node(right_, NULL, 0, E_Sce_Ast_Stack_Pop);
		left_ = right_;
	}
	return left_;
}
Sce_Ast_Node* build_sce_ast_array_access(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {
	Sce_Ast_Node* left_ = build_sce_ast_stack_pop(sce_lexer_token_lists);
	bool bk_ = true;
	while (bk_){
		bk_ = false;
		while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "[")) {
			bk_ = true;
			Sce_Ast_Node* right_ = smart_calloc(Sce_Ast_Node, 1);
			if (!right_)break;
			right_->left = left_;
			right_->right = build_sce_ast_expr_conmma(sce_lexer_token_lists);

			const char array_error[] = "error : expect to ']'";

			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "]")) 
				set_up_sce_ast_node(right_, NULL, 0, E_Sce_Ast_List_Array_Access);
			else
				set_up_sce_ast_node(right_, array_error, sizeof(array_error), E_Sce_Ast_Error);
			left_ = right_;
		}
		while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, "(")) {
			bk_ = true;
			Sce_Ast_Node* right_ = allocate_sce_ast_node();
			if (!right_)break;
			right_->left = left_;
			if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {
				right_->right = NULL;
				right_->data.ast_type = E_Sce_Ast_Call_Function;
				right_->data.buf = NULL;
			}
			else {
				right_->right = build_sce_ast_args_functions(sce_lexer_token_lists);
				if (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Punchcute, ")")) {
					right_->data.ast_type = E_Sce_Ast_Call_Function;
					right_->data.buf = NULL;
				}
				else set_up_sce_ast_node(
					right_, "error ; expect to ')' after call functions.", sizeof("error ; expect to ')' after call functions."), E_Sce_Ast_Error);
			}

			left_ = right_;
		}
	}
	return left_;
}

Sce_Ast_Node* build_sce_ast_call_functions(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* left_ = build_sce_ast_pare(src_ans_token_list);
	while (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "(")) {
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)break;
		right_->left = left_;
		if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, ")")) {
			right_->right = NULL;
			right_->data.ast_type = E_Sce_Ast_Call_Function;
			right_->data.buf = NULL;
		}
		else {
			right_->right = build_sce_ast_args_functions(src_ans_token_list);
			if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, ")")) {
				right_->data.ast_type = E_Sce_Ast_Call_Function;
				right_->data.buf = NULL;
			}
			else set_up_sce_ast_node(
				right_, "error ; expect to ')' after call functions.", sizeof("error ; expect to ')' after call functions."), E_Sce_Ast_Error);
		}

		left_ = right_;
	}
	return left_;
}

Sce_Ast_Node* build_sce_ast_stack(Sce_Lexer_Token_Lists* sce_lexer_token_lists) {	
	
	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Stack_Value);
	left_->right = build_sce_ast_assigment(sce_lexer_token_lists);
	Sce_Ast_Node* tail_ = left_;

	while (expect_advance_consume_sce_token_lists(sce_lexer_token_lists, E_Sce_Lexer_Operator, "~")) {
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)return left_;
		tail_->left = right_;
		right_->left = NULL;
		right_->right = build_sce_ast_assigment(sce_lexer_token_lists);
		set_up_sce_ast_node(right_, NULL, 0, E_Sce_Ast_Stack_Value);
		tail_ = right_;
	}
	return left_;
	
}
Sce_Ast_Node* build_sce_ast_array_literal(Sce_Lexer_Token_Lists* src_ans_token_list) {
	

	Sce_Ast_Node* left_ = allocate_sce_ast_node();
	if (!left_) return NULL;
	left_->left = NULL;
	
	set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_List_Array_Value);
	if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "}")) {
		left_->right = NULL;
		return left_;
	}
	left_->right = build_sce_ast_assigment(src_ans_token_list);
	Sce_Ast_Node* tail_ = left_;
	while (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, ",")) {
		if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "}")) {
			return left_;
		}
		Sce_Ast_Node* right_ = allocate_sce_ast_node();
		if (!right_)return left_;
		tail_->left = right_;
		right_->left = NULL;
		right_->right = build_sce_ast_assigment(src_ans_token_list);
		set_up_sce_ast_node(right_, NULL, 0, E_Sce_Ast_List_Array_Value);
		tail_ = right_;
	}
	static const uint8_t error_array[] = "error : expect to '}'.";
	if (!expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "}")){
		set_up_sce_ast_node(left_, error_array, sizeof(error_array), E_Sce_Ast_Error);

	}
	return left_;
}
Sce_Ast_Node* build_sce_ast_pare(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Ast_Node* inst_ = build_sce_ast_instance_obj(src_ans_token_list);
	if (inst_) return inst_;
	if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "(")) {
		Sce_Ast_Node* left_ = allocate_sce_ast_node();
		if (!left_) return NULL;
		left_->right = build_sce_ast_expr_conmma(src_ans_token_list);
		left_->left = NULL;
		if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, ")")) set_up_sce_ast_node(left_, NULL, 0, E_Sce_Ast_Pare);
		else set_up_sce_ast_node(left_, "error : expect to ')'", sizeof("error : expect to ')'"), E_Sce_Ast_Error);
		return left_;
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Operator, "...")) {
		
		return build_sce_ast_stack(src_ans_token_list);
	}
	else if (expect_advance_consume_sce_token_lists(src_ans_token_list, E_Sce_Lexer_Punchcute, "{")) {
		return build_sce_ast_array_literal(src_ans_token_list);
	}
	else return build_sce_ast_basic_token(src_ans_token_list);
}

Sce_Ast_Node* build_sce_ast_basic_token(Sce_Lexer_Token_Lists* src_ans_token_list) {
	Sce_Lexer_Token* now_token = peek_sce_token_lists(src_ans_token_list);
	Sce_Ast_Node* left_;
	if (!now_token) return NULL;
	switch (now_token->sce_token_type) {
	case E_Sce_Lexer_Iden:
		left_ = create_sce_ast_node_at(NULL, NULL, now_token->sce_token_str.str__, now_token->sce_token_str.index__ + 1, E_Sce_Ast_Iden, now_token->line);
		break;
	case E_Sce_Lexer_Value_Literal:
		left_ = create_sce_value_literal_ast(now_token);
		break;
	case E_Sce_Lexer_Bool_Literal:
		left_ = create_sce_bool_literal_ast(now_token);
		break;
	case E_Sce_Lexer_Char_Literal:
		left_ = create_sce_ast_node_at(NULL, NULL, now_token->sce_token_str.str__, 1, E_Sce_Ast_Char_Value, now_token->line);
		break;
		
	case E_Sce_Lexer_Str_Literal:
		left_ = create_sce_ast_node_at(NULL, NULL, now_token->sce_token_str.str__, now_token->sce_token_str.index__ + 1, E_Sce_Ast_String_Value, now_token->line);
		break;
	case E_Sce_Lexer_Keyword:
		if(!create_keyword_cast_ast(&left_, now_token->sce_token_str.str__, now_token->line)){
			left_ = create_sce_ast_node_at(NULL, NULL, "error : expect to operator.", sizeof("error : expect to operator."), E_Sce_Ast_Error, now_token->line);
		}
		break;
	default:
		left_ = create_sce_ast_node_at(NULL, NULL, "error : expect to operator.", sizeof("error : expect to operator."), E_Sce_Ast_Error, now_token->line);
	}
	consume_sce_token_lists(src_ans_token_list);
	return left_;
}