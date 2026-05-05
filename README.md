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

## Build

```bash
mkdir build && cd build
cmake ..
make
```

## Run Tests

```bash
./test_runner
```
