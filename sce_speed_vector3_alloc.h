#ifndef SCE_SPEED_VECTOR3_ALLOC_H_
#define SCE_SPEED_VECTOR3_ALLOC_H_
#include "sce_speed_alloc.h"
#include "ggmath/sgg_vec.h"
#include "sce_built_in_functions.h"
#include "sce_ctx_heap.h"

typedef struct SGG_Vector2 Sce_Vector2;
typedef struct SGG_Vector4 Sce_Vector4;
typedef struct SGG_Vector3 Sce_Vector3;
typedef struct SGG_Quaternion Sce_Quat;

typedef struct Sce_Vector2_Object{
    Sce_Vector2 vec2;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Vector2_Object;
typedef struct Sce_Vector3_Object{
    Sce_Vector3 vec3;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Vector3_Object;


typedef struct Sce_Vector4_Object{
    Sce_Vector4 vec4;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Vector4_Object;

typedef struct Sce_Quat_Object{
    Sce_Quat quat;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Quat_Object;

typedef struct Sce_Mat3_Object{
    SGG_Mat3 m3;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Mat3_Object;

typedef struct Sce_Mat4_Object{
    SGG_Mat4 m4;
    Sce_Object_Status object_status;
    Sce_Const_Member_Access c_mem;
}Sce_Mat4_Object;

static Sce_Vector2_Object * new_sce_vector2_object(Sce_Vector2 * v2){
    Sce_Vector2_Object * v2o_ = sce_speed_type_alloc(Sce_Vector2_Object);
    if(!v2o_) return NULL;
    setting_object_gc_status(v2o_->object_status);
    v2o_->vec2 = * v2;
    return v2o_;
}

static Sce_Vector3_Object * new_sce_vector3_object(Sce_Vector3 * v3){
    Sce_Vector3_Object * v3o_ = sce_speed_type_alloc(Sce_Vector3_Object);
    if(!v3o_) return NULL;
    setting_object_gc_status(v3o_->object_status);
    v3o_->vec3 = * v3;
    return v3o_;
}
static Sce_Vector4_Object * new_sce_vector4_object(Sce_Vector4 * v4){
    Sce_Vector4_Object * v4o_ = sce_speed_type_alloc(Sce_Vector4_Object);
    if(!v4o_) return NULL;
    setting_object_gc_status(v4o_->object_status);
    v4o_->vec4 = * v4;
    return v4o_;
}

static Sce_Quat_Object * new_sce_quat_object(Sce_Quat * q){
    Sce_Quat_Object * qo_ = sce_speed_type_alloc(Sce_Quat_Object);
    if(!qo_) return NULL;
    setting_object_gc_status(qo_->object_status);
    qo_->quat = * q;
    return qo_;
}
static Sce_Mat3_Object * new_sce_mat3_object(SGG_Mat3 * m3){
    Sce_Mat3_Object * m3o_ = sce_speed_type_alloc(Sce_Mat3_Object);
    if(!m3o_) return NULL;
    setting_object_gc_status(m3o_->object_status);
    m3o_->m3 = * m3;
    return m3o_;
}
static Sce_Mat4_Object * new_sce_mat4_object(SGG_Mat4 * m4){
    Sce_Mat4_Object * m4o_ = sce_speed_type_alloc(Sce_Mat4_Object);
    if(!m4o_) return NULL;
    setting_object_gc_status(m4o_->object_status);
    m4o_->m4 = * m4;
    return m4o_;
}

#endif //SCE_SPEED_VECTOR3_ALLOC_H_