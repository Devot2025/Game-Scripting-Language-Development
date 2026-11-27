#include "sce_speed_alloc.h"
#include "sce_os_alloc.h"
#include "stdint.h"
#include "limits.h"
#include "sce_os_thread.h"
#include "string.h"
#define sce_alloc_c_memset(s___, type___) memset(s___, 0, sizeof(type___))
typedef unsigned char system_status_t;
#define SCE_BLOCKS_USE_SIZE (CHAR_BIT * SCE_BLOCK_USE_MAP_SIZE)
typedef unsigned char block_t;
#if (SCE_BLOCKS_USE_SIZE <= UCHAR_MAX)
typedef block_t block_it;
#elif (SCE_BLOCKS_USE_SIZE <= USHRT_MAX)
typedef unsigned short block_it;
#elif (SCE_BLOCKS_USE_SIZE <= UINT_MAX)
typedef unsigned int block_it;
#else
#error "Threshold values ​​for which optimization cannot be guaranteed."
#endif

#define BLOCK_HALF_CACHE 2
#define BLOCK_HALF_CACHE_NUM 2

#if SCE_ALLOCATION_VERSION == 1


typedef struct Sce_Allocation_Block{
    block_t use_[SCE_BLOCK_USE_MAP_SIZE];
    block_t   inf_;
    block_it  idx_;
    block_it  cache_;
}Sce_Allocation_Block;

typedef struct Sce_Allocation_Pool{
    Sce_Allocation_Block blk_;
    size_t t_size_;
    struct Sce_Allocation_Pool * next_;
}Sce_Allocation_Pool;
static sce_thread_lock_t lock_ = sce_thread_lock_global_define;
sce_define_thread_once_func(os_once_thread_initalized, lock_)

#define access_allocation_pool_memory(blk_) (Sce_Allocation_Pool*)((block_t*)(blk_))
#define access_allocation_block_memory(pl_) (pl_ + 1)
#define access_allocation_block_tail_memory(blks_, ty_, size_) (blks_ + ty_ * size_)
#define is_address_valid_offset(off__, pl__) off__ % (pl__).t_size_ != 0
#define convert_offset_address_use_idx(idx__, pl__) idx__ / (pl__).t_size_
#define sce_align(type___) _Alignof(type___)
void * alloc_head_ = NULL;
void * alloc_tail_ = NULL;


#define system_block_size(block_size_) (sizeof(Sce_Allocation_Pool) + block_size_)

#define sv_alloc_map_idx(sv__idx__) (sv__idx__ / CHAR_BIT)
#define sv_alloc_map_bit_idx(sv__idx__) (sv__idx__ % CHAR_BIT)
#define sv_alloc_map_bit_use(use__, idx__) (use__ & (0x1 << idx__))
#define get_sv_memory_alloc_map(sv_map__) ((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] >> sv_alloc_map_bit_idx((sv_map__).idx_)) & 0x1
#define set_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] |= (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))
#define refresh_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] &= (~(0x1 << sv_alloc_map_bit_idx((sv_map__).idx_)))
#define is_free_sv_memory_alloc_map(sv_map__) (((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] & (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))) == 0)
#define req_align(blk_s___, type_aliment__) ((type_aliment__ - ((blk_s___) % type_aliment__)) % type_aliment__)
#define SCE_ALLOCATION_POOL_INF_FIRST_USE_END (1)
#define SCE_ALLOCATION_POOL_INF_NONE (0)
#define SCE_ALLOCATION_POOL_INF_SETTER(pl___, inf___) ((pl___).blk_.inf_ |= inf___)
#define SCE_ALLOCATION_POOL_INF_CHECK(pl___, inf___) ((pl___).blk_.inf_ & inf___)
#define SCE_ALLOCATION_POOL_INF_CLEAR(pl___, inf___) ((pl___).blk_.inf_ &= (~inf___))

static void * get_sce_system_alloc_block(size_t block_size){
    if(!block_size) return NULL;
    void * block_ = sce_os_alloc(system_block_size(block_size));
    if(is_os_alloc_memory_valid(block_)) return NULL;
    return block_;
}

static void sce_system_allocation_pool(size_t type_){
    if(type_ == 0) return;
    if(type_ > (SIZE_MAX - sizeof(Sce_Allocation_Pool))
        / SCE_BLOCKS_USE_SIZE) {
        return;
    }
    
    void * blk_ = get_sce_system_alloc_block(type_ * SCE_BLOCKS_USE_SIZE);
    if(!blk_) return;
    if(!alloc_head_){
        Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(blk_);
        memset(pl_, 0, sizeof(Sce_Allocation_Pool));
        
        pl_->t_size_ = type_;
        alloc_head_ = blk_;
        alloc_tail_ = blk_;
    }
    else{
        Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(blk_);
        memset(pl_, 0, sizeof(Sce_Allocation_Pool));
        Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_tail_);
        pl_->t_size_ = type_;
        plt_->next_ = pl_;
        alloc_tail_ = blk_;
    }
}

