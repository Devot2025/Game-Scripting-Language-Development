#ifndef SCE_VECTOR_H_
#define SCE_VECTOR_H_
#ifdef USE_EXPORT_VECTOR
/**
 * インタフェースごとに実装すること
 * 外部で
 * typedef ライブラリ用 Sce_Vector3でいい
 * あとは
 * 関数も統一すること 
*/

#else
#include "ggmath/sgg_vec.h"
#include "sce_built_in_functions.h"
#include "sce_speed_vector3_alloc.h"
#include "sce_run_vm_helper.h"




#define length_vector3_basic(res_, src_) res_ = length_vector3(&src_)
#define normalize_vector3_basic(src_) normalize_vector3(&src_)
#define construct_vec3_argc1_basic(src_, value_) assignment_vector3(&src_, value_)
#define construct_vec3_argc3_basic(src_, v1_, v2_, v3_) assignment_vector3_xyz(&src_, v1_, v2_, v3_)
#define add_vector3_value_basic(src_, v1_) add_vector3(&src_, v1_)
#define add_vector3_vector3_basic(src_, src1_) add_vector3_vector3(&src_, &src1_)
#define sub_vector3_vector3_basic(src_, src1_) sub_vector3_vector3(&src_, &src1_)
#define mul_vector3_vector3_basic(src_, src1_) mul_vector3_vector3(&src_, &src1_)
#define div_vector3_vector3_basic(src_, src1_) div_vector3_vector3(&src_, &src1_)
#define dot_vector3_basic(dst_, src_, src1_) dst_ = sgg_dot_vector3(&src_, &src1_)
#define cross_vector3_basic(dst_, src_, src1_) cross_sgg_vector3(&dst_, &src_, &src1_)

#define get_sce_vector3_x(src_) (src_).x
#define get_sce_vector3_y(src_) (src_).y
#define get_sce_vector3_z(src_) (src_).z
/*todo:eps*/
#define zero_checker_vector3(src_) ((src_).x == 0.0 || (src_).y == 0.0 || (src_).z == 0.0)
#endif
#include "sce_ctx_vm_error.h"
ctx_error_t new_sce_vector3_heap(Sce_Virtual_Memory * mem, Sce_Context_Heap_Table * heap_, Sce_Vector3 * vec3);
float get_construct_vector3_memory_value(Sce_Virtual_Register * svr, ctx_error_t * ert_);

sce_dl_strap sce_built_in_basic_define(dot);
sce_dl_strap sce_built_in_basic_define(cross);
sce_dl_strap sce_built_in_basic_define(length);
sce_dl_strap sce_built_in_basic_define(normalize);

static ctx_error_t built_in_sce_vector3_xyz_members_function(Sce_Const_Member_Access * src_, Sce_Virtual_Register * svrs, uint32_t status){
    assert(false);
    if(status == BUILT_IN_MEMBERS_SETTER_STATUS){
        float *tmp_ = (float*)src_;
        //svrs = sce_resolve_register_type(svrs);
        if(!svrs){
            return BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
        }
        double ret_ = 0;
        switch (svrs->sce_run_value.value_type){    
        case E_Sce_Run_Virtual_Value:
            ret_ = 0.0;
        break;
        case E_Sce_Run_Bool_Value:
            ret_ = (double)access_svr_bvalue(*svrs);
        break;
        case E_Sce_Run_Char_Value:
            ret_ = (double)access_svr_cvalue(*svrs);
            break;
        case E_Sce_Run_Int_Value:
            ret_ = (double)access_svr_ivalue(*svrs);
            break;
        case E_Sce_Run_Float_Value:
            ret_ = (double)access_svr_fvalue(*svrs);
            break;
        case E_Sce_Run_Double_Value:
            ret_ = (double)access_svr_dvalue(*svrs);
            break;
        default:
            return BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
        }
        *tmp_ = ret_;
    }
    else if(status == BUILT_IN_MEMBERS_GETTER_STATUS){
        float *tmp_ = (float*)src_;
        svrs->sce_run_value.value_type = E_Sce_Run_Float_Value;
        access_svr_fvalue(*svrs)  = *tmp_;
    }
    else return BUILT_IN_MEMBERS_PROCCESS_ERROR_STATUS;
    return BUILT_IN_MEMBERS_PROCCESS_STATUS;
}
static inline Sce_Const_Member_Access * get_sce_vector3_member(Sce_Vector3_Object* v3, const uint8_t * name_){
    void * mem_ = NULL;
    if(simple_strcmp(name_, "x")){
        v3->c_mem.value_ = &get_sce_vector3_x(v3->vec3);
        v3->c_mem.mem_func = built_in_sce_vector3_xyz_members_function;
        return &v3->c_mem;
    }
    if(simple_strcmp(name_, "y")) {
        v3->c_mem.value_ = &get_sce_vector3_y(v3->vec3);
        v3->c_mem.mem_func = built_in_sce_vector3_xyz_members_function;
        return &v3->c_mem;
    }
    if(simple_strcmp(name_, "z")) {
        v3->c_mem.value_ = &get_sce_vector3_z(v3->vec3);
        v3->c_mem.mem_func = built_in_sce_vector3_xyz_members_function;
        return &v3->c_mem;
    }
    return NULL;
}

//void construct_vec3_vec3(Sce_Run_VM_Error_Status * err_, struct Sce_Context_Heap_Table * heap_, Sce_Virtual_Register * dst, Sce_Virtual_Register * src);
/**
 * vec3 + 1.0 = vec3
 * 1.0 + vec3
*/
//void add_sce_vector3_vector3(Sce_Run_VM_Error_Status * err_, struct Sce_Context_Heap_Table * heap_, Sce_Virtual_Register * dst, float x_);

void construct_vec3_argc1(Sce_Run_VM_Error_Status * err_, struct Sce_Context_Heap_Table * heap_, Sce_Virtual_Register * dst, Sce_Virtual_Register * src);
void construct_vec3_argc3(
    Sce_Run_VM_Error_Status * err_, 
    struct Sce_Context_Heap_Table * heap_, 
    Sce_Virtual_Register * dst, 
    Sce_Virtual_Register * src1,
    Sce_Virtual_Register * src2,
    Sce_Virtual_Register * src3
);
static Sce_Built_In_Label vector3_class_built_in_address[] = {
	{.label_address = sce_dot, .label_name = "dot"},
	{.label_address = sce_cross, .label_name = "cross"},
	{.label_address = sce_length, .label_name = "length"},
	{.label_address = sce_normalize, .label_name = "normalize"},
};

static Sce_Built_In_Label_Table vector3_class_built_in_table = {
	.label_ = vector3_class_built_in_address,
	.size_ = sizeof(vector3_class_built_in_address) / sizeof(Sce_Built_In_Label)
};

#endif

