#ifndef ID_STAGE_H
#define ID_STAGE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(IDStage) {
    sc_in<sc_uint<16>>   instruction_in;
    sc_in<sc_uint<12>>   pc_in;

    sc_out<sc_uint<3>>   read_addr1;
    sc_in<sc_uint<16>>   read_data1;
    sc_out<sc_uint<3>>   read_addr2;
    sc_in<sc_uint<16>>   read_data2;

    sc_in<bool>          flag_z_in;
    sc_in<bool>          flag_n_in;

    sc_out<sc_uint<16>>  instruction_out;
    sc_out<sc_uint<12>>  pc_out;
    sc_out<sc_uint<16>>  reg_data1;
    sc_out<sc_uint<16>>  reg_data2;
    sc_out<sc_int<6>>    imm_out;

    sc_in<bool>          ctrl_reg_write_in;
    sc_in<bool>          ctrl_mem_read_in;
    sc_in<bool>          ctrl_mem_write_in;
    sc_in<sc_uint<3>>    ctrl_alu_op_in;
    sc_in<bool>          ctrl_alu_src_in;
    sc_in<bool>          ctrl_mem_to_reg_in;
    sc_in<bool>          ctrl_branch_in;
    sc_in<bool>          ctrl_jump_in;
    sc_in<bool>          ctrl_write_psw_in;

    sc_out<bool>         ctrl_reg_write;
    sc_out<bool>         ctrl_mem_read;
    sc_out<bool>         ctrl_mem_write;
    sc_out<sc_uint<3>>   ctrl_alu_op;
    sc_out<bool>         ctrl_alu_src;
    sc_out<bool>         ctrl_mem_to_reg;
    sc_out<bool>         ctrl_branch;
    sc_out<bool>         ctrl_jump;
    sc_out<bool>         ctrl_write_psw;

    sc_out<bool>         is_branch_out;
    sc_out<bool>         is_jump_out;
    sc_out<sc_uint<3>>   rs_out;
    sc_out<sc_uint<3>>   rt_out;
    sc_out<sc_uint<3>>   rd_out;
    sc_out<bool>         reads_rt_out;

    void decode_process();

    SC_CTOR(IDStage) {
        SC_METHOD(decode_process);
        sensitive << instruction_in << pc_in << read_data1 << read_data2
                  << flag_z_in << flag_n_in
                  << ctrl_reg_write_in << ctrl_mem_read_in << ctrl_mem_write_in
                  << ctrl_alu_op_in << ctrl_alu_src_in << ctrl_mem_to_reg_in
                  << ctrl_branch_in << ctrl_jump_in << ctrl_write_psw_in;
    }
};

#endif