static void * get_speed_valid_allocation_memory(Sce_Allocation_Pool * pl_){
    if(!pl_) return NULL;
    block_t * blk_ = (block_t*)access_allocation_block_memory(pl_);
    size_t type_ = pl_->t_size_;
    block_t use_ = get_sv_memory_alloc_map(pl_->blk_);
    if(use_){
        if(pl_->blk_.cache_ != SCE_BLOCKS_USE_SIZE){
            size_t i_ = 0;
            while (i_ < SCE_BLOCK_USE_MAP_SIZE){
                block_t use_ = *(pl_->blk_.use_ + i_);
                if(!(block_t)~use_) {
                    i_++;
                    continue;
                }
                else{
                    block_t j_ = 0;
                    while (j_ < CHAR_BIT){
                        if(!sv_alloc_map_bit_use(use_, j_)) {
                            i_ = CHAR_BIT * i_ + j_;
                            goto FOUND_LABEL;
                        }
                        j_++;
                    }
                } 
                i_++;
            }
            return NULL;
            FOUND_LABEL:
            pl_->blk_.idx_ = i_;
        }
        else return NULL;
    }
    size_t i_ = pl_->blk_.idx_ * type_;
    set_sv_memory_alloc_map(pl_->blk_);
    if(pl_->blk_.idx_ + 1 < SCE_BLOCKS_USE_SIZE) pl_->blk_.idx_++;
    else SCE_ALLOCATION_POOL_INF_SETTER(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END);
    pl_->blk_.cache_++;
    return (void*)((block_t *) blk_ + i_);
}
static void check_alloc_thread_lock_initalized(void){
    
}
void * sce_speed_align_alloc(size_t type_, size_t align_){

    return NULL;
    
}

void * sce_speed_alloc(size_t type_){
    
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_head_);
    void * blk_ = NULL;
    while(plt_){
        if(plt_->t_size_ == type_){
            blk_ = get_speed_valid_allocation_memory(plt_);
            if(blk_) goto Return_Label;
        }
        plt_ = plt_->next_;
    }
    void * tmp_ = alloc_tail_;
    sce_system_allocation_pool(type_);
    if(tmp_ != alloc_tail_){
        plt_ = access_allocation_pool_memory(alloc_tail_);
        blk_ = get_speed_valid_allocation_memory(plt_);
    }
    else blk_ = NULL;
    Return_Label:
    sce_thread_idle_unlock(lock_);
    return blk_;
}

static block_t get_speed_valid_free_memory(Sce_Allocation_Pool * pl_, void * blk_f_){
    size_t blk_ = (size_t)access_allocation_block_memory(pl_);
    size_t blk_t_ = (size_t)access_allocation_block_tail_memory(blk_, pl_->t_size_, SCE_BLOCKS_USE_SIZE);
    size_t blk_ft = (size_t)blk_f_;
    if(blk_ <= blk_ft && blk_ft < blk_t_){
        size_t idx_ = blk_ft - blk_;
        if (is_address_valid_offset(idx_, *pl_)) return 0x3;
        idx_ = convert_offset_address_use_idx(idx_, *pl_);
        block_t tmp_ = pl_->blk_.idx_;
        pl_->blk_.idx_ = idx_;
        if(SCE_ALLOCATION_POOL_INF_CHECK(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END)) tmp_ = idx_;
        if(is_free_sv_memory_alloc_map(pl_->blk_)) {
            pl_->blk_.idx_ = tmp_;
            return 0x2;
        }
        pl_->blk_.cache_--;
        refresh_sv_memory_alloc_map(pl_->blk_);
        pl_->blk_.idx_ = tmp_;
        return 0x1;
    }
    return 0x0;
}



