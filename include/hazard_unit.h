#ifndef HAZARD_UNIT_H
#define HAZARD_UNIT_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(HazardUnit) {
    sc_in<sc_uint<3>>   if_id_rs;
    sc_in<sc_uint<3>>   if_id_rt;
    sc_in<bool>         if_id_reads_rt;

    sc_in<sc_uint<3>>   id_ex_rs;
    sc_in<sc_uint<3>>   id_ex_rt;
    sc_in<bool>         id_ex_reads_rt;
    sc_in<bool>         id_ex_reg_write;
    sc_in<bool>         id_ex_mem_read;
    sc_in<sc_uint<3>>   id_ex_rd;

    sc_in<sc_uint<3>>   ex_mem_rd;
    sc_in<bool>         ex_mem_reg_write;
    sc_in<bool>         ex_mem_mem_read;

    sc_in<sc_uint<3>>   mem_wb_rd;
    sc_in<bool>         mem_wb_reg_write;

    sc_in<bool>         branch_taken;
    sc_in<bool>         jump_taken;

    sc_out<sc_uint<2>>  forward_a;
    sc_out<sc_uint<2>>  forward_b;

    sc_out<bool>        stall_if;
    sc_out<bool>        stall_id;
    sc_out<bool>        flush_ex;
    sc_out<bool>        flush_id;
    sc_out<bool>        flush_if;

    void hazard_process();

    SC_CTOR(HazardUnit) {
        SC_METHOD(hazard_process);
        sensitive << if_id_rs << if_id_rt << if_id_reads_rt
                  << id_ex_rs << id_ex_rt << id_ex_reads_rt
                  << id_ex_reg_write << id_ex_mem_read << id_ex_rd
                  << ex_mem_rd << ex_mem_reg_write << ex_mem_mem_read
                  << mem_wb_rd << mem_wb_reg_write
                  << branch_taken << jump_taken;
    }
};

#endif