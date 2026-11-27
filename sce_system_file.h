#ifndef SCE_SYSTEM_FILE_H_
#define SCE_SYSTEM_FILE_H_
#include "sce_class_define.h"
#define SCE_C_STREAM_
#ifdef SCE_C_STREAM_
#include <stdio.h>
typedef FILE * SCE_FILE_BASIC;
#define IS_SYSTEM_FILE (1 << 0)
#define IS_USER_FILE (1 << 1)
#define IS_BINARY_FILE (1 << 2)
#define IS_FILE(f1_, f2_) (((f2_) & (f1_)) != 0)

/**
 * 0000 0001
 * 0000 0000
 * ---------
*/
#define sc_open fopen
#define sc_close fclose
#endif

typedef struct Sce_FILE{
    uint8_t file;
	SCE_FILE_BASIC fp;
}Sce_FILE;
typedef struct Sce_File_Objects{
	Sce_Object_Status object_status;
    Sce_FILE sf;
}Sce_File_Objects;

static Sce_FILE sce_open_file(const uint8_t * name_, const uint8_t * mode_){
    uint8_t file_ = IS_USER_FILE;
    file_ |= strchr(mode_, 'b') ? IS_BINARY_FILE : 0;
    Sce_FILE sf;
    sf.file = file_;
    sf.fp = sc_open(name_, mode_);
    return sf;
}

static Sce_FILE sce_open_system_file(SCE_FILE_BASIC fb){
    uint8_t file_ = IS_SYSTEM_FILE;
    Sce_FILE sf;
    sf.file = file_;
    sf.fp = fb;
    return sf;
}
static void sce_close_file(Sce_FILE* sf){
    if(IS_FILE(sf->file, IS_USER_FILE) && sf->fp != NULL) fclose(sf->fp);
    sf->fp = NULL;
}

#endif //SCE_SYSTEM_FILE_H_