int sce_speed_free(void * block_){
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    int ret = 0x0;

    if(!block_) {
        ret = 0x1;
        goto Return_Label;
    }
    Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_head_);
    Sce_Allocation_Pool * plt_t_ = NULL;
    while(plt_){
        block_t res_ = get_speed_valid_free_memory(plt_, block_);
        if(res_ == 0x1) {
            Sce_Allocation_Pool * plt_n_ = plt_;
            plt_ = access_allocation_pool_memory(alloc_head_);
            if(!plt_n_->blk_.cache_){
                size_t i_ = 0;
                plt_ = access_allocation_pool_memory(alloc_head_);
                while (plt_){
                    if(plt_n_ != plt_) if(plt_->blk_.cache_ <= SCE_BLOCKS_USE_SIZE / BLOCK_HALF_CACHE) i_++;
                    plt_ = plt_->next_;
                }
                if(i_ >= BLOCK_HALF_CACHE_NUM){
                    Sce_Allocation_Pool * tmp_ = plt_n_->next_;
                    if(!plt_t_) alloc_head_ = tmp_;
                    else plt_t_->next_ = tmp_;
                    if(alloc_tail_ == plt_n_) alloc_tail_ = plt_t_; 
                    sce_os_free((void*)plt_n_, system_block_size(plt_n_->t_size_ * SCE_BLOCKS_USE_SIZE));
                }
            }
            else{
                SCE_ALLOCATION_POOL_INF_CLEAR(*plt_n_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END);
                plt_n_->blk_.idx_ = 0;
            }
            ret = 0x1;
            goto Return_Label;
        }
        if(res_ == 0x2) {
            ret = 0x2;
            goto Return_Label;
        }
        if(res_ == 0x3) {
            ret = 0x3;
            goto Return_Label;

        }
        if(plt_t_) plt_t_ = plt_t_->next_;
        if(!plt_t_) plt_t_ = plt_;
        plt_ = plt_->next_;
    }
    
    ret = 0x4;
    Return_Label:
    sce_thread_idle_unlock(lock_);
    return ret;
}
int sce_speed_alloc_leak(){
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    int res_ = SCE_SPEED_ALLOC_NO_LEAK;
    Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(alloc_head_);
    while(pl_){
        if(pl_->blk_.cache_) {
            res_ = SCE_SPEED_ALLOC_LEAK;
            break;
        }
        pl_ = pl_->next_;
    }
    sce_thread_idle_unlock(lock_);
    return res_;
}

#elif SCE_ALLOCATION_VERSION == 2





typedef struct Sce_Allocation_Block{
    block_t use_[SCE_BLOCK_USE_MAP_SIZE];
    block_t   inf_;
    block_it  idx_;
    block_it  cache_;
}Sce_Allocation_Block;

typedef struct Sce_Allocation_Pool{
    Sce_Allocation_Block blk_;
    size_t t_size_;
    struct Sce_Allocation_Pool * next_;
}Sce_Allocation_Pool;
static sce_thread_lock_t lock_ = sce_thread_lock_global_define;
sce_define_thread_once_func(os_once_thread_initalized, lock_)

#define access_allocation_pool_memory(blk_) (Sce_Allocation_Pool*)((block_t*)(blk_))
#define access_allocation_block_memory(pl_) (pl_ + 1)
#define access_allocation_block_tail_memory(blks_, ty_, size_) (blks_ + ty_ * size_)
#define is_address_valid_offset(off__, pl__) off__ % (pl__).t_size_ != 0
#define convert_offset_address_use_idx(idx__, pl__) idx__ / (pl__).t_size_
#define sce_align(type___) _Alignof(type___)
void * alloc_head_ = NULL;
void * alloc_tail_ = NULL;


#define system_block_size(block_size_) (sizeof(Sce_Allocation_Pool) + block_size_)

#define sv_alloc_map_idx(sv__idx__) (sv__idx__ / CHAR_BIT)
#define sv_alloc_map_bit_idx(sv__idx__) (sv__idx__ % CHAR_BIT)
#define sv_alloc_map_bit_use(use__, idx__) (use__ & (0x1 << idx__))
#define get_sv_memory_alloc_map(sv_map__) ((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] >> sv_alloc_map_bit_idx((sv_map__).idx_)) & 0x1
#define set_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] |= (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))
#define refresh_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] &= (~(0x1 << sv_alloc_map_bit_idx((sv_map__).idx_)))
#define is_free_sv_memory_alloc_map(sv_map__) (((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] & (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))) == 0)
#define req_align(blk_s___, type_aliment__) ((type_aliment__ - ((blk_s___) % type_aliment__)) % type_aliment__)
#define SCE_ALIGN_16BYTE (1 << 4)
#define SCE_ALIGN_32BYTE (1 << 5)
#define SCE_ALIGN_64BYTE (1 << 6)
#define SCE_ALIGN_128BYTE (1 << 7)
#define SCE_ALLOCATION_POOL_INF_FIRST_USE_END (1)
#define SCE_ALLOCATION_POOL_INF_NONE (0)
#define SCE_ALLOCATION_POOL_INF_SETTER(pl___, inf___) ((pl___).blk_.inf_ |= inf___)
#define SCE_ALLOCATION_POOL_INF_CHECK(pl___, inf___) ((pl___).blk_.inf_ & inf___)
#define SCE_ALLOCATION_POOL_INF_CLEAR(pl___, inf___) ((pl___).blk_.inf_ &= (~inf___))
static void * get_sce_system_alloc_block(size_t block_size){
    if(!block_size) return NULL;
    void * block_ = sce_os_alloc(system_block_size(block_size));
    if(is_os_alloc_memory_valid(block_)) return NULL;
    return block_;
}

