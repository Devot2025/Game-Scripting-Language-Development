#include "sce_thread.h"
#include <std_ext/ext_strs.h>
#ifndef SCE_VIRTUAL_THREAD_MIN
#define SCE_VIRTUAL_THREAD_MIN 3
#endif
#if SCE_VIRTUAL_THREAD_MIN >= UCHAR_MAX+1
#error "Unsupported thread configuration."
#elif SCE_VIRTUAL_THREAD_MIN >= 5
#warning "SCE_VIRTUAL_THREAD_MIN is higher than recommended."
#elif SCE_VIRTUAL_THREAD_MIN < 1
#error "SCE_VIRTUAL_THREAD_MIN must be greater than zero."
#endif

Sce_Thread_Lists sce_init_thread_lists(void){
    return (Sce_Thread_Lists){0};
}

static Sce_Thread_Chunk* sce_count_chunk_max(Sce_Thread_Lists*list_){
    Sce_Thread_Chunk * dst_ = NULL;
    for(thread_count_t i = 0; i < list_->count_; ++i){
        Sce_Thread_Chunk * src_ = list_->ck_ + i;
        if(!dst_ || dst_->count_ < src_->count_) dst_ = src_;
    }
    return dst_;
}
static Sce_Thread_Chunk* new_chunk_distribution(Sce_Thread_Lists*list_){
    Sce_Thread_Chunk * dst_ = NULL;
    for(thread_count_t i = 0; i < list_->count_; ++i){
        Sce_Thread_Chunk * src_ = list_->ck_ + i;
        if(!dst_ || dst_->count_ > src_->count_) dst_ = src_;
    }
    if(!dst_ || dst_->count_ == SIZE_MAX) return NULL;
    return dst_;
}
float sce_chunks_redistribution_num(Sce_Thread_Lists*list_){
    size_t sum_ = 0;
    for(thread_count_t i = 0; i < list_->count_; ++i){
        sum_ += (list_)->ck_[i].count_;
    }
    if(!list_->count_) return 0;
    return (float)sum_ / list_->count_;
}
void delete_sce_thread_lists(Sce_Thread_Lists*list_){
    thread_ret_t va_ = (thread_ret_t){0};
    for(thread_count_t i = 0; i < list_->count_; ++i){
        sce_thread_join(list_->ck_[i].handle_, va_);
    }
    s_free(list_->ck_);
    *list_ = sce_init_thread_lists();
}

Sce_Thread_Chunk* sce_chunks_redistribution_chunk(Sce_Thread_Lists*list_, Sce_Thread_Chunk* ck){
    /**
     * 1:20
     * 2:20
     * 3:5
     * 4:60
     * 
    */
    Sce_Thread_Chunk * dst_ = new_chunk_distribution(list_);
    if(!dst_) return NULL;
    if(list_->count_ < SCE_VIRTUAL_THREAD_MIN){
        /**LIST COUNT > 0*/
        float bias_ = sce_chunks_redistribution_num(list_);
        float count_ = (float)sce_count_chunk_max(list_)->count_;
        if(count_ > bias_*BIAS_SCE_CHUNK_DISTRIBUTE){ 
            Sce_Thread_Chunk * dc_ =  get_sce_thread_chunk(list_);
            if(dc_) return dc_;
        }
    }
    return dst_ != ck ? dst_ : NULL;
}

#if SCE_VIRTUAL_THREAD_MIN < 10
Sce_Thread_Chunk * get_sce_thread_chunk(Sce_Thread_Lists* th_){
    if(!th_->count_) th_->ck_ = smart_malloc(Sce_Thread_Chunk, SCE_VIRTUAL_THREAD_MIN);
    if(!th_->ck_) return NULL;
    if(th_->count_ < SCE_VIRTUAL_THREAD_MIN) {
        Sce_Thread_Chunk * dtc_ = &th_->ck_[th_->count_];
        *dtc_ = (Sce_Thread_Chunk){0};
        th_->count_++;
        
        return dtc_;
    }
    return new_chunk_distribution(th_);
}

typedef uint8_t sce_ubyte_t;

float sce_ubyte_to_float(sce_ubyte_t* b_, size_t o_){
    float d_;
    memcpy(&d_, b_+o_, sizeof(float));
    return d_;
}

double sce_ubyte_to_double(sce_ubyte_t* b_, size_t o_){
    double d_;
    memcpy(&d_, b_+o_, sizeof(double));
    return d_;
}
int sce_ubyte_to_int(sce_ubyte_t* b_, size_t o_){
    int d_;
    memcpy(&d_, b_+o_, sizeof(int));
    return d_;
}
char sce_ubyte_to_char(sce_ubyte_t* b_, size_t o_){
    return (char)*(b_+o_);
}
bool sce_ubyte_to_bool(sce_ubyte_t* b_, size_t o_){
    return (bool)*(b_+o_);
}
#else
#define STEP_ALLOC_THREAD_CHUNK_NUM 5
Sce_Thread_Chunk * get_sce_thread_chunk(Sce_Thread_Lists* th_){
    if(!th_->count_) {
        th_->ck_ = smart_malloc(Sce_Thread_Chunk, STEP_ALLOC_THREAD_CHUNK_NUM);
        if(!th_->ck_) return NULL;
    }
    else if(th_->count_ % STEP_ALLOC_THREAD_CHUNK_NUM == 0 && th_->count_ < SCE_VIRTUAL_THREAD_MIN){
        size_t step_c_ = (SCE_VIRTUAL_THREAD_MIN - th_->count_);
        size_t step_ = step_c_ < STEP_ALLOC_THREAD_CHUNK_NUM ? step_c_ : STEP_ALLOC_THREAD_CHUNK_NUM;
        Sce_Thread_Chunk*ch = smart_realloc(Sce_Thread_Chunk, th_->ck_, th_->count_ + step_);
        if(!ch) return NULL;
        th_->ck_ = ch;
    }
    if(th_->count_ < SCE_VIRTUAL_THREAD_MIN) {
        Sce_Thread_Chunk * dtc_ = &th_->ck_[th_->count_];
        *dtc_ = (Sce_Thread_Chunk){0};
        th_->count_++;
        return dtc_;
    }
    return new_chunk_distribution(th_);
}


#endif