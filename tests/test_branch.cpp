#include "testbench.h"
#include "instruction.h"

void test_branch(Testbench& tb) {
    cout << "--- Branch Test (J, JZ, JN) ---" << endl;

    sc_uint<16> prog[] = {
        inst_ld(1, 0, 0),
        inst_ld(2, 0, 1),
        inst_ld(3, 0, 2),
        inst_nop(), inst_nop(),
        inst_add(4, 0, 0),
        inst_nop(),
        inst_add(4, 4, 1),
        inst_nop(),
        inst_sub(2, 2, 3),
        inst_nop(), inst_nop(),
        inst_cmp(2, 0),
        inst_nop(), inst_nop(),
        inst_jz(2),
        inst_j(7),
        inst_nop(),
        inst_st(4, 0, 3),
        inst_nop(), inst_nop(),
        inst_nop(), inst_nop(), inst_nop()
    };

    tb.proc->write_data_mem(0, 5);
    tb.proc->write_data_mem(1, 3);
    tb.proc->write_data_mem(2, 1);
    tb.proc->write_data_mem(3, 0);
    tb.proc->load_program(prog, 24);
    tb.do_reset();

    tb.run_cycles(100);

    tb.check("Loop R4", 4, 15);
    tb.check_mem("Store MEM[3]", 3, 15);
    tb.proc->print_registers();
    tb.proc->print_data_memory(0, 4);
}