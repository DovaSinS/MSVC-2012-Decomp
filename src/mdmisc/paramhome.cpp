// Does the function refer to the incoming parameter home locations?
#include "tuple.h"

struct PhTls {
    char gap_116b0[0x116b0];
    int field_116b0;                                // +0x116b0
};
extern __declspec(thread) PhTls tls_0;

struct PhFunc {
    char gap_8[8];
    Tuple *first;                                   // +8
};
struct PhSym { char gap_8[8]; unsigned char kind; }; // +8
struct PhOperand { char gap_c[0xc]; unsigned char kind; }; // +0xc

// @ 0x1008fa80 open other: the operand-chain walk and the two return blocks are placed differently in the original
int __fastcall MdmUsesParamHomeLocations(tagFUNC *f)
{
    if (tls_0.field_116b0)
        return 1;
    Tuple *t = ((PhFunc *)f)->first->next;
    int seen = 0;
    for (;;) {
        t = t->next;
        if (!t)
            return 0;
        if (!(t->flags & 1))
            continue;
        Tuple *s = t->src;
        if (!s) {
            if (seen++)
                continue;
            s = t->dst;
            if (!s)
                continue;
        }
        while (s && !((1u << ((PhOperand *)s)->kind) & 0xc))
            s = s->next;
        if (!s)
            return 0;
        return ((PhSym *)s->field_24)->kind == 5 ? 1 : 0;
    }
}
