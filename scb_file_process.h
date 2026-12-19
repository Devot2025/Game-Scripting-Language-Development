#include "sce_ir_helper.h"

const char SCE_BINARY_SIGNATURE[] = "SCE";
const char SCE_BC_HEADER_FILE[] = "SEO%";/*SPEED BINARY CODE*/
const char SCE_BC_Attribute_FILE[] = "SCA%";
const char SCE_BC_SECTION_TABLES[] = ".SST";
const char SCE_SPEED_DYNAMIC_LINK_TABLE[] = ".SDL";
const char SCE_BC_PROGRAM_SECTION[] = ".TEXT";
const char SCE_BC_READ_ONLY_SECTION[] = ".ROD";
const char SCE_BC_BEG[] = ".BEG";
const char SCE_BC_END[] = ".END";
const char SCE_BC_DEBUG_DATA[]  = "DSC";
const char SCE_BC_LOAD_OBJECT_SECTION[]  = ".SLO";
#define cstrl_sizeof(str___) sizeof(str___) - 1
#define cstlfwrite(str___, fp___) fwrite(str___, 1, cstrl_sizeof(str___), fp___);
#define cstlfread(dstr___, fp___) fread(dstr___, 1, cstrl_sizeof(dstr___), fp___);
#define SCE_UNKOWN_ENDIAN_ARCH (0x0)
#define SCE_LITTLE_ENDIAN_ARCH 0x1
#define SCE_BIG_ENDIAN_ARCH 0x2
#define SCE_DYNAMIC_RELOCATION ((0x1 << 4) | ((0xFF) >> 4))
#define SCE_FREE_SECTION 0xFF

