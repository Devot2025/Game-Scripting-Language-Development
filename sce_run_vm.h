#ifndef SCE_RUN_VM_H_
#define SCE_RUN_VM_H_
#include "sce_class_define.h"
#include "sce_ir_helper.h"
//#include "sce_ctx_os_thread_object.h"
#define SCE_DEBUGGER_
#include "sce_interanal_runtime_error.h"
typedef int ctx_error_t;
typedef struct Sce_Virtual_Memory Sce_Virtual_Register;
struct Sce_Run_VM_Error_Status;
typedef struct Sce_Run_VM_Error_Status Sce_Run_VM_Error_Status;
struct Sce_VM_Context_Status;
typedef struct Sce_VM_Context_Status Sce_VM_Context_Status;
struct Sce_Context_Heap_Table;
typedef void sce_built_in_func_api_(uint32_t argc, Sce_Virtual_Register* svrs, struct Sce_Context_Heap_Table * heap_, Sce_VM_Context_Status* dst_);
typedef sce_built_in_func_api_* sce_built_in_func_api;
struct Sce_Const_Member_Access;
typedef struct Sce_Const_Member_Access Sce_Const_Member_Access;
typedef ctx_error_t sce_built_in_member_api_(struct Sce_Const_Member_Access * src_, Sce_Virtual_Register * svrs, uint32_t status);
typedef sce_built_in_member_api_* sce_built_in_member_api;
#define BUILT_IN_MEMBERS_SETTER_STATUS 1
#define BUILT_IN_MEMBERS_GETTER_STATUS 2
#define BUILT_IN_MEMBERS_PROCCESS_STATUS 1
#define BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS -1
#define ctx_initalized_stack_memory_size 20

typedef struct Sce_External_Objects Sce_External_Objects;
typedef ctx_error_t external_object_free_api_(Sce_External_Objects * buffer_);
typedef external_object_free_api_* external_object_free_api;
typedef void * sce_virtual_t;
 
typedef struct Sce_External_Objects{
	void * buffer_;
	external_object_free_api free_;
	
	Sce_Object_Status object_status;
}Sce_External_Objects;

typedef size_t sce_size_t;
typedef sce_size_t stack_size_t;
typedef struct Sce_Strings{
	U8_String_Buffers string_object;
	Sce_Object_Status object_status;
}Sce_Strings;
typedef struct Sce_Const_Member_Access{
    void * value_;
	size_t i_;
    sce_built_in_member_api mem_func;
	struct Sce_Const_Member_Access* nxt_;
}Sce_Const_Member_Access;
typedef enum Sce_Run_Value_Type {
	E_Sce_Run_Null_Value,
	E_Sce_Run_Virtual_Value,
	E_Sce_Run_Bool_Value,
	E_Sce_Run_Char_Value,
	E_Sce_Run_Int_Value,
	E_Sce_Run_Float_Value,
	E_Sce_Run_Double_Value,
	E_Sce_Run_String_Value,
	E_Sce_Run_Obj_Value,
	E_Sce_Run_Mem_Value,
	E_Sce_Run_Array_Value,
	E_Sce_Run_Bit_Pack_Value,
	E_Sce_Run_Set_Value,
	E_Sce_Run_Deque_Value,
	E_Sce_Run_Hash_Value,
	E_Sce_Run_Bit_Set_Value,
	E_Sce_Run_Map_Value,
	E_Sce_Run_Stack_Value,
	E_Sce_Run_Vector2_Value,
	E_Sce_Run_Vector3_Value,
	E_Sce_Run_Vector4_Value,
	E_Sce_Run_Quat_Value,
	E_Sce_Run_Game_Engine_Object_Value,
	E_Sce_Run_Function_Value,
	E_Sce_Run_Function_Object_Value,
	E_Sce_Run_Built_In_Function_Value,
	E_Sce_Run_File_Obj_Value,
	E_Sce_Run_Name,
	E_Sce_Run_Byte_Value,
	E_Sce_Run_Dynamic_Link_Value,
	E_Sce_Run_Const_Member_Value,
	E_Sce_Run_Thread_Value,
	E_Sce_Run_Class_Define_Value,
	E_Sce_Run_Const_SSize_Value,
	E_Sce_Run_External_Objects_Value,
	E_Sce_Run_Status_Basic_Object_Value,
	E_Sce_Run_Error_Objects_Value,
	E_Sce_Run_Exception_Object_Value,
	E_Sce_Run_Zero_Division_Exception_Value,
	E_Sce_Run_Null_Value_Exception_Value,
	E_Sce_Run_Type_Value_Exception_Value,
	E_Sce_Run_Undefined_Function_Exception_Value,
	E_Sce_Run_Undefined_Var_Exception_Value,
	E_Sce_Run_Undefined_Name_Exception_Value,
	E_Sce_Run_Invalid_System_Call_Argc_Exception_Value,
	E_Sce_Run_Invalid_Call_Argc_Exception_Value,
	E_Sce_Run_IO_Exception_Value,
	E_Sce_Run_Argument_Exception_Value,
	E_Sce_Run_Value_Exception_Value,
	E_Sce_Run_Index_Exception_Value,
	E_Sce_Run_Definition_Error_Value,
	E_Sce_Run_Memory_Error_Value,
	E_Sce_Run_Runtime_Error_Value,
	E_Sce_Run_VM_Internal_Error_Value,
	E_Sce_Run_Not_Implemented_Error_Value,
	E_Sce_Run_Critical_Error_Objects_Value,
	E_Sce_Run_Fatal_Error_Objects_Value,
	E_Sce_Run_VM_Error_Objects_Value,
	E_Sce_Run_Invalid_Register_Error_Value,
	E_Sce_Run_Const_Null_Value,
	E_Sce_Run_Const_Virtual_Value,
	E_Sce_Run_Const_Bool_Value,
	E_Sce_Run_Const_Char_Value,
	E_Sce_Run_Const_Int_Value,
	E_Sce_Run_Const_Float_Value,
	E_Sce_Run_Const_Double_Value,
	E_Sce_Run_None_Value,
}Sce_Run_Value_Type;

