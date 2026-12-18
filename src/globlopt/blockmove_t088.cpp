// Removing the initialization type from a block-move tuple.
#include "tuple.h"

// The WVM flag is a field of the thread state, which starts at TLS offset 8.
struct WvmState {
    char pad[0x123ec];
    int wvm;
};
extern __declspec(thread) WvmState tls_8;

extern TupleType g_103e790c;

// @ 0x101a4b80 open regalloc: the original keeps t in ebx and the return slot in edi, does add eax,8 and puts the 0xad test in a cold block; the build swaps the registers and folds the offset.
TupleType __fastcall LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *p)
{
    volatile unsigned bits;
    WvmState *state = &tls_8;
    Tuple *tuple = t;
    if (state->wvm != 0 && tuple->field_48 == 0xad) {
        *p = 1;
        bits = tuple->src->next->type.bits;
    } else {
        bits = g_103e790c.bits;
        Tuple *x = tuple->src;
        do {
            if (x->kind == 7) {
                bits = (unsigned)x->reg;
                *p = (unsigned char)(((unsigned)x->block >> 13) & 1);
                Tuple::RemoveSrc(tuple, x);
                break;
            }
            x = x->next;
        } while (x);
    }
    TupleType result;
    result.bits = bits;
    return result;
}
