#ifndef SCE_BYTECODE_CONVERT
#define SCE_BYTECODE_CONVERT
#include "sce_ir_helper.h"
#include "sce_ir.h"
#define BYTECODE_SCE_REGISTER "SVR"
#define BYTECODE_SCE_REGISTER_SIZE sizeof(BYTECODE_SCE_REGISTER) - 1
static bool is_register_strings(U8_String_Buffers * inst_str){
    return smart_memsame(inst_str->str__, BYTECODE_SCE_REGISTER, uint8_t, BYTECODE_SCE_REGISTER_SIZE);
}
static bool get_register_idx(U8_String_Buffers * inst_str, uint32_t *dst_){
    if(inst_str->index__ < BYTECODE_SCE_REGISTER_SIZE) return false;
    bool is_ = is_register_strings(inst_str);
    if(is_){
        const char * reg_num_offset_str = NULL;
        reg_num_offset_str = inst_str->str__ + BYTECODE_SCE_REGISTER_SIZE;
        uint32_t reg_idx = to_uint32_u8_string_byte(reg_num_offset_str, &is_);
        *dst_ = reg_idx;
    }
    return is_;
}

static void update_register_num(Sce_Create_Binary_Machine_Code_Data * sce_bm_, uint32_t idx_){
    if(svr_range_checker(idx_, *sce_bm_)){
        if(sce_bm_->sv_registers < idx_){
            sce_bm_->sv_registers = idx_;
        }
    }
}

static char * inst_bytecode_to_encode(Sce_Create_Binary_Machine_Code_Data * sce_bm_, Sce_Binary_Instruction inst_, char * buf_, U8_String_Buffers * inst_str){
    if(inst_ == E_SCE_BINARY_INST_IMOV__){
        empty_u8_byte_u8_string_bufferr(inst_str);
        while(*buf_) {if(*buf_ == ' '){while(*buf_ == ' ')++buf_;break;}else append_u8_byte_u8_string_buffer(&inst_str, *buf_);++buf_;}
        uint32_t idx_;
        if(get_register_idx(inst_str, &idx_)){
            empty_u8_byte_u8_string_bufferr(inst_str);
            
            while(*buf_) {if(*buf_ == ';')break;else append_u8_byte_u8_string_buffer(&inst_str, *buf_);++buf_;}
            bool is_;
            if(*buf_ != ';') return NULL;
            int64_t i_ = to_int64_u8_string_byte(inst_str->str__, &is_);
            if(is_) chain_sce_bmi_value_of_create_bm(sce_bm_, construct_sce_bmi(idx_, i_, inst_));
            else return NULL;
            append_new_const_data(&sce_bm_->const_sections_name, &i_, sizeof(int64_t));

            empty_u8_byte_u8_string_bufferr(inst_str);
            ++buf_;
            return buf_;
        }
    }
    if(inst_ == E_SCE_BINARY_INST_CMOV__){
        empty_u8_byte_u8_string_bufferr(inst_str);
        while(*buf_) {if(*buf_ == ' '){while(*buf_ == ' ')++buf_;break;}else append_u8_byte_u8_string_buffer(&inst_str, *buf_);++buf_;}
        uint32_t idx_;
        if(get_register_idx(inst_str, &idx_)){
            empty_u8_byte_u8_string_bufferr(inst_str);
            
            while(*buf_) {if(*buf_ == ';')break;else append_u8_byte_u8_string_buffer(&inst_str, *buf_);++buf_;}
            bool is_;
            if(*buf_ != ';') return NULL;
            int64_t i_ = to_int64_u8_string_byte(inst_str->str__, &is_);
            if(is_) chain_sce_bmi_value_of_create_bm(sce_bm_, construct_sce_bmi(idx_, i_, inst_));
            else return NULL;
            append_new_const_data(&sce_bm_->const_sections_name, &i_, sizeof(int64_t));

            empty_u8_byte_u8_string_bufferr(inst_str);
            ++buf_;
            return buf_;
        }
    }
    return NULL;
}

static void bytecode_to_encode(Sce_Create_Binary_Machine_Code_Data * sce_bm_, const char * buf_){
    U8_String_Buffers inst_str;
    init_u8_string_buffers(&inst_str, 20);
    Sce_Binary_Instruction inst_ = SIZE_MAX;
    while(buf_){
        if(*buf_ == ' '){
            while(inst_ < sizeof(debug_sce_ir_strs) / sizeof(debug_sce_ir_strs[0])){
                if(simple_strcmp(debug_sce_ir_strs[inst_] + E_SCE_IR_STSRING_OFFSET, inst_str.str__)){
                    break;
                }
                inst_++;
            }
            if(inst_ >= sizeof(debug_sce_ir_strs) / sizeof(debug_sce_ir_strs[0])){
                delete_u8_string_buffers(&inst_str);
                return;
            }
        }
        else{
            append_u8_byte_u8_string_buffer(&inst_str, *buf_);
        }
        buf_++;
    }
    delete_u8_string_buffers(&inst_str);

}

#endif