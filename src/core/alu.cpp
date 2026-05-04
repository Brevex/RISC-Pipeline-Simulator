#include "alu.h"

void ALU::compute(sc_uint<16> a, sc_uint<16> b, sc_uint<3> ctrl, sc_uint<16>& res, bool& fz, bool& fn) {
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
    fz = (res == 0);
    fn = res[15] == 1;
}
