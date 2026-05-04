#include "processor.h"
#include <iostream>

using namespace std;

Processor::Processor(sc_module_name name) : sc_module(name) {
    inst_memory = new InstMemory("inst_memory");
    data_memory = new DataMemory("data_memory");
    reg_file = new RegisterFile("reg_file");
    ctrl_unit = new ControlUnit("ctrl_unit");
    if_stage = new IFStage("if_stage");
    id_stage = new IDStage("id_stage");
    ex_stage = new EXStage("ex_stage");
    mem_stage = new MEMStage("mem_stage");
    wb_stage = new WBStage("wb_stage");
    hazard_unit = new HazardUnit("hazard_unit");

    if_stage->clk(clk);
    if_stage->reset(reset);
    if_stage->stall(sig_stall_if);
    if_stage->flush(sig_flush_if);
    if_stage->branch_taken(ex_out_branch_taken);
    if_stage->branch_addr(ex_out_branch_target);
    if_stage->jump_taken(ex_out_jump_taken);
    if_stage->jump_addr(ex_out_jump_target);
    if_stage->mem_addr(sig_inst_mem_addr);
    if_stage->mem_data(sig_inst_mem_data);
    if_stage->mem_read_en(sig_inst_mem_read_en);
    if_stage->instruction(if_id_instruction);
    if_stage->pc_out(if_id_pc);

    ctrl_unit->opcode(sig_cu_opcode);
    ctrl_unit->reg_write(sig_cu_reg_write);
    ctrl_unit->mem_read(sig_cu_mem_read);
    ctrl_unit->mem_write(sig_cu_mem_write);
    ctrl_unit->alu_op(sig_cu_alu_op);
    ctrl_unit->alu_src(sig_cu_alu_src);
    ctrl_unit->mem_to_reg(sig_cu_mem_to_reg);
    ctrl_unit->branch(sig_cu_branch);
    ctrl_unit->jump(sig_cu_jump);
    ctrl_unit->write_psw(sig_cu_write_psw);

    id_stage->instruction_in(if_id_instruction);
    id_stage->pc_in(if_id_pc);
    id_stage->read_addr1(sig_read_addr1);
    id_stage->read_data1(sig_read_data1);
    id_stage->read_addr2(sig_read_addr2);
    id_stage->read_data2(sig_read_data2);
    id_stage->flag_z_in(sig_flag_z);
    id_stage->flag_n_in(sig_flag_n);
    id_stage->instruction_out(id_out_instruction);
    id_stage->pc_out(id_out_pc);
    id_stage->reg_data1(id_out_reg_data1);
    id_stage->reg_data2(id_out_reg_data2);
    id_stage->imm_out(id_out_imm);
    id_stage->ctrl_reg_write_in(sig_cu_reg_write);
    id_stage->ctrl_mem_read_in(sig_cu_mem_read);
    id_stage->ctrl_mem_write_in(sig_cu_mem_write);
    id_stage->ctrl_alu_op_in(sig_cu_alu_op);
    id_stage->ctrl_alu_src_in(sig_cu_alu_src);
    id_stage->ctrl_mem_to_reg_in(sig_cu_mem_to_reg);
    id_stage->ctrl_branch_in(sig_cu_branch);
    id_stage->ctrl_jump_in(sig_cu_jump);
    id_stage->ctrl_write_psw_in(sig_cu_write_psw);
    id_stage->ctrl_reg_write(id_out_ctrl_reg_write);
    id_stage->ctrl_mem_read(id_out_ctrl_mem_read);
    id_stage->ctrl_mem_write(id_out_ctrl_mem_write);
    id_stage->ctrl_alu_op(id_out_ctrl_alu_op);
    id_stage->ctrl_alu_src(id_out_ctrl_alu_src);
    id_stage->ctrl_mem_to_reg(id_out_ctrl_mem_to_reg);
    id_stage->ctrl_branch(id_out_ctrl_branch);
    id_stage->ctrl_jump(id_out_ctrl_jump);
    id_stage->ctrl_write_psw(id_out_ctrl_write_psw);
    id_stage->is_branch_out(id_out_is_branch);
    id_stage->is_jump_out(id_out_is_jump);
    id_stage->rs_out(id_out_rs);
    id_stage->rt_out(id_out_rt);
    id_stage->rd_out(id_out_rd);
    id_stage->reads_rt_out(id_out_reads_rt);

    ex_stage->instruction_in(id_ex_instruction);
    ex_stage->pc_in(id_ex_pc);
    ex_stage->reg_data1_in(id_ex_reg_data1);
    ex_stage->reg_data2_in(id_ex_reg_data2);
    ex_stage->imm_in(id_ex_imm);
    ex_stage->ctrl_reg_write(id_ex_ctrl_reg_write);
    ex_stage->ctrl_mem_read(id_ex_ctrl_mem_read);
    ex_stage->ctrl_mem_write(id_ex_ctrl_mem_write);
    ex_stage->ctrl_alu_op(id_ex_ctrl_alu_op);
    ex_stage->ctrl_alu_src(id_ex_ctrl_alu_src);
    ex_stage->ctrl_mem_to_reg(id_ex_ctrl_mem_to_reg);
    ex_stage->ctrl_branch(id_ex_ctrl_branch);
    ex_stage->ctrl_jump(id_ex_ctrl_jump);
    ex_stage->ctrl_write_psw(id_ex_ctrl_write_psw);
    ex_stage->rs_in(id_ex_rs);
    ex_stage->rt_in(id_ex_rt);
    ex_stage->rd_in(id_ex_rd);
    ex_stage->flag_z_in(sig_flag_z);
    ex_stage->flag_n_in(sig_flag_n);
    ex_stage->forward_a(sig_forward_a);
    ex_stage->forward_b(sig_forward_b);
    ex_stage->ex_mem_result(ex_mem_alu_result);
    ex_stage->mem_wb_result(sig_write_data);
    ex_stage->flush(sig_flush_ex);
    ex_stage->instruction_out(ex_out_instruction);
    ex_stage->pc_out(ex_out_pc);
    ex_stage->alu_result(ex_out_alu_result);
    ex_stage->mem_write_data(ex_out_mem_write_data);
    ex_stage->rd_out(ex_out_rd);
    ex_stage->ctrl_reg_write_out(ex_out_ctrl_reg_write);
    ex_stage->ctrl_mem_read_out(ex_out_ctrl_mem_read);
    ex_stage->ctrl_mem_write_out(ex_out_ctrl_mem_write);
    ex_stage->ctrl_mem_to_reg_out(ex_out_ctrl_mem_to_reg);
    ex_stage->ctrl_write_psw_out(ex_out_ctrl_write_psw);
    ex_stage->branch_taken(ex_out_branch_taken);
    ex_stage->branch_target(ex_out_branch_target);
    ex_stage->jump_taken(ex_out_jump_taken);
    ex_stage->jump_target(ex_out_jump_target);
    ex_stage->flag_z_out(ex_out_flag_z);
    ex_stage->flag_n_out(ex_out_flag_n);
    ex_stage->flag_write_en(ex_out_flag_write_en);

    mem_stage->instruction_in(ex_mem_instruction);
    mem_stage->pc_in(ex_mem_pc);
    mem_stage->alu_result_in(ex_mem_alu_result);
    mem_stage->mem_write_data_in(ex_mem_mem_write_data);
    mem_stage->rd_in(ex_mem_rd);
    mem_stage->ctrl_mem_read(ex_mem_ctrl_mem_read);
    mem_stage->ctrl_mem_write(ex_mem_ctrl_mem_write);
    mem_stage->ctrl_reg_write(ex_mem_ctrl_reg_write);
    mem_stage->ctrl_mem_to_reg(ex_mem_ctrl_mem_to_reg);
    mem_stage->ctrl_write_psw(ex_mem_ctrl_write_psw);
    mem_stage->mem_addr(sig_data_mem_addr);
    mem_stage->mem_data_out(sig_data_mem_data_out);
    mem_stage->mem_data_in(sig_data_mem_data_in);
    mem_stage->mem_read_en(sig_data_mem_read_en);
    mem_stage->mem_write_en(sig_data_mem_write_en);
    mem_stage->instruction_out(mem_out_instruction);
    mem_stage->alu_result_out(mem_out_alu_result);
    mem_stage->mem_data_out_wb(mem_out_mem_data);
    mem_stage->rd_out(mem_out_rd);
    mem_stage->ctrl_reg_write_out(mem_out_ctrl_reg_write);
    mem_stage->ctrl_mem_to_reg_out(mem_out_ctrl_mem_to_reg);

    wb_stage->alu_result_in(mem_wb_alu_result);
    wb_stage->mem_data_in(mem_wb_mem_data);
    wb_stage->rd_in(mem_wb_rd);
    wb_stage->ctrl_reg_write(mem_wb_ctrl_reg_write);
    wb_stage->ctrl_mem_to_reg(mem_wb_ctrl_mem_to_reg);
    wb_stage->reg_write_en(sig_reg_write_en);
    wb_stage->write_addr(sig_write_addr);
    wb_stage->write_data(sig_write_data);

    hazard_unit->if_id_rs(sig_if_id_rs);
    hazard_unit->if_id_rt(sig_if_id_rt);
    hazard_unit->if_id_reads_rt(sig_if_id_reads_rt);
    hazard_unit->id_ex_rs(id_ex_rs);
    hazard_unit->id_ex_rt(id_ex_rt);
    hazard_unit->id_ex_reads_rt(id_ex_reads_rt);
    hazard_unit->id_ex_reg_write(id_ex_ctrl_reg_write);
    hazard_unit->id_ex_mem_read(id_ex_ctrl_mem_read);
    hazard_unit->id_ex_rd(id_ex_rd);
    hazard_unit->ex_mem_rd(ex_mem_rd);
    hazard_unit->ex_mem_reg_write(ex_mem_ctrl_reg_write);
    hazard_unit->ex_mem_mem_read(ex_mem_ctrl_mem_read);
    hazard_unit->mem_wb_rd(mem_wb_rd);
    hazard_unit->mem_wb_reg_write(mem_wb_ctrl_reg_write);
    hazard_unit->branch_taken(ex_out_branch_taken);
    hazard_unit->jump_taken(ex_out_jump_taken);
    hazard_unit->forward_a(sig_forward_a);
    hazard_unit->forward_b(sig_forward_b);
    hazard_unit->stall_if(sig_stall_if);
    hazard_unit->stall_id(sig_stall_id);
    hazard_unit->flush_ex(sig_flush_ex);
    hazard_unit->flush_id(sig_flush_id);
    hazard_unit->flush_if(sig_flush_if);

    reg_file->clk(clk);
    reg_file->reset(reset);
    reg_file->read_addr1(sig_read_addr1);
    reg_file->read_data1(sig_read_data1);
    reg_file->read_addr2(sig_read_addr2);
    reg_file->read_data2(sig_read_data2);
    reg_file->write_en(sig_reg_write_en);
    reg_file->write_addr(sig_write_addr);
    reg_file->write_data(sig_write_data);
    reg_file->flag_z(sig_flag_z);
    reg_file->flag_n(sig_flag_n);
    reg_file->flag_z_in(sig_flag_z_to_rf);
    reg_file->flag_n_in(sig_flag_n_to_rf);
    reg_file->flag_write_en(sig_flag_write_to_rf);

    sig_inst_mem_data_in = 0;
    sig_inst_mem_write_en = false;

    inst_memory->clk(clk);
    inst_memory->reset(reset);
    inst_memory->addr(sig_inst_mem_addr);
    inst_memory->data_in(sig_inst_mem_data_in);
    inst_memory->data_out(sig_inst_mem_data);
    inst_memory->write_en(sig_inst_mem_write_en);
    inst_memory->read_en(sig_inst_mem_read_en);

    data_memory->clk(clk);
    data_memory->reset(reset);
    data_memory->addr(sig_data_mem_addr);
    data_memory->data_in(sig_data_mem_data_out);
    data_memory->data_out(sig_data_mem_data_in);
    data_memory->write_en(sig_data_mem_write_en);
    data_memory->read_en(sig_data_mem_read_en);

    SC_METHOD(id_ex_pipeline_reg);
    sensitive << clk.pos();

    SC_METHOD(ex_mem_pipeline_reg);
    sensitive << clk.pos();

    SC_METHOD(mem_wb_pipeline_reg);
    sensitive << clk.pos();

    SC_METHOD(flag_update_process);
    sensitive << ex_mem_flag_z << ex_mem_flag_n << ex_mem_flag_write_en;

    SC_METHOD(update_cu_opcode);
    sensitive << if_id_instruction;

    SC_METHOD(if_id_decode_signals);
    sensitive << if_id_instruction;
}

