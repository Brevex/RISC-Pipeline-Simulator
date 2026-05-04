#include <systemc.h>
#include <iomanip>
#include "testbench.h"

using namespace std;

void Testbench::do_reset() {
    reset.write(true);
    enable.write(false);
    wait(15, SC_NS);
    reset.write(false);
    enable.write(true);
    wait(5, SC_NS);
}

void Testbench::run_cycles(int n) {
    for (int i = 0; i < n; i++) wait(10, SC_NS);
}

void Testbench::check(const char* name, int reg, sc_uint<16> expected) {
    checks_total++;
    sc_uint<16> actual = proc->get_register(reg);

    if (actual != expected) {
        errors++;
        suite_errors++;
        cout << name << "(R" << reg << ")FAILED" << endl;
        cout << "Expected:0x" << hex << setw(4) << setfill('0')
             << expected.to_int() << dec << endl;
        cout << "Actual:0x" << hex << setw(4) << setfill('0')
             << actual.to_int() << dec << endl;
    } else {
        cout << name << "(R" << reg << ")0x" << hex << setw(4) << setfill('0')
             << actual.to_int() << dec << endl;
    }
}

void Testbench::check_mem(const char* name, int addr, sc_uint<16> expected) {
    checks_total++;
    sc_uint<16> actual = proc->read_data_mem(addr);

    if (actual != expected) {
        errors++;
        suite_errors++;
        cout << name << "[" << addr << "]FAILED" << endl;
        cout << "Expected:MEM[" << addr << "]=0x"
             << hex << setw(4) << setfill('0') << expected.to_int()
             << dec << endl;
        cout << "Actual:MEM[" << addr << "]=0x"
             << hex << setw(4) << setfill('0') << actual.to_int()
             << dec << endl;
    } else {
        cout << name << "[" << addr << "]0x" << hex << setw(4) << setfill('0')
             << actual.to_int() << dec << endl;
    }
}

void Testbench::begin_suite(const char* name) {
    suite_name = name;
    suite_errors = 0;
    suites_total++;
}

void Testbench::end_suite() {
    cout << endl;
    if (suite_errors == 0) {
        suites_passed++;
        cout << "[PASS]" << suite_name << endl;
    } else {
        cout << "[FAIL]" << suite_name << endl;
        dump_state_on_failure();
    }
    cout << endl;
}

void Testbench::dump_state_on_failure() {
    cout << "RegisterState(captured on failure):" << endl;
    for (int i = 0; i < 8; i += 4) {
        for (int j = 0; j < 4 && (i + j) < 8; j++) {
            sc_uint<16> val = proc->get_register(i + j);
            cout << "R" << (i + j) << ":0x"
                 << hex << setw(4) << setfill('0') << val.to_int()
                 << dec;
            if (j < 3) cout << " ";
        }
        cout << endl;
    }
}

void Testbench::run_test() {
    errors = 0;
    checks_total = 0;
    suites_total = 0;
    suites_passed = 0;

    cout << "Orion-16 RISC Pipeline Testbench" << endl;
    cout << string(40, '=') << endl << endl;

    test_alu(*this);
    test_memory(*this);
    test_branch(*this);

    cout << string(40, '-') << endl;
    cout << "Suites:" << suites_passed << "/" << suites_total << "passed|Checks:"
         << (checks_total - errors) << "/" << checks_total << "passed" << endl;
    sc_stop();
}

Testbench::Testbench(sc_module_name name)
    : sc_module(name), errors(0), checks_total(0), suites_total(0),
      suites_passed(0), suite_errors(0) {
    SC_THREAD(run_test);
}

int sc_main(int argc, char* argv[]) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> reset;
    sc_signal<bool> enable;

    Processor proc("processor");
    proc.clk(clk);
    proc.reset(reset);
    proc.enable(enable);

    Testbench tb("testbench");
    tb.clk(clk);
    tb.reset(reset);
    tb.enable(enable);
    tb.proc = &proc;

    sc_start();
    return 0;
}
