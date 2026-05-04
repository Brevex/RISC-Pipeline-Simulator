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

    ctrl_reg_write.write(ctrl_reg_write_in.read());
    ctrl_mem_read.write(ctrl_mem_read_in.read());
    ctrl_mem_write.write(ctrl_mem_write_in.read());
    ctrl_alu_op.write(ctrl_alu_op_in.read());
    ctrl_alu_src.write(ctrl_alu_src_in.read());
    ctrl_mem_to_reg.write(ctrl_mem_to_reg_in.read());
    ctrl_branch.write(ctrl_branch_in.read());
    ctrl_jump.write(ctrl_jump_in.read());
    ctrl_write_psw.write(ctrl_write_psw_in.read());
    is_branch_out.write(ctrl_branch_in.read());
    is_jump_out.write(ctrl_jump_in.read());
}