typedef enum Sce_Run_Ext_Value_Type {
	E_Sce_Run_Ext_Null_Value,
	E_Sce_Run_Ext_FILE_Value,
}Sce_Run_Ext_Value_Type;
static const char* run_value_type_str[] sce_no_used_attribute ={
    "null",
   	"virtual",
   	"bool",
    "char",
    "int",
    "float",
    "double",
    "string",
    "obj",
    "mem",
    "array",
    "bit_pack",
    "set",
    "deque",
    "hash",
    "bit_set",
    "map",
    "stack",
    "vec2",
    "vec3",
    "vec4",
    "quat",
    "game_engine_obj",
    "func",
    "func_obj",
    "builtin_func",
    "file",
    "name",
    "byte",
    "dy_link",
    "const_member",
    "thread",
    "class_define",
    "const_size",
    "external_obj",
    "status_basic_obj",
    "error_obj",
    "exception_obj",
    "zero_division_exception",
    "null_value_exception",
    "type_value_exception",
    "undefined_function_exception",
    "undefined_var_exception",
    "undefined_name_exception",
    "invalid_system_call_argc_exception",
    "invalid_call_argc_exception",
	"io_exception",
	"argument_exception",
	"value_exception",
	"index_exception",
	"definition_error",
	"memory_error",
	"runtime_error",
	"vm_internal_error",
	"not_implemented_error",
    "error_critical",
    "error_fatal",
    "vm_error",
    "invalid_register_error",
	"cnull",
	"cvirtual",
	"cbool",
	"cchar",
	"cint",
	"cfloat",
	"cdouble",
    "none"
};

typedef struct Sce_Ext_Values {
	void* ptr__;
	Sce_Run_Ext_Value_Type ext_type;
}Sce_Ext_Values;

typedef struct Sce_Ctx_Dynamic_Links{
    struct sce_dl_t *dl_;
    size_t size_;
    ctx_error_t status_;
}Sce_Ctx_Dynamic_Links;
struct Sce_Run_Base_Type_Value{
	union{
		/*none*/
		void *nnvalue;
		/*null*/
		void *nlvalue;
		/*virtual*/
		sce_virtual_t vvalue;
		bool bvalue;
		uint8_t cvalue;
		int64_t ivalue;
		float fvalue;
		double dvalue;
	};
};
struct Sce_Run_Container_Type_Value{
	union{
		Sce_Strings* ssvalue;
		struct Sce_List_Array* lavalue;
		struct Sce_Stacks_Object* stvalue;
		struct Sce_Bytes * byvalue;
		struct Sce_Bit_Pack *bpvalue;
		struct Sce_Bit_Set_Pack *bsvalue;
		struct Sce_Set_Objects *sovalue;
		struct Sce_Map_Objects *mpovalue;
		struct Sce_Deque_Objects *dqovalue;
		struct Sce_Hash_Objects *hovalue;
	};
};
struct Sce_Run_Const_Address_Base_Type_Value{
	union{
		/*none*/
		void **cnnvalue;
		/*null*/
		void **cnlvalue;
		/*virtual*/
		sce_virtual_t *cvvalue;
		bool *cbvalue;
		uint8_t *ccvalue;
		int64_t *civalue;
		float *cfvalue;
		double *cdvalue;
	};
};

