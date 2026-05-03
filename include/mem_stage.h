#ifndef MEM_STAGE_H
#define MEM_STAGE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(MEMStage) {
    sc_in<sc_uint<16>>   instruction_in;
    sc_in<sc_uint<12>>   pc_in;
    sc_in<sc_uint<16>>   alu_result_in;
    sc_in<sc_uint<16>>   mem_write_data_in;
    sc_in<sc_uint<3>>    rd_in;

    sc_in<bool>          ctrl_mem_read;
    sc_in<bool>          ctrl_mem_write;
    sc_in<bool>          ctrl_reg_write;
    sc_in<bool>          ctrl_mem_to_reg;
    sc_in<bool>          ctrl_write_psw;

    sc_out<sc_uint<10>>  mem_addr;
    sc_out<sc_uint<16>>  mem_data_out;
    sc_in<sc_uint<16>>   mem_data_in;
    sc_out<bool>         mem_read_en;
    sc_out<bool>         mem_write_en;

    sc_out<sc_uint<16>>  instruction_out;
    sc_out<sc_uint<16>>  alu_result_out;
    sc_out<sc_uint<16>>  mem_data_out_wb;
    sc_out<sc_uint<3>>   rd_out;

    sc_out<bool>         ctrl_reg_write_out;
    sc_out<bool>         ctrl_mem_to_reg_out;

    void mem_process();

    SC_CTOR(MEMStage) {
        SC_METHOD(mem_process);
        sensitive << instruction_in << alu_result_in << mem_write_data_in
                  << rd_in << ctrl_mem_read << ctrl_mem_write
                  << ctrl_reg_write << ctrl_mem_to_reg << ctrl_write_psw
                  << mem_data_in;
    }
};

#endif