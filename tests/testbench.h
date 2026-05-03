#ifndef TESTBENCH_H
#define TESTBENCH_H

#include <systemc.h>
#include "processor.h"

SC_MODULE(Testbench) {
    sc_in<bool> clk;
    sc_out<bool> reset;
    sc_out<bool> enable;
    Processor* proc;
    int errors;

    void do_reset();
    void run_cycles(int n);
    void check(const char* name, int reg, sc_uint<16> expected);
    void check_mem(const char* name, int addr, sc_uint<16> expected);
    void run_test();

    SC_CTOR(Testbench);
};

void test_alu(Testbench& tb);
void test_memory(Testbench& tb);
void test_branch(Testbench& tb);

#endif