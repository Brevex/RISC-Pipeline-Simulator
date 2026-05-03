#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <systemc.h>

const int WORD_SIZE = 16;
const int MI_ADDR_SIZE = 12;
const int MD_ADDR_SIZE = 10;
const int MI_SIZE = 4096;
const int MD_SIZE = 1024;
const int REG_COUNT = 8;
const int REG_ADDR_SIZE = 3;
const int OPCODE_SIZE = 4;
const int FUNCT_SIZE = 3;
const int IMM_SIZE = 6;

const int IF_STAGE  = 0;
const int ID_STAGE  = 1;
const int EX_STAGE  = 2;
const int MEM_STAGE = 3;
const int WB_STAGE  = 4;
const int NUM_STAGES = 5;

enum Opcode {
    OP_ADD = 0x0,
    OP_SUB = 0x1,
    OP_AND = 0x2,
    OP_OR  = 0x3,
    OP_XOR = 0x4,
    OP_NOT = 0x5,
    OP_CMP = 0x6,
    OP_LD  = 0x7,
    OP_ST  = 0x8,
    OP_J   = 0x9,
    OP_JN  = 0xA,
    OP_JZ  = 0xB,
    OP_NOP = 0xF
};

enum AluOp {
    ALU_ADD  = 0x0,
    ALU_SUB  = 0x1,
    ALU_AND  = 0x2,
    ALU_OR   = 0x3,
    ALU_XOR  = 0x4,
    ALU_NOT  = 0x5,
    ALU_CMP  = 0x6,
    ALU_PASS = 0x7
};

const int SHIFT_OPCODE = 12;
const int SHIFT_RS     = 9;
const int SHIFT_RT     = 6;
const int SHIFT_RD     = 3;
const int SHIFT_FUNCT  = 0;

const int FLAG_Z = 0;
const int FLAG_N = 1;

enum ForwardSrc {
    FWD_NONE   = 0,
    FWD_EX_MEM = 1,
    FWD_MEM_WB = 2
};

#endif