static void sce_system_allocation_pool(size_t type_, size_t align_, block_t align_bit_){
    if(type_ == 0) return;
    size_t req_sum_sz = req_align(sizeof(Sce_Allocation_Pool), align_);
    if (req_sum_sz > SIZE_MAX - sizeof(Sce_Allocation_Pool)) return;
    size_t overhead_ = sizeof(Sce_Allocation_Pool) + req_sum_sz;
    if (type_ > (SIZE_MAX - overhead_) / SCE_BLOCKS_USE_SIZE) return;
    void * blk_ = get_sce_system_alloc_block(req_sum_sz + type_ * SCE_BLOCKS_USE_SIZE);
    //size_t user_size = type_ * SCE_BLOCKS_USE_MAP_SIZE;
    if(!blk_) return;
    if(!alloc_head_){
        Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(blk_);
        memset(pl_, 0, sizeof(Sce_Allocation_Pool));
        pl_->blk_.inf_ |= align_bit_;
        pl_->t_size_ = type_;
        alloc_head_ = blk_;
        alloc_tail_ = blk_;
    }
    else{
        Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(blk_);
        memset(pl_, 0, sizeof(Sce_Allocation_Pool));
        Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_tail_);
        pl_->blk_.inf_ |= align_bit_;
        pl_->t_size_ = type_;
        plt_->next_ = pl_;
        alloc_tail_ = blk_;
    }
}
static size_t get_bit_align_size(block_t align_){
    size_t adv_ = sizeof(Sce_Allocation_Pool);
    if((align_ >> 4) & (SCE_ALIGN_16BYTE >> 4)) adv_ = 16;
    else if((align_ >> 4) & (SCE_ALIGN_32BYTE >> 4)) adv_ = 32;
    else if((align_ >> 4) & (SCE_ALIGN_64BYTE >> 4)) adv_ = 64;
    else if((align_ >> 4) & (SCE_ALIGN_128BYTE >> 4)) adv_ = 128;
    return adv_;
}

static block_t * align_address_block(block_t * blk_, block_t align_){
    size_t adv_ = get_bit_align_size(align_);
    return blk_ + req_align(sizeof(Sce_Allocation_Pool), adv_);
}

static void * get_speed_valid_allocation_memory(Sce_Allocation_Pool * pl_){
    if(!pl_) return NULL;
    block_t * blk_ = (block_t*)access_allocation_block_memory(pl_);
    blk_ = align_address_block(blk_, pl_->blk_.inf_);
    size_t type_ = pl_->t_size_;
    block_t use_ = get_sv_memory_alloc_map(pl_->blk_);
    if(use_){
        if(pl_->blk_.cache_ != SCE_BLOCKS_USE_SIZE){
            size_t i_ = 0;
            while (i_ < SCE_BLOCK_USE_MAP_SIZE){
                block_t use_ = *(pl_->blk_.use_ + i_);
                if(!(block_t)~use_) {
                    i_++;
                    continue;
                }
                else{
                    block_t j_ = 0;
                    while (j_ < CHAR_BIT){
                        if(!sv_alloc_map_bit_use(use_, j_)) {
                            i_ = CHAR_BIT * i_ + j_;
                            goto FOUND_LABEL;
                        }
                        j_++;
                    }
                } 
                i_++;
            }
            return NULL;
            FOUND_LABEL:
            pl_->blk_.idx_ = i_;
        }
        else return NULL;
    }
    size_t i_ = pl_->blk_.idx_ * type_;
    set_sv_memory_alloc_map(pl_->blk_);
    if(pl_->blk_.idx_ + 1 < SCE_BLOCKS_USE_SIZE) pl_->blk_.idx_++;
    else SCE_ALLOCATION_POOL_INF_SETTER(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END);
    pl_->blk_.cache_++;
    return (void*)((block_t *) blk_ + i_);
}

static void check_alloc_thread_lock_initalized(void){}








#define align_bit_test(src1___, src2___) (src1___ ? (((src1___ >> 4) & (src2___ >> 4) ) != 0) : src2___ == 0)
void * sce_speed_align_alloc(size_t type_, size_t align_){
    block_t align_bit_ = 0;
    if(align_ == sce_align(Sce_Allocation_Pool)) align_bit_ = 0;
    else if(align_ == 16) align_bit_ |= SCE_ALIGN_16BYTE;
    else if(align_ == 32) align_bit_ |= SCE_ALIGN_32BYTE;
    else if(align_ == 64) align_bit_ |= SCE_ALIGN_64BYTE;
    else if(align_ == 128) align_bit_ |= SCE_ALIGN_128BYTE;
    else return NULL;
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_head_);
    void * blk_ = NULL;
    while(plt_){
        if(plt_->t_size_ == type_ &&  align_bit_test(align_bit_, plt_->blk_.inf_)){
            blk_ = get_speed_valid_allocation_memory(plt_);
            if(blk_) goto Return_Label;
        }
        plt_ = plt_->next_;
    }
    void * tmp_ = alloc_tail_;
    sce_system_allocation_pool(type_, align_, align_bit_);
    if(tmp_ != alloc_tail_){
        plt_ = access_allocation_pool_memory(alloc_tail_);
        blk_ = get_speed_valid_allocation_memory(plt_);
    }
    else blk_ = NULL;
    Return_Label:
    sce_thread_idle_unlock(lock_);
    return blk_;
}

