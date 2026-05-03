#ifndef IF_STAGE_H
#define IF_STAGE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(IFStage) {
    sc_in<bool>          clk;
    sc_in<bool>          reset;
    sc_in<bool>          stall;
    sc_in<bool>          flush;
    sc_in<bool>          branch_taken;
    sc_in<sc_uint<12>>   branch_addr;
    sc_in<bool>          jump_taken;
    sc_in<sc_uint<12>>   jump_addr;

    sc_out<sc_uint<12>>  mem_addr;
    sc_in<sc_uint<16>>   mem_data;
    sc_out<bool>         mem_read_en;

    sc_out<sc_uint<16>>  instruction;
    sc_out<sc_uint<12>>  pc_out;

    sc_uint<12> pc;
    bool branch_pending;
    bool jump_pending;
    sc_uint<12> branch_target_addr;
    sc_uint<12> jump_target_addr;

    void if_process();

    SC_CTOR(IFStage) : pc(0), branch_pending(false), jump_pending(false) {
        SC_METHOD(if_process);
        sensitive << clk.pos();
    }
};

#endif