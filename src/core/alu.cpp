#include "alu.h"

void ALU::alu_process() {
    sc_uint<16> a = operand_a.read();
    sc_uint<16> b = operand_b.read();
    sc_uint<3>  ctrl = alu_control.read();
    sc_uint<16> res = 0;

    switch(ctrl) {
        case ALU_ADD:  res = a + b; break;
        case ALU_SUB:
        case ALU_CMP:  res = a - b; break;
        case ALU_AND:  res = a & b; break;
        case ALU_OR:   res = a | b; break;
        case ALU_XOR:  res = a ^ b; break;
        case ALU_NOT:  res = ~a; break;
        case ALU_PASS: res = a; break;
        default: res = 0; break;
    }

    result.write(res);
    flag_zero.write(res == 0);
    flag_negative.write(res[15] == 1);
}