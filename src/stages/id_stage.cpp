#include "id_stage.h"
#include "instruction.h"

void IDStage::decode_process() {
    sc_uint<16> instr = instruction_in.read();
    sc_uint<4> op = get_opcode(instr);
    sc_uint<3> rs = get_rs(instr);
    sc_uint<3> rt = get_rt(instr);
    sc_uint<3> rd = get_rd(instr);
    sc_int<6> imm = get_imm_signed(instr);

    read_addr1.write(rs);
    read_addr2.write(rt);

    instruction_out.write(instr);
    pc_out.write(pc_in.read());
    reg_data1.write(read_data1.read());
    reg_data2.write(read_data2.read());
    imm_out.write(imm);

    rs_out.write(rs);
    rt_out.write(rt);
    rd_out.write((op == OP_LD) ? rt : rd);

    bool reads_rt = (op == OP_ADD || op == OP_SUB || op == OP_AND ||
                     op == OP_OR || op == OP_XOR || op == OP_CMP || op == OP_ST);
    reads_rt_out.write(reads_rt);

    bool reg_wr = false;
    bool mem_rd = false;
    bool mem_wr = false;
    sc_uint<3> alu_op = ALU_ADD;
    bool alu_src = false;
    bool mem2reg = false;
    bool branch = false;
    bool jump = false;
    bool wr_psw = false;

    switch(op) {
        case OP_ADD: reg_wr = true; alu_op = ALU_ADD; break;
        case OP_SUB: reg_wr = true; alu_op = ALU_SUB; break;
        case OP_AND: reg_wr = true; alu_op = ALU_AND; break;
        case OP_OR:  reg_wr = true; alu_op = ALU_OR; break;
        case OP_XOR: reg_wr = true; alu_op = ALU_XOR; break;
        case OP_NOT: reg_wr = true; alu_op = ALU_NOT; break;
        case OP_CMP: alu_op = ALU_CMP; wr_psw = true; break;
        case OP_LD:  reg_wr = true; alu_op = ALU_ADD; alu_src = true; mem_rd = true; mem2reg = true; break;
        case OP_ST:  alu_op = ALU_ADD; alu_src = true; mem_wr = true; break;
        case OP_J:   jump = true; break;
        case OP_JN:  branch = true; break;
        case OP_JZ:  branch = true; break;
        default: break;
    }

    ctrl_reg_write.write(reg_wr);
    ctrl_mem_read.write(mem_rd);
    ctrl_mem_write.write(mem_wr);
    ctrl_alu_op.write(alu_op);
    ctrl_alu_src.write(alu_src);
    ctrl_mem_to_reg.write(mem2reg);
    ctrl_branch.write(branch);
    ctrl_jump.write(jump);
    ctrl_write_psw.write(wr_psw);
    is_branch_out.write(branch);
    is_jump_out.write(jump);
}