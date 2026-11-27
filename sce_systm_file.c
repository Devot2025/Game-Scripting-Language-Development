#include "unistd.h"
typedef struct Sce_FILE_IO_Objects{
    char * write_beg_;
    char * write_end_;
    char * read_beg_;
    char * read_current_;
    char * read_end_;
    int fd_;
    int is_binary_;
    int lock_;
}Sce_FILE_IO_Objects;