Processor::~Processor() {
    delete inst_memory;
    delete data_memory;
    delete reg_file;
    delete ctrl_unit;
    delete if_stage;
    delete id_stage;
    delete ex_stage;
    delete mem_stage;
    delete wb_stage;
    delete hazard_unit;
}

void Processor::id_ex_pipeline_reg() {
    if (reset.read()) {
        id_ex_instruction.write(0);
        id_ex_pc.write(0);
        id_ex_reg_data1.write(0);
        id_ex_reg_data2.write(0);
        id_ex_imm.write(0);
        id_ex_ctrl_reg_write.write(false);
        id_ex_ctrl_mem_read.write(false);
        id_ex_ctrl_mem_write.write(false);
        id_ex_ctrl_alu_op.write(0);
        id_ex_ctrl_alu_src.write(false);
        id_ex_ctrl_mem_to_reg.write(false);
        id_ex_ctrl_branch.write(false);
        id_ex_ctrl_jump.write(false);
        id_ex_ctrl_write_psw.write(false);
        id_ex_rs.write(0);
        id_ex_rt.write(0);
        id_ex_rd.write(0);
        id_ex_is_branch.write(false);
        id_ex_is_jump.write(false);
        id_ex_reads_rt.write(false);
        return;
    }
    if (sig_flush_id.read()) {
        id_ex_instruction.write(0xF000);
        id_ex_pc.write(0);
        id_ex_reg_data1.write(0);
        id_ex_reg_data2.write(0);
        id_ex_imm.write(0);
        id_ex_ctrl_reg_write.write(false);
        id_ex_ctrl_mem_read.write(false);
        id_ex_ctrl_mem_write.write(false);
        id_ex_ctrl_alu_op.write(0);
        id_ex_ctrl_alu_src.write(false);
        id_ex_ctrl_mem_to_reg.write(false);
        id_ex_ctrl_branch.write(false);
        id_ex_ctrl_jump.write(false);
        id_ex_ctrl_write_psw.write(false);
        id_ex_rs.write(0);
        id_ex_rt.write(0);
        id_ex_rd.write(0);
        id_ex_is_branch.write(false);
        id_ex_is_jump.write(false);
        id_ex_reads_rt.write(false);
        return;
    }
    if (sig_stall_id.read()) {
        id_ex_reg_data1.write(id_out_reg_data1.read());
        id_ex_reg_data2.write(id_out_reg_data2.read());
        return;
    }
    id_ex_instruction.write(id_out_instruction.read());
    id_ex_pc.write(id_out_pc.read());
    id_ex_reg_data1.write(id_out_reg_data1.read());
    id_ex_reg_data2.write(id_out_reg_data2.read());
    id_ex_imm.write(id_out_imm.read());
    id_ex_ctrl_reg_write.write(id_out_ctrl_reg_write.read());
    id_ex_ctrl_mem_read.write(id_out_ctrl_mem_read.read());
    id_ex_ctrl_mem_write.write(id_out_ctrl_mem_write.read());
    id_ex_ctrl_alu_op.write(id_out_ctrl_alu_op.read());
    id_ex_ctrl_alu_src.write(id_out_ctrl_alu_src.read());
    id_ex_ctrl_mem_to_reg.write(id_out_ctrl_mem_to_reg.read());
    id_ex_ctrl_branch.write(id_out_ctrl_branch.read());
    id_ex_ctrl_jump.write(id_out_ctrl_jump.read());
    id_ex_ctrl_write_psw.write(id_out_ctrl_write_psw.read());
    id_ex_rs.write(id_out_rs.read());
    id_ex_rt.write(id_out_rt.read());
    id_ex_rd.write(id_out_rd.read());
    id_ex_is_branch.write(id_out_is_branch.read());
    id_ex_is_jump.write(id_out_is_jump.read());
    id_ex_reads_rt.write(id_out_reads_rt.read());
}