void * sce_speed_alloc(size_t type_){
    return sce_speed_align_alloc(type_, sce_align(Sce_Allocation_Pool));
}

static block_t get_speed_valid_free_memory(Sce_Allocation_Pool * pl_, void * blk_f_){
    size_t blk_ = (size_t)align_address_block(access_allocation_block_memory(pl_), pl_->blk_.inf_);
    size_t blk_t_ = (size_t)access_allocation_block_tail_memory(blk_, pl_->t_size_, SCE_BLOCKS_USE_SIZE);
    size_t blk_ft = (size_t)blk_f_;
    if(blk_ <= blk_ft && blk_ft < blk_t_){
        size_t idx_ = blk_ft - blk_;
        if (is_address_valid_offset(idx_, *pl_))return 0x3;
        idx_ = convert_offset_address_use_idx(idx_, *pl_);
        if(SCE_ALLOCATION_POOL_INF_CHECK(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END)) pl_->blk_.idx_ = idx_;
        //pl_->blk_.idx_ = idx_;
        if(is_free_sv_memory_alloc_map(pl_->blk_)) return 0x2;
        pl_->blk_.cache_--;
        refresh_sv_memory_alloc_map(pl_->blk_);
        return 0x1;
    }
    return 0x0;
}



int sce_speed_free(void * block_){
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    int ret = 0x0;

    if(!block_) {
        ret = 0x1;
        goto Return_Label;
    }
    Sce_Allocation_Pool * plt_ = access_allocation_pool_memory(alloc_head_);
    Sce_Allocation_Pool * plt_t_ = NULL;
    while(plt_){
        block_t res_ = get_speed_valid_free_memory(plt_, block_);
        if(res_ == 0x1) {
            Sce_Allocation_Pool * plt_n_ = plt_;
            plt_ = access_allocation_pool_memory(alloc_head_);
            if(!plt_n_->blk_.cache_){
                size_t i_ = 0;
                plt_ = access_allocation_pool_memory(alloc_head_);
                while (plt_){
                    if(plt_n_ != plt_) if(plt_->blk_.cache_ <= SCE_BLOCKS_USE_SIZE / BLOCK_HALF_CACHE) i_++;
                    plt_ = plt_->next_;
                }
                if(i_ >= BLOCK_HALF_CACHE_NUM){
                    Sce_Allocation_Pool * tmp_ = plt_n_->next_;
                    if(!plt_t_) alloc_head_ = tmp_;
                    else plt_t_->next_ = tmp_;
                    if(alloc_tail_ == plt_n_) alloc_tail_ = plt_t_;
                    size_t tmp_align_ = get_bit_align_size(plt_n_->blk_.inf_);
                    size_t req_sz_ = req_align(sizeof(Sce_Allocation_Pool), tmp_align_);
                    sce_os_free((void*)plt_n_, system_block_size(req_sz_ + plt_n_->t_size_ * SCE_BLOCKS_USE_SIZE));
                }
                else {
                    plt_n_->blk_.idx_ = 0;
                    SCE_ALLOCATION_POOL_INF_CLEAR(*plt_n_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END);
                }
            }
            ret = 0x1;
            goto Return_Label;
        }
        if(res_ == 0x2) {
            ret = 0x2;
            goto Return_Label;
        }
        if(res_ == 0x3) {
            ret = 0x3;
            goto Return_Label;

        }
        if(plt_t_) plt_t_ = plt_t_->next_;
        if(!plt_t_) plt_t_ = plt_;
        plt_ = plt_->next_;
    }
    ret = 0x4;
    Return_Label:
    sce_thread_idle_unlock(lock_);
    return ret;
}




#else

typedef struct Sce_Allocation_Block{
    block_t use_[SCE_BLOCK_USE_MAP_SIZE];
    block_it  idx_;
    block_it  cache_;
    block_t   inf_;
}Sce_Allocation_Block;
typedef struct Sce_Allocation_Pool{
    Sce_Allocation_Block blk_;
    struct Sce_Allocation_Pool * next_;
}Sce_Allocation_Pool;
typedef struct Sce_Allocation_Type_Pool{
    size_t type_;
    Sce_Allocation_Pool * head_;
    Sce_Allocation_Pool * tail_;
    struct Sce_Allocation_Type_Pool * next;
}Sce_Allocation_Type_Pool;

