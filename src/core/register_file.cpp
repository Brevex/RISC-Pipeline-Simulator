#include "register_file.h"
#include <iostream>

using namespace std;

void RegisterFile::read_process() {
    if (reset.read()) {
        read_data1.write(0);
        read_data2.write(0);
        flag_z.write(false);
        flag_n.write(false);
        return;
    }

    sc_uint<3> addr1 = read_addr1.read();
    sc_uint<3> addr2 = read_addr2.read();
    sc_uint<16> val1 = (addr1 == 0) ? sc_uint<16>(0) : registers[addr1];
    sc_uint<16> val2 = (addr2 == 0) ? sc_uint<16>(0) : registers[addr2];

    if (write_en.read() && write_addr.read() != 0) {
        if (write_addr.read() == addr1) val1 = write_data.read();
        if (write_addr.read() == addr2) val2 = write_data.read();
    } else if (last_write_valid && last_write_addr != 0) {
        if (last_write_addr == addr1) val1 = last_write_data;
        if (last_write_addr == addr2) val2 = last_write_data;
    }

    read_data1.write(val1);
    read_data2.write(val2);
    flag_z.write(psw_z);
    flag_n.write(psw_n);
}

void RegisterFile::write_process() {
    if (reset.read()) {
        for (int i = 0; i < REG_COUNT; i++) registers[i] = 0;
        psw_z = false;
        psw_n = false;
        last_write_addr = 0;
        last_write_data = 0;
        last_write_valid = false;
        return;
    }

    if (write_en.read()) {
        sc_uint<3> waddr = write_addr.read();
        if (waddr != 0) {
            registers[waddr] = write_data.read();
            last_write_addr = waddr;
            last_write_data = write_data.read();
            last_write_valid = true;
        }
    } else {
        last_write_valid = false;
    }

    if (flag_write_en.read()) {
        psw_z = flag_z_in.read();
        psw_n = flag_n_in.read();
    }
}

void RegisterFile::print_registers() {
    cout << "=== Banco de Registradores ===" << endl;
    for (int i = 0; i < REG_COUNT; i++) {
        cout << "  R" << i << ": 0x" << hex << registers[i].to_int()
             << " (" << dec << (short)registers[i].to_int() << ")" << endl;
    }
    cout << "  Flags: Z=" << psw_z << ", N=" << psw_n << endl;
    cout << dec;
}

sc_uint<16> RegisterFile::get_register(int idx) {
    if (idx >= 0 && idx < REG_COUNT) return registers[idx];
    return 0;
}

void RegisterFile::set_register(int idx, sc_uint<16> value) {
    if (idx > 0 && idx < REG_COUNT) registers[idx] = value;
}