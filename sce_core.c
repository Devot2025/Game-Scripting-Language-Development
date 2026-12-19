#include "sce_core.h"
Sce_Core_Status new_sce_compiler_core(FILE * out_fp_){
    Sce_Core_Status dst_ = {0};
    dst_.out_fp_ = out_fp_;
}
size_t sce_load_resolve_file_path(const char * path_){
    char * b_ = strrchr(path_, '/');
    if(!b_) return 0;
    else return (size_t)(b_ - path_) + 1;
}

void sce_analysis_resolve_file_path(Sce_Core_Status * core_, const char * path_){
    char * b_ = strrchr(path_, '/');
    if(!b_) core_->resolve_idx_ = 0;
    else core_->resolve_idx_= (size_t)(b_ - path_);
    core_->resolve_path_ = path_;
}
