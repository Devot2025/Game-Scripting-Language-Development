#ifndef SCE_FUNCTION_VALUE_H_
#define SCE_FUNCTION_VALUE_H_
#include "sce_ctx_heap.h"
#include "sce_run_vm.h"
#define FUNCTION_OBJECTS_NAME  0
#define FUNCTION_OBJECTS_BUILT 1
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"

typedef struct Sce_Function_Objects{
    union{
        void * lvalue;
    };
    union {
    	void * nvalue;
    }rv;
    uint8_t label_type_;
    Sce_Run_Value_Type type;
	Sce_Object_Status object_status;
}Sce_Function_Objects;

static inline Sce_Function_Objects * new_function_object_basic(void * fo, void * mem, Sce_Run_Value_Type type_){
    Sce_Function_Objects * new_ = smart_malloc(Sce_Function_Objects, 1);
    if(!new_) return NULL;
    new_->rv.nvalue = mem;
    new_->type = type_;
    new_->lvalue = fo;
    setting_object_gc_status(new_->object_status);
    return new_;
}
static Sce_Function_Objects * new_symbol_table_function_object(struct Sce_VM_Overload_Label * fo, struct Sce_VM_Symbol_Table * nvalue){
    return new_function_object_basic(fo, nvalue, E_Sce_Run_Name);
}
static Sce_Function_Objects * new_built_in_function_object(sce_built_in_func_api fo, void * vdvalue, Sce_Run_Value_Type type_){
    return new_function_object_basic((void *)fo, vdvalue, type_);
}
#pragma GCC diagnostic pop

#endif //SCE_FUNCTION_VALUE_H_