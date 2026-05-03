#include <systemc.h>
#include "testbench.h"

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
    sc_uint<16> actual = proc->get_register(reg);
    if (actual != expected) {
        cout << "  FAIL: " << name << " R" << reg
             << " exp=0x" << hex << expected.to_int()
             << " got=0x" << actual.to_int() << dec << endl;
        errors++;
    } else {
        cout << "  OK: " << name << " R" << reg
             << "=0x" << hex << actual.to_int() << dec << endl;
    }
}

void Testbench::check_mem(const char* name, int addr, sc_uint<16> expected) {
    sc_uint<16> actual = proc->read_data_mem(addr);
    if (actual != expected) {
        cout << "  FAIL: " << name << " MEM[" << addr
             << "] exp=0x" << hex << expected.to_int()
             << " got=0x" << actual.to_int() << dec << endl;
        errors++;
    } else {
        cout << "  OK: " << name << " MEM[" << addr
             << "]=0x" << hex << actual.to_int() << dec << endl;
    }
}

void Testbench::run_test() {
    errors = 0;
    cout << "=== RISC Pipeline Testbench ===" << endl << endl;
    test_alu(*this);
    test_memory(*this);
    test_branch(*this);
    cout << endl;
    if (errors == 0)
        cout << "=== ALL TESTS PASSED ===" << endl;
    else
        cout << "=== FAILURES: " << errors << " ===" << endl;
    sc_stop();
}

Testbench::Testbench(sc_module_name name) : sc_module(name) {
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