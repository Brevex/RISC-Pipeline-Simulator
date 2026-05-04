#include "testbench.h"
#include "instruction.h"

void test_alu(Testbench& tb) {
    cout << "--- ALU Test ---" << endl;

    sc_uint<16> prog[] = {
        inst_ld(1, 0, 0),
        inst_ld(2, 0, 1),
        inst_nop(),
        inst_add(3, 1, 2),
        inst_sub(4, 2, 1),
        inst_and(5, 1, 2),
        inst_or(6, 1, 2),
        inst_xor(7, 1, 2),
        inst_nop(), inst_nop(), inst_nop(),
        inst_nop(), inst_nop(), inst_nop()
    };

    tb.proc->write_data_mem(0, 0x00AA);
    tb.proc->write_data_mem(1, 0x00FF);
    tb.proc->load_program(prog, 14);
    tb.do_reset();

    tb.run_cycles(40);

    tb.check("LD R1", 1, 0x00AA);
    tb.check("LD R2", 2, 0x00FF);
    tb.check("ADD", 3, 0x01A9);
    tb.check("SUB", 4, 0x0055);
    tb.check("AND", 5, 0x00AA);
    tb.check("OR",  6, 0x00FF);
    tb.check("XOR", 7, 0x0055);
    tb.proc->print_registers();

    cout << "--- NOT Test ---" << endl;
    sc_uint<16> prog2[] = {
        inst_ld(1, 0, 0),
        inst_nop(), inst_nop(), inst_nop(),
        inst_not(2, 1),
        inst_nop(), inst_nop(), inst_nop()
    };
    tb.proc->write_data_mem(0, 0x00FF);
    tb.proc->load_program(prog2, 8);
    tb.do_reset();
    tb.run_cycles(30);
    tb.check("NOT", 2, 0xFF00);
    tb.proc->print_registers();
}
