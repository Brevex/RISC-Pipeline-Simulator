#ifndef WB_STAGE_H
#define WB_STAGE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(WBStage) {
    sc_in<sc_uint<16>>  alu_result_in;
    sc_in<sc_uint<16>>  mem_data_in;
    sc_in<sc_uint<3>>   rd_in;

    sc_in<bool>         ctrl_reg_write;
    sc_in<bool>         ctrl_mem_to_reg;

    sc_out<bool>        reg_write_en;
    sc_out<sc_uint<3>>  write_addr;
    sc_out<sc_uint<16>> write_data;

    void wb_process();

    SC_CTOR(WBStage) {
        SC_METHOD(wb_process);
        sensitive << alu_result_in << mem_data_in << rd_in
                  << ctrl_reg_write << ctrl_mem_to_reg;
    }
};

#endif