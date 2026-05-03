#ifndef MEMORY_H
#define MEMORY_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(InstMemory) {
    sc_in<bool>          clk;
    sc_in<bool>          reset;
    sc_in<sc_uint<12>>   addr;
    sc_in<sc_uint<16>>   data_in;
    sc_out<sc_uint<16>>  data_out;
    sc_in<bool>          write_en;
    sc_in<bool>          read_en;

    void memory_process();
    void load_program(const sc_uint<16>* program, int size, int start_addr = 0);
    sc_uint<16> read_data(int addr_val);
    void dump(int start = 0, int count = 64);

    sc_uint<16> mem[MI_SIZE];

    SC_CTOR(InstMemory) {
        for (int i = 0; i < MI_SIZE; i++) mem[i] = 0;
        SC_METHOD(memory_process);
        sensitive << addr << data_in << write_en << read_en << reset;
    }
};

SC_MODULE(DataMemory) {
    sc_in<bool>          clk;
    sc_in<bool>          reset;
    sc_in<sc_uint<10>>   addr;
    sc_in<sc_uint<16>>   data_in;
    sc_out<sc_uint<16>>  data_out;
    sc_in<bool>          write_en;
    sc_in<bool>          read_en;

    void memory_process();
    void write_data(int addr_val, sc_uint<16> data);
    sc_uint<16> read_data(int addr_val);
    void dump(int start = 0, int count = 64);

    sc_uint<16> mem[MD_SIZE];

    SC_CTOR(DataMemory) {
        for (int i = 0; i < MD_SIZE; i++) mem[i] = 0;
        SC_METHOD(memory_process);
        sensitive << addr << data_in << write_en << read_en << reset;
    }
};

#endif