struct Sce_Run_Resource_Type_Value{
	union{
		struct Sce_Virtual_Memory* mvalue;
		sce_built_in_func_api blvalue;
		struct Sce_VM_Overload_Label* lvalue;
		struct Sce_VM_Symbol_Table * nvalue;
		struct Sce_File_Objects * fovalue;
		struct Sce_Function_Objects * ffvalue;
		Sce_Const_Member_Access * cmvalue;
		struct sce_dl_t *dlvalue;
		struct Sce_VM_OS_Thread * thvalue;
		struct Sce_External_Objects * eovalue;
		sce_size_t sszvalue;
	};
};
struct Sce_Run_Game_Object_Type_Value{
	union{
		struct Sce_Vector2_Object *      v2value;
		struct Sce_Vector3_Object *      v3value;
		struct Sce_Vector4_Object *      v4value;
		struct Sce_Quat_Object *         qvalue;
		struct Sce_Game_Engine_Object * geovalue;
	};
};
struct Sce_Run_User_Object_Type_Value{
	union{
		Sce_User_Class_Define * ucdvalue;
		struct Sce_User_Class_Object * objvalue;
	};
};
typedef struct Sce_Run_Status_Type_Value{
	union {
		Sce_Status_Base_Objects *sbovalue;
		Sce_Error_Objects *eovalue;
		Sce_Zero_Division_Exception *zdevalue;
		Sce_Null_Value_Exception *nvevalue;
		Sce_Type_Value_Exception *tvevalue;
		Sce_Undefined_Function_Exception *ufevalue;
		Sce_Undefined_Var_Exception *uvevalue;
		Sce_Undefined_Name_Exception *unevalue;
		Sce_Invalid_System_Call_Argc_Exception *scaevalue;
		Sce_Invalid_Call_Argc_Exception *caevalue;
		Sce_IO_Exception *ioevalue;
		Sce_VM_Error_Objects *vevalue;
		Sce_Invalid_Register_Error *rvevalue;
		Sce_Fatal_Error_Objects *feovalue;
		Sce_Critical_Error_Objects *ceovalue;
		Sce_Value_Exception *svevalue;
		Sce_Argument_Exception *aevalue;
		Sce_Index_Exception *ievalue;
		Sce_Definition_Exception *devalue;
		Sce_Runtime_Exception *revalue;
		Sce_Memory_Error *mevalue;
	};
}Sce_Run_Status_Type_Value;

typedef struct Sce_Run_Values {
	Sce_Run_Value_Type value_type;
	union {
		/*base*/
		struct Sce_Run_Base_Type_Value bv_;
		/*container base*/
		struct Sce_Run_Container_Type_Value cv_;
		/*resource*/
		struct Sce_Run_Resource_Type_Value rv_;
		/*game object*/
		struct Sce_Run_Game_Object_Type_Value gv_;
		/*user object*/
		struct Sce_Run_User_Object_Type_Value ov_;	
		/*status object*/
		struct Sce_Run_Status_Type_Value sv_;
		/*const object*/
		struct Sce_Run_Const_Address_Base_Type_Value av_;
	};
}Sce_Run_Values;

#define SCE_VM_FALLBACK_CODE 1
#define IS_CONST_MEMORY true
#define NOT_IS_CONST_MEMORY false
typedef struct Sce_Virtual_Memory {
	Sce_Run_Values sce_run_value;
}Sce_Virtual_Memory;

typedef struct Sce_Run_Objects {
	Sce_Virtual_Memory* sce_vmem;
}Sce_Run_Objects;


typedef struct Sce_Virtual_Registers {
	Sce_Virtual_Register svr[SCE_VIRTUAL_REGISTER_MAX_];
}Sce_Virtual_Registers;

typedef struct Sce_Virtual_Stack {
	struct Sce_Virtual_Stack* next;
	Sce_Virtual_Memory svm;
}Sce_Virtual_Stack;

typedef struct Sce_VM_Label_Expect{
	Sce_Binary_Machine_Instructions * try_label_address_;
	Sce_Binary_Machine_Instructions ** expect_label_address_;
	size_t count_;
	stack_size_t backup_stack_;
}Sce_VM_Label_Expect;

typedef struct Sce_VM_Overload_Label{
	Sce_Binary_Machine_Instructions* label_address_;
	Sce_VM_Label_Expect label_expect;
	size_t count_;
}Sce_VM_Overload_Label;
typedef struct Sce_VM_Label_Table {
	Sce_VM_Overload_Label *label_;
	uint32_t size_;
}Sce_VM_Label_Table;

struct Sce_VM_Object_Table;
typedef struct Sce_Label_Context_Heap_Table{
	void * heap_memory_;
	Sce_Run_Value_Type value_type;
}Sce_Label_Context_Heap_Table;