static sce_thread_lock_t lock_ = sce_thread_lock_global_define;
sce_define_thread_once_func(os_once_thread_initalized, lock_)

//#define access_allocation_pool_memory(blk_) (Sce_Allocation_Pool*)((block_t*)(blk_))
//#define access_allocation_block_memory(pl_) (pl_ + 1)
//#define access_allocation_block_tail_memory(blks_, ty_, size_) (blks_ + ty_ * size_)
#define align_size_t _Alignof(Sce_Allocation_Type_Pool *)
typedef struct Sce_Allocation_Root{
    void * head_;
    void * tail_;
}Sce_Allocation_Root;
Sce_Allocation_Root root_ = {0};
#define system_block_size(block_size_) (sizeof(Sce_Allocation_Pool) + block_size_)
#define system_type_block_size(block_size_) (sizeof(Sce_Allocation_Type_Pool) + sizeof(Sce_Allocation_Pool) + block_size_)
#define type_size_t sizeof(Sce_Allocation_Type_Pool *)
#define req_align(blk_s___, type_aliment__) ((type_aliment__ - ((blk_s___) % type_aliment__)) % type_aliment__)
#define req_block_type_size(type___) (type_size_t + type___ + req_align(type___, align_size_t))

#define access_allocation_type_in_pool_memory(plt____) (plt____ + 1)
#define access_allocation_pool_memory(blk_) (Sce_Allocation_Pool*)((block_t*)(blk_))
#define access_allocation_block_memory(pl_) (pl_ + 1)
#define access_allocation_block_tail_memory(blks_, ty_, size_) (blks_ + (ty_ + type_size_t) * size_)
#define sv_alloc_map_idx(sv__idx__) (sv__idx__ / CHAR_BIT)
#define sv_alloc_map_bit_idx(sv__idx__) (sv__idx__ % CHAR_BIT)
#define sv_alloc_map_bit_use(use__, idx__) (use__ & (0x1 << idx__))
#define get_sv_memory_alloc_map(sv_map__) ((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] >> sv_alloc_map_bit_idx((sv_map__).idx_)) & 0x1
#define set_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] |= (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))
#define refresh_sv_memory_alloc_map(sv_map__) (sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] &= (~(0x1 << sv_alloc_map_bit_idx((sv_map__).idx_)))
#define is_free_sv_memory_alloc_map(sv_map__) (((sv_map__).use_[sv_alloc_map_idx((sv_map__).idx_)] & (0x1 << sv_alloc_map_bit_idx((sv_map__).idx_))) == 0)
#define is_address_valid_offset(off__, ty__, inf_size__, align_size__) off__ % (ty__ + inf_size__ + align_size__) != 0
#define convert_offset_address_use_idx(idx__, ty__, inf_size__, align_size__) idx__ / (ty__ + inf_size__ + align_size__)
#define SCE_ALLOCATION_POOL_INF_FIRST_USE_END (1)
#define SCE_ALLOCATION_POOL_INF_CLEAR (0)
#define SCE_ALLOCATION_POOL_INF_SETTER(pl___, inf___) ((pl___).blk_.inf_ |= inf___)
#define SCE_ALLOCATION_POOL_INF_CHECK(pl___, inf___) ((pl___).blk_.inf_ & inf___)

static void * get_sce_system_alloc_block(size_t block_size){
    if(!block_size) return NULL;
    void * block_ = sce_os_alloc(system_block_size(block_size));
    if(is_os_alloc_memory_valid(block_)) return NULL;
    return block_;
}

static void * get_sce_system_alloc_type_block(size_t block_size){
    if(!block_size) return NULL;
    void * block_ = sce_os_alloc(system_type_block_size(block_size));
    if(is_os_alloc_memory_valid(block_)) return NULL;
    return block_;
}

static void sce_system_allocation_pool(Sce_Allocation_Type_Pool * root_, size_t type_){
    if(type_ == 0) return;
    if(req_block_type_size(type_) > (SIZE_MAX - sizeof(Sce_Allocation_Pool))
        / SCE_BLOCKS_USE_SIZE) {
        return;
    }
    void * blk_ = get_sce_system_alloc_block(req_block_type_size(type_) * SCE_BLOCKS_USE_SIZE);
    //size_t user_size = type_ * SCE_BLOCKS_USE_MAP_SIZE;
    if(!blk_) return;
    Sce_Allocation_Pool * pl_ = access_allocation_pool_memory(blk_);
    sce_alloc_c_memset(pl_, Sce_Allocation_Pool);

    if(!root_->head_){
        root_->head_ = pl_;
        root_->tail_ = pl_;

    }
    else{
        root_->tail_->next_ = pl_;
        root_->tail_ = pl_;
    }
}

