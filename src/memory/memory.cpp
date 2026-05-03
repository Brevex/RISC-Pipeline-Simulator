#include "memory.h"
#include <iostream>
#include <iomanip>

using namespace std;

void InstMemory::memory_process() {
    if (reset.read()) {
        data_out.write(0);
        return;
    }
    sc_uint<12> address = addr.read();
    if (write_en.read()) {
        mem[address] = data_in.read();
    }
    if (read_en.read()) {
        data_out.write(mem[address]);
    } else {
        data_out.write(0);
    }
}

void InstMemory::load_program(const sc_uint<16>* program, int size, int start_addr) {
    for (int i = 0; i < size && (start_addr + i) < MI_SIZE; i++) {
        mem[start_addr + i] = program[i];
    }
}

sc_uint<16> InstMemory::read_data(int addr_val) {
    if (addr_val >= 0 && addr_val < MI_SIZE) return mem[addr_val];
    return 0;
}

void InstMemory::dump(int start, int count) {
    cout << "=== Memoria de Instrucoes [" << start << ".." << (start + count - 1) << "] ===" << endl;
    for (int i = start; i < (start + count) && i < MI_SIZE; i += 4) {
        cout << "  [" << setw(4) << i << "]: ";
        for (int j = 0; j < 4 && (i + j) < MI_SIZE; j++) {
            cout << "0x" << setfill('0') << setw(4) << hex << mem[i + j].to_int() << " ";
        }
        cout << endl;
    }
    cout << dec << setfill(' ');
}

void DataMemory::memory_process() {
    if (reset.read()) {
        data_out.write(0);
        return;
    }
    sc_uint<10> address = addr.read();
    if (write_en.read()) {
        mem[address] = data_in.read();
    }
    if (read_en.read()) {
        data_out.write(mem[address]);
    } else {
        data_out.write(0);
    }
}

void DataMemory::write_data(int addr_val, sc_uint<16> data) {
    if (addr_val >= 0 && addr_val < MD_SIZE) mem[addr_val] = data;
}

sc_uint<16> DataMemory::read_data(int addr_val) {
    if (addr_val >= 0 && addr_val < MD_SIZE) return mem[addr_val];
    return 0;
}

void DataMemory::dump(int start, int count) {
    cout << "=== Memoria de Dados [" << start << ".." << (start + count - 1) << "] ===" << endl;
    for (int i = start; i < (start + count) && i < MD_SIZE; i += 4) {
        cout << "  [" << setw(4) << i << "]: ";
        for (int j = 0; j < 4 && (i + j) < MD_SIZE; j++) {
            cout << "0x" << setfill('0') << setw(4) << hex << mem[i + j].to_int() << " ";
        }
        cout << endl;
    }
    cout << dec << setfill(' ');
}