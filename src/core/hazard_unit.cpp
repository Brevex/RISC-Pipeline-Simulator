#include "hazard_unit.h"

void HazardUnit::hazard_process() {
    forward_a.write(0);
    forward_b.write(0);
    stall_if.write(false);
    stall_id.write(false);
    flush_ex.write(false);
    flush_id.write(false);
    flush_if.write(false);

    if (ex_mem_reg_write.read() && (ex_mem_rd.read() != 0) &&
        (ex_mem_rd.read() == id_ex_rs.read())) {
        forward_a.write(FWD_EX_MEM);
    } else if (mem_wb_reg_write.read() && (mem_wb_rd.read() != 0) &&
               (mem_wb_rd.read() == id_ex_rs.read())) {
        forward_a.write(FWD_MEM_WB);
    }

    if (id_ex_reads_rt.read()) {
        if (ex_mem_reg_write.read() && (ex_mem_rd.read() != 0) &&
            (ex_mem_rd.read() == id_ex_rt.read())) {
            forward_b.write(FWD_EX_MEM);
        } else if (mem_wb_reg_write.read() && (mem_wb_rd.read() != 0) &&
                   (mem_wb_rd.read() == id_ex_rt.read())) {
            forward_b.write(FWD_MEM_WB);
        }
    }

    bool rs_hazard = ex_mem_mem_read.read() && ex_mem_reg_write.read() &&
                     (ex_mem_rd.read() != 0) && (ex_mem_rd.read() == id_ex_rs.read());
    bool rt_hazard = id_ex_reads_rt.read() && ex_mem_mem_read.read() &&
                     ex_mem_reg_write.read() && (ex_mem_rd.read() != 0) &&
                     (ex_mem_rd.read() == id_ex_rt.read());

    if (rs_hazard || rt_hazard) {
        stall_if.write(true);
        stall_id.write(true);
        flush_ex.write(true);
    }

    if (jump_taken.read()) {
        flush_if.write(true);
        flush_id.write(true);
    } else if (branch_taken.read()) {
        flush_if.write(true);
        flush_id.write(true);
    }
}