void Processor::ex_mem_pipeline_reg() {
    if (reset.read()) {
        ex_mem_instruction.write(0);
        ex_mem_pc.write(0);
        ex_mem_alu_result.write(0);
        ex_mem_mem_write_data.write(0);
        ex_mem_rd.write(0);
        ex_mem_ctrl_reg_write.write(false);
        ex_mem_ctrl_mem_read.write(false);
        ex_mem_ctrl_mem_write.write(false);
        ex_mem_ctrl_mem_to_reg.write(false);
        ex_mem_ctrl_write_psw.write(false);
        ex_mem_flag_z.write(false);
        ex_mem_flag_n.write(false);
        ex_mem_flag_write_en.write(false);
        return;
    }
    ex_mem_instruction.write(ex_out_instruction.read());
    ex_mem_pc.write(ex_out_pc.read());
    ex_mem_alu_result.write(ex_out_alu_result.read());
    ex_mem_mem_write_data.write(ex_out_mem_write_data.read());
    ex_mem_rd.write(ex_out_rd.read());
    ex_mem_ctrl_reg_write.write(ex_out_ctrl_reg_write.read());
    ex_mem_ctrl_mem_read.write(ex_out_ctrl_mem_read.read());
    ex_mem_ctrl_mem_write.write(ex_out_ctrl_mem_write.read());
    ex_mem_ctrl_mem_to_reg.write(ex_out_ctrl_mem_to_reg.read());
    ex_mem_ctrl_write_psw.write(ex_out_ctrl_write_psw.read());
    ex_mem_flag_z.write(ex_out_flag_z.read());
    ex_mem_flag_n.write(ex_out_flag_n.read());
    ex_mem_flag_write_en.write(ex_out_flag_write_en.read());
}

