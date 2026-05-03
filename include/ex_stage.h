#ifndef EX_STAGE_H
#define EX_STAGE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(EXStage) {
    sc_in<sc_uint<16>>   instruction_in;
    sc_in<sc_uint<12>>   pc_in;
    sc_in<sc_uint<16>>   reg_data1_in;
    sc_in<sc_uint<16>>   reg_data2_in;
    sc_in<sc_int<6>>     imm_in;

    sc_in<bool>          ctrl_reg_write;
    sc_in<bool>          ctrl_mem_read;
    sc_in<bool>          ctrl_mem_write;
    sc_in<sc_uint<3>>    ctrl_alu_op;
    sc_in<bool>          ctrl_alu_src;
    sc_in<bool>          ctrl_mem_to_reg;
    sc_in<bool>          ctrl_branch;
    sc_in<bool>          ctrl_jump;
    sc_in<bool>          ctrl_write_psw;

    sc_in<sc_uint<3>>    rs_in;
    sc_in<sc_uint<3>>    rt_in;
    sc_in<sc_uint<3>>    rd_in;

    sc_in<bool>          flag_z_in;
    sc_in<bool>          flag_n_in;

    sc_in<sc_uint<2>>    forward_a;
    sc_in<sc_uint<2>>    forward_b;
    sc_in<sc_uint<16>>   ex_mem_result;
    sc_in<sc_uint<16>>   mem_wb_result;

    sc_in<bool>          flush;

    sc_out<sc_uint<16>>  instruction_out;
    sc_out<sc_uint<12>>  pc_out;
    sc_out<sc_uint<16>>  alu_result;
    sc_out<sc_uint<16>>  mem_write_data;
    sc_out<sc_uint<3>>   rd_out;

    sc_out<bool>         ctrl_reg_write_out;
    sc_out<bool>         ctrl_mem_read_out;
    sc_out<bool>         ctrl_mem_write_out;
    sc_out<bool>         ctrl_mem_to_reg_out;
    sc_out<bool>         ctrl_write_psw_out;

    sc_out<bool>         branch_taken;
    sc_out<sc_uint<12>>  branch_target;
    sc_out<bool>         jump_taken;
    sc_out<sc_uint<12>>  jump_target;

    sc_out<bool>         flag_z_out;
    sc_out<bool>         flag_n_out;
    sc_out<bool>         flag_write_en;

    void ex_process();
    sc_uint<16> select_operand(sc_uint<16> original, sc_uint<2> fwd_sel);

    SC_CTOR(EXStage) {
        SC_METHOD(ex_process);
        sensitive << instruction_in << pc_in << reg_data1_in << reg_data2_in
                  << imm_in << ctrl_reg_write << ctrl_mem_read << ctrl_mem_write
                  << ctrl_alu_op << ctrl_alu_src << ctrl_mem_to_reg
                  << ctrl_branch << ctrl_jump << ctrl_write_psw
                  << rs_in << rt_in << rd_in
                  << flag_z_in << flag_n_in
                  << forward_a << forward_b << ex_mem_result << mem_wb_result
                  << flush;
    }
};

#endif