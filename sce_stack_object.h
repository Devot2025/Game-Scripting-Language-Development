#ifndef SCE_STACK_OBJECT_H_
#define SCE_STACK_OBJECT_H_
#include "sce_run_vm.h"
struct Sce_Virtual_Memory;
typedef struct Sce_Stacks_Object{
    struct Sce_Virtual_Memory * mem;
    size_t size_;
    Sce_Object_Status obj_status;
}Sce_Stacks_Object;
#define access_stack_memory(stack_, idx__) (stack_).mem[idx__]
#define delete_stack_objects(obj__) s_free((obj__).mem)

Sce_Stacks_Object* new_stack_objects(struct Sce_Virtual_Memory * mem, size_t size_);
void sce_stack_remove(Sce_Run_VM_Context* vm_context, Sce_Binary_Machine_Instructions* sce_inst) ;
#endif 