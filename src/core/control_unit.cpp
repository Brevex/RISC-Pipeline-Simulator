#include "control_unit.h"

void ControlUnit::control_process() {
    sc_uint<4> op = opcode.read();

    reg_write.write(false);
    mem_read.write(false);
    mem_write.write(false);
    alu_op.write(ALU_ADD);
    alu_src.write(false);
    mem_to_reg.write(false);
    branch.write(false);
    jump.write(false);
    reg_dst.write(false);
    write_psw.write(false);

    switch(op) {
        case OP_ADD:
            reg_write.write(true);
            alu_op.write(ALU_ADD);
            break;
        case OP_SUB:
            reg_write.write(true);
            alu_op.write(ALU_SUB);
            break;
        case OP_AND:
            reg_write.write(true);
            alu_op.write(ALU_AND);
            break;
        case OP_OR:
            reg_write.write(true);
            alu_op.write(ALU_OR);
            break;
        case OP_XOR:
            reg_write.write(true);
            alu_op.write(ALU_XOR);
            break;
        case OP_NOT:
            reg_write.write(true);
            alu_op.write(ALU_NOT);
            break;
        case OP_CMP:
            alu_op.write(ALU_CMP);
            write_psw.write(true);
            break;
        case OP_LD:
            reg_write.write(true);
            alu_op.write(ALU_ADD);
            alu_src.write(true);
            mem_read.write(true);
            mem_to_reg.write(true);
            break;
        case OP_ST:
            alu_op.write(ALU_ADD);
            alu_src.write(true);
            mem_write.write(true);
            break;
        case OP_J:
            jump.write(true);
            break;
        case OP_JN:
            branch.write(true);
            break;
        case OP_JZ:
            branch.write(true);
            break;
        case OP_NOP:
        default:
            break;
    }
}