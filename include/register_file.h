#ifndef REGISTER_FILE_H
#define REGISTER_FILE_H

#include <systemc.h>
#include "constants.h"

SC_MODULE(RegisterFile) {
    sc_in<bool>         clk;
    sc_in<bool>         reset;

    sc_in<sc_uint<3>>   read_addr1;
    sc_out<sc_uint<16>> read_data1;

    sc_in<sc_uint<3>>   read_addr2;
    sc_out<sc_uint<16>> read_data2;

    sc_in<bool>         write_en;
    sc_in<sc_uint<3>>   write_addr;
    sc_in<sc_uint<16>>  write_data;

    sc_out<bool>        flag_z;
    sc_out<bool>        flag_n;
    sc_in<bool>         flag_z_in;
    sc_in<bool>         flag_n_in;
    sc_in<bool>         flag_write_en;

    void print_registers();
    sc_uint<16> get_register(int idx);
    void set_register(int idx, sc_uint<16> value);

    void read_process();
    void write_process();

    sc_uint<16> registers[REG_COUNT];
    bool psw_z, psw_n;
    sc_uint<3> last_write_addr;
    sc_uint<16> last_write_data;
    bool last_write_valid;

    SC_CTOR(RegisterFile) {
        for (int i = 0; i < REG_COUNT; i++) registers[i] = 0;
        psw_z = false;
        psw_n = false;
        last_write_addr = 0;
        last_write_data = 0;
        last_write_valid = false;

        SC_METHOD(read_process);
        sensitive << read_addr1 << read_addr2 << reset
                  << write_en << write_addr << write_data
                  << flag_write_en << flag_z_in << flag_n_in;

        SC_METHOD(write_process);
        sensitive << clk.pos() << reset;
    }
};

#endif