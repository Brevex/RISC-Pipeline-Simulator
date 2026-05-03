#ifndef ALU_H
#define ALU_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(ALU) {
    sc_in<sc_uint<16>>  operand_a;
    sc_in<sc_uint<16>>  operand_b;
    sc_in<sc_uint<3>>   alu_control;

    sc_out<sc_uint<16>> result;
    sc_out<bool>        flag_zero;
    sc_out<bool>        flag_negative;

    void alu_process();

    SC_CTOR(ALU) {
        SC_METHOD(alu_process);
        sensitive << operand_a << operand_b << alu_control;
    }
};

#endif