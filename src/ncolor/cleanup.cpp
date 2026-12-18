// Cleanup of a load candidate.
#include "fleet/tuple_s003.h"

struct tagNCOLLOAD {
    char field_0[8];                                // 0x0
    Tuple *field_8;                                 // 0x8
    char field_c[8];                                // 0xc
    unsigned field_14;                              // 0x14
    char field_18[4];                               // 0x18
    unsigned field_1c;                              // 0x1c
};

extern __declspec(thread) Tuple **tls_f654;
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);

// @ 0x100c64b0 open regalloc: the original saves ecx, esi and edi in the prologue and keeps the load in edi and the index in esi across the test; c2 shrink-wraps esi into the cold block or swaps the two registers
void NColCleanupLoad(tagNCOLLOAD *load)
{
    unsigned reg = load->field_14;
    unsigned kind = load->field_1c & 0xf;
    if (kind == 4)
        NColRemoveDummyComponentUses(tls_f654[reg], load->field_8, reg);
}
