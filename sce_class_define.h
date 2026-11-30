#ifndef SCE_CLASS_DEFINE_H_
#define SCE_CLASS_DEFINE_H_

#include "sce_ir_helper.h"
#include "transfer_test_functions.h"

struct Sce_Virtual_Memory;
typedef bool is_gc_target_t;
typedef struct Sce_Built_In_Label_Table {
	struct Sce_Built_In_Label* label_;
	uint32_t size_;
}Sce_Built_In_Label_Table;
#define IS_GC_TARGET 0x0
#define IS_ACTIVE 0x1
#define setting_object_gc_status(obj____) (obj____).ctx_status = IS_GC_TARGET
#define setting_object_act_status(obj____) (obj____).ctx_status = IS_ACTIVE
typedef struct Sce_Object_Status{
	uint8_t ctx_status;
}Sce_Object_Status;

typedef Sce_Built_In_Label_Table Sce_Class_Define;
typedef struct Sce_User_Class_Define {
	struct Sce_VM_Object_Table* decl_object_mapped;
	struct Sce_VM_Label_Table*  decl_label_mapped;
	struct Sce_Class_Define* decl_class_mapped;
	Sce_Class_Define basic_class_define;
	Sce_Object_Status object_status;
}Sce_User_Class_Define;

typedef Sce_Class_Define Sce_Built_In_Class_Define;

#endif 
