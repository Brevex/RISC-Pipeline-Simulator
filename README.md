# RISC Pipeline Simulator

16-bit RISC pipeline simulator in SystemC with 5-stage classic architecture (IF, ID, EX, MEM, WB).

## ISA

| Type | Format (16 bits) | Instructions |
|------|-------------------|--------------|
| R-type | `op(4) \| rs(3) \| rt(3) \| rd(3) \| funct(3)` | ADD, SUB, AND, OR, XOR, NOT, CMP |
| I-type | `op(4) \| rs(3) \| rt(3) \| imm(6)` | LD, ST, JN, JZ |
| J-type | `op(4) \| addr(12)` | J |

- 8 general-purpose registers (R0-R7), R0 hardwired to zero
- 16-bit word size
- Instruction memory: 4096 words (12-bit address)
- Data memory: 1024 words (10-bit address)

## Prerequisites

- C++11 compiler (g++ or clang++)
- CMake >= 3.10
- SystemC 2.3.3

## Build

```bash
mkdir build && cd build
cmake -DSYSTEMC_HOME=/path/to/systemc ..
make
```

If SystemC is installed in a standard path (`/usr/local/systemc`, `~/.local/systemc`), CMake will detect it automatically:

```bash
mkdir build && cd build
cmake ..
make
```

## Run Tests

```bash
cd build
./test_runner
```

Expected output:

```
=== RISC Pipeline Testbench ===

--- ALU Test ---
  OK: LD R1 R1=0xaa
  OK: LD R2 R2=0xff
  OK: ADD R3=0x1a9
  OK: SUB R4=0x55
  OK: AND R5=0xaa
  OK: OR R6=0xff
  OK: XOR R7=0x55
--- Memory Test (LD/ST) ---
  OK: LD R1 R1=0x32
  OK: LD R2 R2=0x46
  OK: ADD R3 R3=0x78
  OK: ST MEM[10] MEM[10]=0x78
--- Branch Test (J, JZ, JN) ---
  OK: Loop R4 R4=0xf
  OK: Store MEM[3] MEM[3]=0xf

=== ALL TESTS PASSED ===
```