static void sce_system_allocation_type_pool(size_t type_){
    if(type_ == 0) return;
    if(type_size_t + type_ > (SIZE_MAX - sizeof(Sce_Allocation_Type_Pool)
    - sizeof(Sce_Allocation_Pool))
    / SCE_BLOCKS_USE_SIZE) {
        return;
    }
    void * blk_ = get_sce_system_alloc_type_block((type_size_t + type_ + req_align(type_, align_size_t)) * SCE_BLOCKS_USE_SIZE);
    if(!blk_) return;
    Sce_Allocation_Type_Pool * ty_ = (Sce_Allocation_Type_Pool *)blk_;
    Sce_Allocation_Pool * pl_ = (Sce_Allocation_Pool*)access_allocation_type_in_pool_memory(ty_);
    ty_->head_ = pl_;
    ty_->tail_ = pl_;
    ty_->type_ = type_;
    sce_alloc_c_memset(pl_, Sce_Allocation_Pool);
    ty_->next = NULL;

    if(!root_.head_){
        root_.head_ = ty_;
        root_.tail_ = ty_;
    }
    else{
        Sce_Allocation_Type_Pool * tpl_ = (Sce_Allocation_Type_Pool *)root_.tail_;
        tpl_->next = ty_;
        root_.tail_ = ty_;
    }
}

static Sce_Allocation_Type_Pool * search_type_pool(size_t type_){
    Sce_Allocation_Type_Pool * tpl_ = root_.head_;
    while(tpl_){
        if(tpl_->type_ == type_) return tpl_;
        tpl_ = tpl_->next;
    }
    return NULL;
}
static void * get_speed_valid_allocation_memory(Sce_Allocation_Pool * pl_, size_t type_, Sce_Allocation_Type_Pool * tp_){
    if(!pl_) return NULL;
    block_t * blk_ = (block_t*)access_allocation_block_memory(pl_);
    block_t use_ = get_sv_memory_alloc_map(pl_->blk_);
    if(use_){
        if(pl_->blk_.cache_ != SCE_BLOCKS_USE_SIZE){
            size_t i_ = 0;
            while (i_ < SCE_BLOCK_USE_MAP_SIZE){
                block_t use_ = *(pl_->blk_.use_ + i_);
                if(!(block_t)~use_) {
                    i_++;
                    continue;
                }
                else{
                    block_t j_ = 0;
                    while (j_ < CHAR_BIT){
                        if(!sv_alloc_map_bit_use(use_, j_)) {
                            i_ = CHAR_BIT * i_ + j_;
                            goto FOUND_LABEL;
                        }
                        j_++;
                    }
                } 
                i_++;
            }
            return NULL;
            FOUND_LABEL:
            pl_->blk_.idx_ = i_;
        }
        else return NULL;
    }
    size_t stride_ = type_size_t + type_
               + req_align(type_, align_size_t);
    size_t i_ = pl_->blk_.idx_ * stride_;
    set_sv_memory_alloc_map(pl_->blk_);
    if(pl_->blk_.idx_ + 1 < SCE_BLOCKS_USE_SIZE) pl_->blk_.idx_++;
    else SCE_ALLOCATION_POOL_INF_SETTER(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END);
    pl_->blk_.cache_++;
    Sce_Allocation_Type_Pool ** i_ptl_ = (Sce_Allocation_Type_Pool**)((block_t *) blk_ + i_);
    //printf("DEBUG OUT %zu\n", ((block_t *) blk_ + i_ + type_size_t));
    *i_ptl_ = tp_;
    return (void*)((block_t *) blk_ + i_ + type_size_t);
}