void Processor::mem_wb_pipeline_reg() {
    if (reset.read()) {
        mem_wb_alu_result.write(0);
        mem_wb_mem_data.write(0);
        mem_wb_rd.write(0);
        mem_wb_ctrl_reg_write.write(false);
        mem_wb_ctrl_mem_to_reg.write(false);
        mem_wb_flag_z.write(false);
        mem_wb_flag_n.write(false);
        mem_wb_flag_write_en.write(false);
        return;
    }
    mem_wb_alu_result.write(mem_out_alu_result.read());
    mem_wb_mem_data.write(mem_out_mem_data.read());
    mem_wb_rd.write(mem_out_rd.read());
    mem_wb_ctrl_reg_write.write(mem_out_ctrl_reg_write.read());
    mem_wb_ctrl_mem_to_reg.write(mem_out_ctrl_mem_to_reg.read());
}

void Processor::flag_update_process() {
    sig_flag_z_to_rf.write(ex_mem_flag_z.read());
    sig_flag_n_to_rf.write(ex_mem_flag_n.read());
    sig_flag_write_to_rf.write(ex_mem_flag_write_en.read());
}

void Processor::update_cu_opcode() {
    sig_cu_opcode.write((if_id_instruction.read() >> 12) & 0xF);
}

void Processor::if_id_decode_signals() {
    sc_uint<16> instr = if_id_instruction.read();
    sc_uint<4> op = (instr >> 12) & 0xF;
    sig_if_id_rs.write((instr >> 9) & 0x7);
    sig_if_id_rt.write((instr >> 6) & 0x7);
    bool reads_rt = (op == OP_ADD || op == OP_SUB || op == OP_AND ||
                     op == OP_OR || op == OP_XOR || op == OP_CMP || op == OP_ST);
    sig_if_id_reads_rt.write(reads_rt);
}

void Processor::load_program(const sc_uint<16>* program, int size, int start_addr) {
    inst_memory->load_program(program, size, start_addr);
}

void Processor::write_data_mem(int addr, sc_uint<16> data) {
    data_memory->write_data(addr, data);
}

sc_uint<16> Processor::read_data_mem(int addr) {
    return data_memory->read_data(addr);
}

void Processor::print_registers() {
    reg_file->print_registers();
}

void Processor::print_data_memory(int start, int count) {
    data_memory->dump(start, count);
}

sc_uint<16> Processor::get_register(int idx) {
    return reg_file->get_register(idx);
}
