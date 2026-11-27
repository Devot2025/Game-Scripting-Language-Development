#include "sce_ir_helper.h"
static inline bool create_bc_file(Sce_Binary_Section * bc_, const uint8_t * name_){
	FILE * fp = fopen(name_, "wb");
    if(!fp) return false;
	uint32_t c = bc_->count;
	fwrite("SCE", sizeof(uint8_t), sizeof("SCE"), fp);
    fwrite("DBG", sizeof(uint8_t), sizeof("DBG"), fp);	
	fwrite("BCC", sizeof(uint8_t), sizeof("BCC"), fp);
	fwrite("CST", sizeof(uint8_t), sizeof("CST"), fp);
	uint64_t size_ = bc_->bytes.len_;
	fwrite(&size_, sizeof(uint64_t), 1, fp);
	fwrite(bc_->bytes.c_bytes_, sizeof(uint8_t), size_, fp);
	fwrite("SDL", sizeof(uint8_t), sizeof("SDL"), fp);//speed-dynamic-link
	size_ = bc_->d_count;
	fwrite(&size_, sizeof(uint64_t), 1, fp);
	for (size_t i = 0; i < bc_->d_count; i++){
		fwrite(bc_->os_dy_link[i].path_, sizeof(uint8_t), strlen(bc_->os_dy_link[i].path_) + 1, fp);
	}
	fwrite("BGN", sizeof(uint8_t), sizeof("BGN"), fp);
	fwrite(&c, sizeof(uint32_t), 1, fp);
	for(size_t i = 0; i < bc_->count; ++i){
		fwrite(&bc_->instructions[i].sce_bmr_code, sizeof(Sce_Binary_Instruction), 1, fp);
		fwrite(&bc_->instructions[i].ope1, sizeof(uint32_t), 1, fp);
		switch (bc_->instructions[i].sce_bmr_code){
			case E_SCE_BINARY_INST_NAME__:
			case E_SCE_BINARY_INST_LABEL__:
			case E_SCE_BINARY_INST_MOV__:
			case E_SCE_BINARY_INST_NMOV__:
			case E_SCE_BINARY_INST_MMOV__:
			case E_SCE_BINARY_INST_MRMOV__:
			case E_SCE_BINARY_INST_ALLOC__:
			case E_SCE_BINARY_INST_CALL__:
			case E_SCE_BINARY_INST_ACCESS_MEM_MEMBER__:
			case E_SCE_BINARY_INST_ACCESS_LABEL_MEMBER__:
			case E_SCE_BINARY_INST_ACCESS_DLL_SYMBOLS__:
			case E_SCE_BINARY_INST_LINK_FUNCTION__:
			fwrite(bc_->instructions[i].scope2, sizeof(uint8_t), strlen(bc_->instructions[i].scope2), fp);
			break;
		default:
			fwrite(&bc_->instructions[i].ope2, sizeof(uint32_t), 1, fp);
			break;
		}
	}
	fwrite("END", sizeof(uint8_t), sizeof("END"), fp);
	fclose(fp);
    return true;
}
