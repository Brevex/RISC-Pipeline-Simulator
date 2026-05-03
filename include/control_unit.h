#ifndef CONTROL_UNIT_H
#define CONTROL_UNIT_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(ControlUnit) {
    sc_in<sc_uint<4>>   opcode;

    sc_out<bool>        reg_write;
    sc_out<bool>        mem_read;
    sc_out<bool>        mem_write;
    sc_out<sc_uint<3>>  alu_op;
    sc_out<bool>        alu_src;
    sc_out<bool>        mem_to_reg;
    sc_out<bool>        branch;
    sc_out<bool>        jump;
    sc_out<bool>        reg_dst;
    sc_out<bool>        write_psw;

    void control_process();

    SC_CTOR(ControlUnit) {
        SC_METHOD(control_process);
        sensitive << opcode;
    }
};

#endif