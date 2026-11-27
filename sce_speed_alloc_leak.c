#include "sce_speed_alloc_leak.h"
#include "sce_speed_alloc.h"
#include "stdio.h"
#include "stdlib.h"
void dump_sce_speed_alloc_leak(FILE * fp_){
    int i = sce_speed_alloc_leak();
    if(i == SCE_SPEED_ALLOC_LEAK){
        fprintf(fp_, "[FATAL] : Sce Memory allocation leak detected.\n");
        abort();
    }
    else
        fprintf(fp_, "[INFO] : No memory allocation leak detected.\n");
}
