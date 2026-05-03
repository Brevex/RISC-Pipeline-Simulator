#include "wb_stage.h"
#include <iostream>

void WBStage::wb_process() {
    if (ctrl_mem_to_reg.read()) {
        write_data.write(mem_data_in.read()); 
    } else {
        write_data.write(alu_result_in.read());
    }
    
    write_addr.write(rd_in.read());
    reg_write_en.write(ctrl_reg_write.read());
}
