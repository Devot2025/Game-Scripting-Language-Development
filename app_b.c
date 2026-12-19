#include "sce_run.h"
#include "scb_file_process.h"
int main(int argc, char ** argv){
    if(argc > 3){
        fprintf(stderr, "");
        return EXIT_FAILURE;
    }
    const char * path_ = argc > 1 ? argv[1] : "test.scb";
    const char * event = argc > 1 ? argv[2] : "EVENT1";
    Sce_Binary_Section bs_ = {0};
    
	Sce_VM_Context ctx_;
    start_sce_vm_context(&ctx_, bs_);
    do{
        run_sce_vm_context(&ctx_.ctx_, (const uint8_t*)event);
        int i;
        printf("\n\nend(True : False, 1 : 0) => ");
        scanf("%d", &i);
        if(i) break;
        sce_rflush(stdin);
    }while(1);
    bool runtime_error = ctx_.ctx_.ctx_status.vm_error_status.unwind_ != SCE_OS_EXCEPTION;
    delete_sce_binary_instructions(&bs_);
    run_vm_context_symbol(&ctx_.ctx_);
    delete_run_vm_ctx(&ctx_.ctx_);
    dump_sce_speed_alloc_leak(stdout);
    return EXIT_SUCCESS;
}
