#include "mem_stage.h"

void MEMStage::mem_process() {
    sc_uint<16> alu_res = alu_result_in.read();
    sc_uint<16> write_data = mem_write_data_in.read();
    sc_uint<3> rd = rd_in.read();

    sc_uint<10> mem_addr_val = alu_res.range(9, 0);

    mem_addr.write(mem_addr_val);
    mem_data_out.write(write_data);
    mem_read_en.write(ctrl_mem_read.read());
    mem_write_en.write(ctrl_mem_write.read());

    instruction_out.write(instruction_in.read());
    alu_result_out.write(alu_res);
    mem_data_out_wb.write(mem_data_in.read());
    rd_out.write(rd);
    ctrl_reg_write_out.write(ctrl_reg_write.read());
    ctrl_mem_to_reg_out.write(ctrl_mem_to_reg.read());
}