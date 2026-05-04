#ifndef TESTBENCH_H
#define TESTBENCH_H

#include <systemc.h>
#include <iomanip>
#include <string>
#include "processor.h"

using namespace std;

SC_MODULE(Testbench) {
    sc_in<bool> clk;
    sc_out<bool> reset;
    sc_out<bool> enable;
    Processor* proc;
    int errors;
    int checks_total;
    int suites_total;
    int suites_passed;
    int suite_errors;
    string suite_name;

    void do_reset();
    void run_cycles(int n);
    void check(const char* name, int reg, sc_uint<16> expected);
    void check_mem(const char* name, int addr, sc_uint<16> expected);
    void run_test();

    void begin_suite(const char* name);
    void end_suite();
    void dump_state_on_failure();

    SC_CTOR(Testbench);
};

void test_alu(Testbench& tb);
void test_memory(Testbench& tb);
void test_branch(Testbench& tb);

#endif
