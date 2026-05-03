#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "constants.h"
#include <string>

using namespace std;

inline sc_uint<4> get_opcode(sc_uint<16> instr) {
    return (instr >> SHIFT_OPCODE) & 0xF;
}

inline sc_uint<3> get_rs(sc_uint<16> instr) {
    return (instr >> SHIFT_RS) & 0x7;
}

inline sc_uint<3> get_rt(sc_uint<16> instr) {
    return (instr >> SHIFT_RT) & 0x7;
}

inline sc_uint<3> get_rd(sc_uint<16> instr) {
    return (instr >> SHIFT_RD) & 0x7;
}

inline sc_uint<3> get_funct(sc_uint<16> instr) {
    return instr & 0x7;
}

inline sc_uint<6> get_imm(sc_uint<16> instr) {
    return instr & 0x3F;
}

inline sc_int<6> get_imm_signed(sc_uint<16> instr) {
    sc_int<6> imm = instr & 0x3F;
    return imm;
}

inline sc_uint<12> get_addr_j(sc_uint<16> instr) {
    return instr & 0x0FFF;
}

inline sc_uint<16> make_r_type(sc_uint<4> op, sc_uint<3> rs, sc_uint<3> rt, sc_uint<3> rd, sc_uint<3> funct = 0) {
    return (op << SHIFT_OPCODE) | (rs << SHIFT_RS) | (rt << SHIFT_RT) | (rd << SHIFT_RD) | (funct << SHIFT_FUNCT);
}

inline sc_uint<16> make_i_type(sc_uint<4> op, sc_uint<3> rs, sc_uint<3> rt, sc_int<6> imm) {
    sc_uint<16> imm_u = imm & 0x3F;
    return (op << SHIFT_OPCODE) | (rs << SHIFT_RS) | (rt << SHIFT_RT) | imm_u;
}

inline sc_uint<16> make_j_type(sc_uint<4> op, sc_uint<12> addr) {
    return (op << SHIFT_OPCODE) | (addr & 0x0FFF);
}

inline sc_uint<16> inst_add(sc_uint<3> rd, sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_ADD, rs, rt, rd); }
inline sc_uint<16> inst_sub(sc_uint<3> rd, sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_SUB, rs, rt, rd); }
inline sc_uint<16> inst_and(sc_uint<3> rd, sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_AND, rs, rt, rd); }
inline sc_uint<16> inst_or (sc_uint<3> rd, sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_OR,  rs, rt, rd); }
inline sc_uint<16> inst_xor(sc_uint<3> rd, sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_XOR, rs, rt, rd); }
inline sc_uint<16> inst_not(sc_uint<3> rd, sc_uint<3> rs) { return make_r_type(OP_NOT, rs, 0, rd); }
inline sc_uint<16> inst_cmp(sc_uint<3> rs, sc_uint<3> rt) { return make_r_type(OP_CMP, rs, rt, 0); }
inline sc_uint<16> inst_ld(sc_uint<3> rt, sc_uint<3> rs, sc_int<6> offset) { return make_i_type(OP_LD, rs, rt, offset); }
inline sc_uint<16> inst_st(sc_uint<3> rt, sc_uint<3> rs, sc_int<6> offset) { return make_i_type(OP_ST, rs, rt, offset); }
inline sc_uint<16> inst_j(sc_uint<12> addr) { return make_j_type(OP_J, addr); }
inline sc_uint<16> inst_jn(sc_int<6> offset) { return make_i_type(OP_JN, 0, 0, offset); }
inline sc_uint<16> inst_jz(sc_int<6> offset) { return make_i_type(OP_JZ, 0, 0, offset); }
inline sc_uint<16> inst_nop() { return (OP_NOP << SHIFT_OPCODE); }

inline string instr_to_string(sc_uint<16> instr) {
    sc_uint<4> op = get_opcode(instr);
    sc_uint<3> rs = get_rs(instr);
    sc_uint<3> rt = get_rt(instr);
    sc_uint<3> rd = get_rd(instr);
    sc_int<6> imm = get_imm_signed(instr);
    sc_uint<12> addr = get_addr_j(instr);

    switch(op) {
        case OP_ADD: return "ADD R" + to_string((int)rd) + ", R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_SUB: return "SUB R" + to_string((int)rd) + ", R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_AND: return "AND R" + to_string((int)rd) + ", R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_OR:  return "OR  R" + to_string((int)rd) + ", R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_XOR: return "XOR R" + to_string((int)rd) + ", R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_NOT: return "NOT R" + to_string((int)rd) + ", R" + to_string((int)rs);
        case OP_CMP: return "CMP R" + to_string((int)rs) + ", R" + to_string((int)rt);
        case OP_LD:  return "LD  R" + to_string((int)rt) + ", [R" + to_string((int)rs) + " + " + to_string((int)imm) + "]";
        case OP_ST:  return "ST  R" + to_string((int)rt) + ", [R" + to_string((int)rs) + " + " + to_string((int)imm) + "]";
        case OP_J:   return "J   " + to_string((int)addr);
        case OP_JN:  return "JN  " + to_string((int)imm);
        case OP_JZ:  return "JZ  " + to_string((int)imm);
        case OP_NOP: return "NOP";
        default:     return "UNKNOWN";
    }
}

#endif