#define SCE_UNKOWN_LOAD_OBJECT (0x0)
#define SCE_INTERNAL_LOAD_OBJECT (0x1)
#define SCE_EXTERNAL_LOAD_OBJECT (0x2)
#define SCE_PROTECTED_INTERNAL_LOAD_OBJECT (0x3)
#define SCE_EXECUTABLE_OBJECT (0x4)
#define SCE_BC_SDL_NATIVE_CODE 0
#define SCE_BC_IS_RELEASE (0x0)
#define SCE_BC_IS_DEBUG (0x1)
typedef struct Sce_File_Section{
	union{
		uint64_t offset_;
		long toffset_;
	};
	uint64_t size_;
}Sce_File_Section;
static inline bool create_bc_file(Sce_Binary_Section * bc_, const uint8_t * name_){
	FILE * fp = fopen((const char *)name_, "wb");
    if(!fp) return false;
	const uint8_t sce_object_arch = SCE_LITTLE_ENDIAN_ARCH | SCE_DYNAMIC_RELOCATION;
	const uint8_t so_ = SCE_EXECUTABLE_OBJECT;
	cstlfwrite(SCE_BINARY_SIGNATURE, fp);
	cstlfwrite(SCE_BC_HEADER_FILE, fp);
	fwrite(&sce_object_arch, sizeof(uint8_t), 1, fp);
	fwrite(&so_, sizeof(uint8_t), 1, fp);
	cstlfwrite(SCE_BC_Attribute_FILE, fp);
	static uint8_t sce_debug_value = SCE_BC_IS_DEBUG;
	fwrite(&sce_debug_value, sizeof(uint8_t), 1, fp);

	cstlfwrite(SCE_BC_BEG, fp);
	cstlfwrite(SCE_BC_SECTION_TABLES, fp);
	Sce_File_Section rod_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->bytes.len_};
	Sce_File_Section text_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->count};
	Sce_File_Section dl_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->d_count};
	Sce_File_Section lo_sec_ = {.offset_ = 0, .size_ = (uint64_t)0};
	cstlfwrite(SCE_SPEED_DYNAMIC_LINK_TABLE, fp);
	dl_sec_.toffset_ = ftell(fp);
	fwrite(&dl_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&dl_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_READ_ONLY_SECTION, fp);
	rod_sec_.toffset_ = ftell(fp);

	fwrite(&rod_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&rod_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_PROGRAM_SECTION, fp);
	text_sec_.toffset_ = ftell(fp);

	fwrite(&text_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&text_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_LOAD_OBJECT_SECTION, fp);
	lo_sec_.toffset_ = ftell(fp);
	fwrite(&lo_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&lo_sec_.size_, sizeof(uint64_t), 1, fp);

	cstlfwrite(SCE_SPEED_DYNAMIC_LINK_TABLE, fp);
	const uint8_t sdl_binary_ = SCE_BC_SDL_NATIVE_CODE;
	fwrite(&sdl_binary_, sizeof(uint8_t), 1, fp);
	
	for (size_t i = 0; i < dl_sec_.size_; i++) fwrite(bc_->os_dy_link[i].path_, sizeof(uint8_t), strlen((const char*)bc_->os_dy_link[i].path_) + 1, fp);
	long t_ = ftell(fp);
	fseek(fp, dl_sec_.toffset_, SEEK_SET);
	uint64_t r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);

	cstlfwrite(SCE_BC_PROGRAM_SECTION, fp);
	fwrite(bc_->instructions, sizeof(Sce_Binary_Machine_Instructions), text_sec_.size_, fp);
	t_ = ftell(fp);
	fseek(fp, text_sec_.toffset_, SEEK_SET);
	r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);
	cstlfwrite(SCE_BC_READ_ONLY_SECTION, fp);
	fwrite(bc_->bytes.c_bytes_, sizeof(uint8_t), rod_sec_.size_, fp);
	t_ = ftell(fp);
	fseek(fp, rod_sec_.toffset_, SEEK_SET);
	r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);
	cstlfwrite(SCE_BC_LOAD_OBJECT_SECTION, fp);
	cstlfwrite(SCE_BC_DEBUG_DATA, fp);
	cstlfwrite(SCE_BC_END, fp);
	fclose(fp);
    return true;
}
static inline bool read_bc_file(Sce_Binary_Section * bc_, const uint8_t * name_){
	FILE * fp = fopen((const char *)name_, "rb");
    if(!fp) return false;
	const uint8_t sce_object_arch = SCE_LITTLE_ENDIAN_ARCH | SCE_DYNAMIC_RELOCATION;
	const uint8_t so_ = SCE_EXECUTABLE_OBJECT;
	cstlfwrite(SCE_BINARY_SIGNATURE, fp);
	cstlfwrite(SCE_BC_HEADER_FILE, fp);
	fwrite(&sce_object_arch, sizeof(uint8_t), 1, fp);
	fwrite(&so_, sizeof(uint8_t), 1, fp);
	cstlfwrite(SCE_BC_Attribute_FILE, fp);
	static uint8_t sce_debug_value = SCE_BC_IS_DEBUG;
	fwrite(&sce_debug_value, sizeof(uint8_t), 1, fp);

	cstlfwrite(SCE_BC_BEG, fp);
	cstlfwrite(SCE_BC_SECTION_TABLES, fp);
	Sce_File_Section rod_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->bytes.len_};
	Sce_File_Section text_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->count};
	Sce_File_Section dl_sec_ = {.offset_ = 0, .size_ = (uint64_t)bc_->d_count};
	Sce_File_Section lo_sec_ = {.offset_ = 0, .size_ = (uint64_t)0};
	cstlfwrite(SCE_SPEED_DYNAMIC_LINK_TABLE, fp);
	dl_sec_.toffset_ = ftell(fp);
	fwrite(&dl_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&dl_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_READ_ONLY_SECTION, fp);
	rod_sec_.toffset_ = ftell(fp);

	fwrite(&rod_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&rod_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_PROGRAM_SECTION, fp);
	text_sec_.toffset_ = ftell(fp);

	fwrite(&text_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&text_sec_.size_, sizeof(uint64_t), 1, fp);
	cstlfwrite(SCE_BC_LOAD_OBJECT_SECTION, fp);
	lo_sec_.toffset_ = ftell(fp);
	fwrite(&lo_sec_.offset_, sizeof(uint64_t), 1, fp);
	fwrite(&lo_sec_.size_, sizeof(uint64_t), 1, fp);

	cstlfwrite(SCE_SPEED_DYNAMIC_LINK_TABLE, fp);
	const uint8_t sdl_binary_ = SCE_BC_SDL_NATIVE_CODE;
	fwrite(&sdl_binary_, sizeof(uint8_t), 1, fp);
	
	for (size_t i = 0; i < dl_sec_.size_; i++) fwrite(bc_->os_dy_link[i].path_, sizeof(uint8_t), strlen((const char*)bc_->os_dy_link[i].path_) + 1, fp);
	long t_ = ftell(fp);
	fseek(fp, dl_sec_.toffset_, SEEK_SET);
	uint64_t r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);

	cstlfwrite(SCE_BC_PROGRAM_SECTION, fp);
	fwrite(bc_->instructions, sizeof(Sce_Binary_Machine_Instructions), text_sec_.size_, fp);
	t_ = ftell(fp);
	fseek(fp, text_sec_.toffset_, SEEK_SET);
	r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);
	cstlfwrite(SCE_BC_READ_ONLY_SECTION, fp);
	fwrite(bc_->bytes.c_bytes_, sizeof(uint8_t), rod_sec_.size_, fp);
	t_ = ftell(fp);
	fseek(fp, rod_sec_.toffset_, SEEK_SET);
	r_ = (uint64_t)t_;
	fwrite(&r_, sizeof(uint64_t), 1, fp);
	fseek(fp, t_, SEEK_SET);
	cstlfwrite(SCE_BC_LOAD_OBJECT_SECTION, fp);
	cstlfwrite(SCE_BC_DEBUG_DATA, fp);
	cstlfwrite(SCE_BC_END, fp);
	fclose(fp);
    return true;
}