void * get_speed_valid_allocation_memory_in_pool(Sce_Allocation_Type_Pool * pl_){
    Sce_Allocation_Pool * plt_ = pl_->head_;
    void * blk_ = NULL;
    while(plt_){
        blk_ = get_speed_valid_allocation_memory(plt_, pl_->type_, pl_);
        if(blk_) return blk_;
        plt_ = plt_->next_;
    }
    Sce_Allocation_Pool * tail_ = pl_->tail_;
    sce_system_allocation_pool(pl_, pl_->type_);
    if(tail_ != pl_->tail_) blk_ = get_speed_valid_allocation_memory(pl_->tail_, pl_->type_, pl_);
    return blk_;
}
void * sce_speed_align_alloc(size_t type_, size_t align_){
    size_t sz_ = req_align(sizeof(Sce_Allocation_Pool), align_);
    return NULL;

}
void * sce_speed_alloc(size_t type_){
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    Sce_Allocation_Type_Pool * tpl_ = search_type_pool(type_);
    void * blk_ = NULL;

    if(!tpl_){
        Sce_Allocation_Type_Pool * tpl_t_ = root_.tail_;
        sce_system_allocation_type_pool(type_);
        if(tpl_t_ != root_.tail_){
            tpl_t_ = (Sce_Allocation_Type_Pool *)root_.tail_;
            blk_ = get_speed_valid_allocation_memory(tpl_t_->head_, type_, tpl_t_);
        }
    }
    else{
        blk_ = get_speed_valid_allocation_memory_in_pool(tpl_);
    }
    sce_thread_idle_unlock(lock_);
    return blk_;
}
static block_t get_speed_valid_free_memory(Sce_Allocation_Pool * pl_, void * blk_f_, size_t type_){
    size_t blk_ = (size_t)access_allocation_block_memory(pl_);
    size_t blk_t_ = (size_t)access_allocation_block_tail_memory(blk_, type_, SCE_BLOCKS_USE_SIZE);
    size_t blk_ft = (size_t)blk_f_;
    if(blk_ft == blk_) return 0x3;
    if(blk_ <= blk_ft && blk_ft < blk_t_){
        size_t idx_ = blk_ft - blk_ - type_size_t;
        if (is_address_valid_offset(idx_, type_, type_size_t, req_align(type_, align_size_t)))return 0x3;
        idx_ = convert_offset_address_use_idx(idx_, type_, type_size_t, req_align(type_, align_size_t));
        block_t tmp_ = pl_->blk_.idx_;
        if(SCE_ALLOCATION_POOL_INF_CHECK(*pl_, SCE_ALLOCATION_POOL_INF_FIRST_USE_END)) tmp_ = idx_;
        if(is_free_sv_memory_alloc_map(pl_->blk_)) {
            pl_->blk_.idx_ = tmp_;
            return 0x2;
        }
        pl_->blk_.cache_--;
        refresh_sv_memory_alloc_map(pl_->blk_);
        pl_->blk_.idx_ = tmp_;
        return 0x1;
    }
    return 0x0;
}
#define access_block_to_user_inf_type_pool(block___, type_size___)\
 *(Sce_Allocation_Type_Pool**)((block_t*)block_ - type_size___)
#define resolve_type_block_use_size(blk_ty___, head_ty_size___, head_align_size___)\
(blk_ty___ + head_ty_size___ + req_align(blk_ty___, head_align_size___))
int sce_speed_free(void * block_){
    sce_thread_lock_once_initalized(lock_, os_once_thread_initalized);
    sce_thread_idle_lock(lock_);
    int ret = 0x0;
    if(!block_) {
        ret = 0x1;
        goto Return_Label;
    }
    Sce_Allocation_Type_Pool * plt_ty_ = access_block_to_user_inf_type_pool(block_, type_size_t);

    Sce_Allocation_Pool * plt_ = plt_ty_->head_;
    Sce_Allocation_Pool * plt_t_ = NULL;
    while(plt_){
        block_t res_ = get_speed_valid_free_memory(plt_, block_, plt_ty_->type_);
        if(res_ == 0x1) {
            Sce_Allocation_Pool * plt_n_ = plt_;
            plt_ = plt_ty_->head_;
            if(!plt_n_->blk_.cache_){
                size_t i_ = 0;
                plt_ = plt_ty_->head_;
                while (plt_){
                    if(plt_n_ != plt_) if(plt_->blk_.cache_ <= SCE_BLOCKS_USE_SIZE / BLOCK_HALF_CACHE) i_++;
                    plt_ = plt_->next_;
                }
                if(i_ >= BLOCK_HALF_CACHE_NUM){
                    Sce_Allocation_Pool * tmp_ = plt_n_->next_;
                    if(!plt_t_) plt_ty_->head_ = tmp_;
                    else plt_t_->next_ = tmp_;
                    if(plt_ty_->tail_ == plt_n_) plt_ty_->tail_ = plt_t_; 

                    sce_os_free((void*)plt_n_, system_block_size((
                        resolve_type_block_use_size(
                            plt_ty_->type_, type_size_t, align_size_t) 
                        * SCE_BLOCKS_USE_SIZE)));
                }
            }
            ret = 0x1;
            goto Return_Label;
        }
        if(res_ == 0x2) {
            ret = 0x2;
            goto Return_Label;
        }
        if(res_ == 0x3) {
            ret = 0x3;
            goto Return_Label;

        }
        if(plt_t_) plt_t_ = plt_t_->next_;
        if(!plt_t_) plt_t_ = plt_;
        plt_ = plt_->next_;
    }
    plt_ty_ = plt_ty_->next;
    ret = 0x4;
    Return_Label:
    sce_thread_idle_unlock(lock_);
    return ret;
}

#endif