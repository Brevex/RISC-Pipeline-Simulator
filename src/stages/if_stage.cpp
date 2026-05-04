#include "if_stage.h"

IFStage::IFStage(sc_module_name name) : sc_module(name), pc(0), branch_pending(false), jump_pending(false) {
    SC_METHOD(if_process);
    sensitive << clk.pos();
}

void IFStage::if_process() {
    if (reset.read()) {
        pc = 0;
        instruction.write(0);
        pc_out.write(0);
        mem_addr.write(0);
        mem_read_en.write(true);
        branch_pending = false;
        jump_pending = false;
        return;
    }

    mem_addr.write(pc);
    mem_read_en.write(true);

    if (flush.read()) {
        instruction.write(0xF000);
        pc_out.write(0);
    } else if (stall.read()) {
        instruction.write(instruction.read());
        pc_out.write(pc_out.read());
    } else {
        instruction.write(mem_data.read());
        pc_out.write(pc);
    }

    if (jump_pending) {
        pc = jump_target_addr;
        jump_pending = false;
    } else if (branch_pending) {
        pc = branch_target_addr;
        branch_pending = false;
    } else if (!stall.read() && !flush.read()) {
        pc = pc + 1;
    }

    if (jump_taken.read()) {
        jump_pending = true;
        jump_target_addr = jump_addr.read();
    } else if (branch_taken.read()) {
        branch_pending = true;
        branch_target_addr = branch_addr.read();
    }
}