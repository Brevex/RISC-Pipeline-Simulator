#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <systemc.h>
#include "constants.h"
#include "register_file.h"
#include "memory.h"
#include "control_unit.h"
#include "if_stage.h"
#include "id_stage.h"
#include "ex_stage.h"
#include "mem_stage.h"
#include "wb_stage.h"
#include "hazard_unit.h"

SC_MODULE(Processor) {
    sc_in<bool> clk;
    sc_in<bool> reset;
    sc_in<bool> enable;

    sc_signal<sc_uint<16>> if_id_instruction;
    sc_signal<sc_uint<12>> if_id_pc;

    sc_signal<sc_uint<16>> id_out_instruction;
    sc_signal<sc_uint<12>> id_out_pc;
    sc_signal<sc_uint<16>> id_out_reg_data1;
    sc_signal<sc_uint<16>> id_out_reg_data2;
    sc_signal<sc_int<6>>   id_out_imm;
    sc_signal<bool>        id_out_ctrl_reg_write;
    sc_signal<bool>        id_out_ctrl_mem_read;
    sc_signal<bool>        id_out_ctrl_mem_write;
    sc_signal<sc_uint<3>>  id_out_ctrl_alu_op;
    sc_signal<bool>        id_out_ctrl_alu_src;
    sc_signal<bool>        id_out_ctrl_mem_to_reg;
    sc_signal<bool>        id_out_ctrl_branch;
    sc_signal<bool>        id_out_ctrl_jump;
    sc_signal<bool>        id_out_ctrl_write_psw;
    sc_signal<sc_uint<3>>  id_out_rs;
    sc_signal<sc_uint<3>>  id_out_rt;
    sc_signal<sc_uint<3>>  id_out_rd;
    sc_signal<bool>        id_out_is_branch;
    sc_signal<bool>        id_out_is_jump;
    sc_signal<bool>        id_out_reads_rt;

    sc_signal<sc_uint<16>> id_ex_instruction;
    sc_signal<sc_uint<12>> id_ex_pc;
    sc_signal<sc_uint<16>> id_ex_reg_data1;
    sc_signal<sc_uint<16>> id_ex_reg_data2;
    sc_signal<sc_int<6>>   id_ex_imm;
    sc_signal<bool>        id_ex_ctrl_reg_write;
    sc_signal<bool>        id_ex_ctrl_mem_read;
    sc_signal<bool>        id_ex_ctrl_mem_write;
    sc_signal<sc_uint<3>>  id_ex_ctrl_alu_op;
    sc_signal<bool>        id_ex_ctrl_alu_src;
    sc_signal<bool>        id_ex_ctrl_mem_to_reg;
    sc_signal<bool>        id_ex_ctrl_branch;
    sc_signal<bool>        id_ex_ctrl_jump;
    sc_signal<bool>        id_ex_ctrl_write_psw;
    sc_signal<sc_uint<3>>  id_ex_rs;
    sc_signal<sc_uint<3>>  id_ex_rt;
    sc_signal<sc_uint<3>>  id_ex_rd;
    sc_signal<bool>        id_ex_is_branch;
    sc_signal<bool>        id_ex_is_jump;
    sc_signal<bool>        id_ex_reads_rt;

    sc_signal<sc_uint<16>> ex_out_instruction;
    sc_signal<sc_uint<12>> ex_out_pc;
    sc_signal<sc_uint<16>> ex_out_alu_result;
    sc_signal<sc_uint<16>> ex_out_mem_write_data;
    sc_signal<sc_uint<3>>  ex_out_rd;
    sc_signal<bool>        ex_out_ctrl_reg_write;
    sc_signal<bool>        ex_out_ctrl_mem_read;
    sc_signal<bool>        ex_out_ctrl_mem_write;
    sc_signal<bool>        ex_out_ctrl_mem_to_reg;
    sc_signal<bool>        ex_out_ctrl_write_psw;
    sc_signal<bool>        ex_out_branch_taken;
    sc_signal<sc_uint<12>> ex_out_branch_target;
    sc_signal<bool>        ex_out_jump_taken;
    sc_signal<sc_uint<12>> ex_out_jump_target;
    sc_signal<bool>        ex_out_flag_z;
    sc_signal<bool>        ex_out_flag_n;
    sc_signal<bool>        ex_out_flag_write_en;

    sc_signal<sc_uint<16>> ex_mem_instruction;
    sc_signal<sc_uint<12>> ex_mem_pc;
    sc_signal<sc_uint<16>> ex_mem_alu_result;
    sc_signal<sc_uint<16>> ex_mem_mem_write_data;
    sc_signal<sc_uint<3>>  ex_mem_rd;
    sc_signal<bool>        ex_mem_ctrl_reg_write;
    sc_signal<bool>        ex_mem_ctrl_mem_read;
    sc_signal<bool>        ex_mem_ctrl_mem_write;
    sc_signal<bool>        ex_mem_ctrl_mem_to_reg;
    sc_signal<bool>        ex_mem_ctrl_write_psw;
    sc_signal<bool>        ex_mem_flag_z;
    sc_signal<bool>        ex_mem_flag_n;
    sc_signal<bool>        ex_mem_flag_write_en;

    sc_signal<sc_uint<16>> mem_out_instruction;
    sc_signal<sc_uint<16>> mem_out_alu_result;
    sc_signal<sc_uint<16>> mem_out_mem_data;
    sc_signal<sc_uint<3>>  mem_out_rd;
    sc_signal<bool>        mem_out_ctrl_reg_write;
    sc_signal<bool>        mem_out_ctrl_mem_to_reg;

    sc_signal<sc_uint<16>> mem_wb_alu_result;
    sc_signal<sc_uint<16>> mem_wb_mem_data;
    sc_signal<sc_uint<3>>  mem_wb_rd;
    sc_signal<bool>        mem_wb_ctrl_reg_write;
    sc_signal<bool>        mem_wb_ctrl_mem_to_reg;
    sc_signal<bool>        mem_wb_flag_z;
    sc_signal<bool>        mem_wb_flag_n;
    sc_signal<bool>        mem_wb_flag_write_en;

    sc_signal<sc_uint<2>>  sig_forward_a;
    sc_signal<sc_uint<2>>  sig_forward_b;
    sc_signal<bool>        sig_stall_if;
    sc_signal<bool>        sig_stall_id;
    sc_signal<bool>        sig_flush_ex;
    sc_signal<bool>        sig_flush_id;
    sc_signal<bool>        sig_flush_if;

    sc_signal<bool>        sig_flag_z;
    sc_signal<bool>        sig_flag_n;

    sc_signal<sc_uint<3>>  sig_read_addr1;
    sc_signal<sc_uint<16>> sig_read_data1;
    sc_signal<sc_uint<3>>  sig_read_addr2;
    sc_signal<sc_uint<16>> sig_read_data2;
    sc_signal<bool>        sig_reg_write_en;
    sc_signal<sc_uint<3>>  sig_write_addr;
    sc_signal<sc_uint<16>> sig_write_data;
    sc_signal<bool>        sig_flag_z_to_rf;
    sc_signal<bool>        sig_flag_n_to_rf;
    sc_signal<bool>        sig_flag_write_to_rf;

    sc_signal<sc_uint<16>> sig_inst_mem_data_in;
    sc_signal<bool>        sig_inst_mem_write_en;

    sc_signal<sc_uint<12>> sig_inst_mem_addr;
    sc_signal<sc_uint<16>> sig_inst_mem_data;
    sc_signal<bool>        sig_inst_mem_read_en;
    sc_signal<sc_uint<10>> sig_data_mem_addr;
    sc_signal<sc_uint<16>> sig_data_mem_data_out;
    sc_signal<sc_uint<16>> sig_data_mem_data_in;
    sc_signal<bool>        sig_data_mem_read_en;
    sc_signal<bool>        sig_data_mem_write_en;

    sc_signal<sc_uint<4>>  sig_cu_opcode;
    sc_signal<bool>        sig_cu_reg_write;
    sc_signal<bool>        sig_cu_mem_read;
    sc_signal<bool>        sig_cu_mem_write;
    sc_signal<sc_uint<3>>  sig_cu_alu_op;
    sc_signal<bool>        sig_cu_alu_src;
    sc_signal<bool>        sig_cu_mem_to_reg;
    sc_signal<bool>        sig_cu_branch;
    sc_signal<bool>        sig_cu_jump;
    sc_signal<bool>        sig_cu_write_psw;

    sc_signal<sc_uint<3>>  sig_if_id_rs;
    sc_signal<sc_uint<3>>  sig_if_id_rt;
    sc_signal<bool>        sig_if_id_reads_rt;

    InstMemory*    inst_memory;
    DataMemory*    data_memory;
    RegisterFile*  reg_file;
    ControlUnit*   ctrl_unit;
    IFStage*       if_stage;
    IDStage*       id_stage;
    EXStage*       ex_stage;
    MEMStage*      mem_stage;
    WBStage*       wb_stage;
    HazardUnit*    hazard_unit;

    void id_ex_pipeline_reg();
    void ex_mem_pipeline_reg();
    void mem_wb_pipeline_reg();
    void flag_update_process();
    void update_cu_opcode();
    void if_id_decode_signals();

    void load_program(const sc_uint<16>* program, int size, int start_addr = 0);
    void write_data_mem(int addr, sc_uint<16> data);
    sc_uint<16> read_data_mem(int addr);
    void print_registers();
    void print_data_memory(int start = 0, int count = 16);
    sc_uint<16> get_register(int idx);

    SC_CTOR(Processor);
    ~Processor();
};

#endif
