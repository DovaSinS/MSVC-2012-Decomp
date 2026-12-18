// Lowering: the operand-equivalence pairs for an opcode.
#include "fleet/lower_main.h"

struct LOOPEQS {
    int pairs[4];
};

// @ 0x10196860 open schedule: the original keeps all opcode comparisons in one leading block with four shared return blocks; every source form here splits or merges them differently
int __fastcall LoMdGetOpeqPairs(Tuple *t, LOOPEQS *out)
{
    unsigned op = t->opcode;
    if (!(Opcode_dope[op] & 0x40))
        return 0;
    if (op < 0x22) {
        out->pairs[0] = 1;
        out->pairs[1] = 1;
        return 1;
    }
    if (op <= 0x31) {
        out->pairs[0] = 1;
        out->pairs[1] = 3;
        return 1;
    }
    if (op == 0x126) {
        out->pairs[0] = 1;
        out->pairs[1] = 1;
        out->pairs[2] = 2;
        out->pairs[3] = 2;
        return 1;
    }
    if (op > 0x2b1) {
        if (op > 0x2b3) {
            out->pairs[0] = 1;
            out->pairs[1] = 1;
            return 1;
        }
        out->pairs[0] = 1;
        out->pairs[1] = 1;
        out->pairs[2] = 2;
        out->pairs[3] = 2;
        return 1;
    }
    out->pairs[0] = 1;
    out->pairs[1] = 1;
    return 1;
}
