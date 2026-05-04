#include "testbench.h"
#include "instruction.h"

void test_memory(Testbench& tb) {
    cout << "--- Memory Test (LD/ST) ---" << endl;

    sc_uint<16> prog[] = {
        inst_ld(1, 0, 0),
        inst_ld(2, 0, 1),
        inst_nop(), inst_nop(), inst_nop(),
        inst_add(3, 1, 2),
        inst_st(3, 0, 10),
        inst_nop(), inst_nop(), inst_nop(),
        inst_nop(), inst_nop(), inst_nop()
    };

    tb.proc->write_data_mem(0, 50);
    tb.proc->write_data_mem(1, 70);
    tb.proc->write_data_mem(10, 0);
    tb.proc->load_program(prog, 11);
    tb.do_reset();

    tb.run_cycles(30);

    tb.check("LD R1", 1, 50);
    tb.check("LD R2", 2, 70);
    tb.check("ADD R3", 3, 120);
    tb.check_mem("ST MEM[10]", 10, 120);
    tb.proc->print_registers();
    tb.proc->print_data_memory(0, 12);
}