typedef struct Sce_VM_Label_Table_Context {
	
	uint32_t stack_point;
	uint32_t stack_point_;
	struct Sce_VM_Label_Table_Context* next_;
	Sce_Binary_Machine_Instructions* label_address_;
	const uint8_t * name_;
}Sce_VM_Label_Table_Context;
typedef struct Sce_VM_Object_Table {
	struct Sce_VM_Object_Table* next_;
	uint8_t* obj_name_;
	Sce_Virtual_Memory svm;
}Sce_VM_Object_Table;
typedef struct Sce_Override_Operator_Label_Table{
	uint32_t ope_;
	Sce_Binary_Machine_Instructions* label_address_;
	struct Sce_Override_Operator_Label_Table * next_;
}Sce_Override_Operator_Label_Table;
typedef struct Sce_Virtual_Stacks {
	Sce_Virtual_Memory* stack_mem_;
	uint32_t stack_size_;
	uint32_t stack_point_;
	uint32_t stack_cap_;
}Sce_Virtual_Stacks;

typedef struct Sce_VM_Symbol_Table {
	Sce_VM_Label_Table label_table_;
	Sce_Binary_Machine_Instructions* init_label_;
	struct Sce_VM_Object_Table* obj_table_;
	Sce_Override_Operator_Label_Table * ope_label_table_;
	Sce_Built_In_Label_Table built_in_table;
	Sce_Binary_Machine_Instructions* u_label_address_;
	uint8_t* module_name_;
	uint32_t module_counter_;
	uint32_t module_counter_range_;
	struct Sce_VM_Symbol_Table* next_;
}Sce_VM_Symbol_Table;

typedef struct Sce_Run_VM_Error_Status {
	Sce_Virtual_Register * throw_reg_;
	int unwind_;
}Sce_Run_VM_Error_Status;
typedef struct Sce_Context_Heap_Table{
	Sce_Label_Context_Heap_Table * heap_;
	size_t size_;
}Sce_Context_Heap_Table;
typedef struct Sce_Context_Heap{
	Sce_Context_Heap_Table * h_table_;
	size_t size_;
	size_t heap_sum_heap_;
}Sce_Context_Heap;

typedef struct Sce_VM_Context_Status{
	Sce_Run_VM_Error_Status vm_error_status;
	Sce_VM_Label_Table_Context* label_context_;
}Sce_VM_Context_Status;
typedef struct sce_vm_thread_t sce_vm_thread_t;

typedef struct Sce_Run_VM_Context {
	Sce_Virtual_Registers svrs_;
	Sce_VM_Symbol_Table* vm_symbol_;
	Sce_VM_Symbol_Table* now_vm_symbol_;
	Sce_Virtual_Stacks sce_stack_;
	Sce_Context_Heap c_heap;
	Sce_VM_Context_Status ctx_status;
	Sce_Ctx_Dynamic_Links ctx_dy_link;
	Sce_Const_Member_Access * cmn_;
	struct Sce_VM_Context * vm_ctx_;
}Sce_Run_VM_Context;

typedef struct Sce_VM_Context{
	Sce_Run_VM_Context ctx_;
	Sce_VM_Symbol_Table root_symbol_;
	struct Sce_VM_Context_Thread *thread_;
	Sce_Binary_Section bytecode_;
	Sce_Binary_Machine_Instructions* inst_;
}Sce_VM_Context;


//Sce_Virtual_Register* get_svr(Sce_Run_VM_Context* sce_vm_context, uint32_t idx);

//static void delete_sce_run_labels(Sce_VM_Label_Table* lb) { s_free(lb->label_);}

#define sce_to_stack_idx(idx___, sp___) (idx___ - SCE_VIRTUAL_REGISTER_MAX_) + sp___
sce_si_strap Sce_Virtual_Register* get_svr(Sce_Run_VM_Context* sce_vm_context, uint32_t idx){
	if (idx >= SCE_VIRTUAL_REGISTER_MAX_) {
		idx = sce_to_stack_idx(idx, sce_vm_context->sce_stack_.stack_point_);
		if(idx >= sce_vm_context->sce_stack_.stack_size_) return NULL;
		return
			sce_vm_context->sce_stack_.stack_mem_ + idx;
	}
	if(!idx) return NULL;
	return &sce_vm_context->svrs_.svr[idx];
}

void delete_run_vm_ctx(Sce_Run_VM_Context * ctx_);
void delete_sce_context_stack_memory(Sce_Run_VM_Context* vm_context);
void run_vm_context_symbol(Sce_Run_VM_Context* vm_context);
void delete_sce_label_context_basic(Sce_Run_VM_Context* vm_context);
Sce_VM_Label_Table_Context *delete_label_table_context(Sce_VM_Label_Table_Context * st_);
#endif 