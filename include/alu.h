#ifndef ALU_H
#define ALU_H

#include <systemc.h>
#include "constants.h"

class ALU {
public:
    void compute(sc_uint<16> a, sc_uint<16> b, sc_uint<3> ctrl, sc_uint<16>& res, bool& fz, bool& fn);
};

#endif
