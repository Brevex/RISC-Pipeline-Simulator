#include "ex_stage.h"
#include "instruction.h"

EXStage::EXStage(sc_module_name name) : sc_module(name) {
    SC_METHOD(ex_process);
    sensitive << instruction_in << pc_in << reg_data1_in << reg_data2_in
              << imm_in << ctrl_reg_write << ctrl_mem_read << ctrl_mem_write
              << ctrl_alu_op << ctrl_alu_src << ctrl_mem_to_reg
              << ctrl_branch << ctrl_jump << ctrl_write_psw
              << rs_in << rt_in << rd_in
              << flag_z_in << flag_n_in
              << forward_a << forward_b << ex_mem_result << mem_wb_result
              << flush;
}

sc_uint<16> EXStage::select_operand(sc_uint<16> original, sc_uint<2> fwd_sel) {
    switch(fwd_sel) {
        case FWD_EX_MEM: return ex_mem_result.read();
        case FWD_MEM_WB: return mem_wb_result.read();
        default: return original;
    }
}

void EXStage::ex_process() {
    if (flush.read()) {
        instruction_out.write(0xF000);
        pc_out.write(0);
        alu_result.write(0);
        mem_write_data.write(0);
        rd_out.write(0);
        ctrl_reg_write_out.write(false);
        ctrl_mem_read_out.write(false);
        ctrl_mem_write_out.write(false);
        ctrl_mem_to_reg_out.write(false);
        ctrl_write_psw_out.write(false);
        branch_taken.write(false);
        branch_target.write(0);
        jump_taken.write(false);
        jump_target.write(0);
        flag_z_out.write(false);
        flag_n_out.write(false);
        flag_write_en.write(false);
        return;
    }

    sc_uint<16> instr = instruction_in.read();
    sc_uint<4> op = get_opcode(instr);
    sc_uint<3> rd = rd_in.read();

    sc_uint<16> op_a = select_operand(reg_data1_in.read(), forward_a.read());
    sc_uint<16> op_b_reg = select_operand(reg_data2_in.read(), forward_b.read());
    sc_int<6> imm = imm_in.read();

    sc_uint<16> op_b = ctrl_alu_src.read() ? sc_uint<16>(imm) : op_b_reg;

    sc_uint<16> result = 0;
    bool fz = false;
    bool fn = false;

    alu.compute(op_a, op_b, ctrl_alu_op.read(), result, fz, fn);

    sc_uint<12> pc_val = pc_in.read();
    sc_uint<12> target = 0;

    if (op == OP_J) {
        target = get_addr_j(instr);
    } else {
        sc_int<12> offset = imm;
        target = sc_uint<12>(sc_int<12>(pc_val) + offset);
    }

    bool take_branch = false;
    if (ctrl_branch.read()) {
        if (op == OP_JN && flag_n_in.read()) take_branch = true;
        else if (op == OP_JZ && flag_z_in.read()) take_branch = true;
    }

    instruction_out.write(instr);
    pc_out.write(pc_val);
    alu_result.write(result);
    mem_write_data.write(op_b_reg);
    rd_out.write(rd);

    ctrl_reg_write_out.write(ctrl_reg_write.read());
    ctrl_mem_read_out.write(ctrl_mem_read.read());
    ctrl_mem_write_out.write(ctrl_mem_write.read());
    ctrl_mem_to_reg_out.write(ctrl_mem_to_reg.read());
    ctrl_write_psw_out.write(ctrl_write_psw.read());

    branch_taken.write(take_branch);
    branch_target.write(target);
    jump_taken.write(ctrl_jump.read());
    jump_target.write(target);

    flag_z_out.write(fz);
    flag_n_out.write(fn);
    flag_write_en.write(ctrl_write_psw.read());
}
