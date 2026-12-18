// Find a tuple that uses a condition code.
#include "tuple.h"

struct OpcodeDope {
    int flags;
    int field_4;
};
extern OpcodeDope Opcode_dope[];

#pragma pack(push, 1)
struct SrcSym {
    char gap[0x37];
    Tuple *tuple;                                   // +0x37, unaligned
};
#pragma pack(pop)

// @ 0x101b1ab0 open regalloc: opcode sits in edx in the original but eax here, and the hot/cold block order differs
Tuple *__fastcall MdmCCUsed(Tuple *t)
{
    int count = 0;
    Tuple *p = t;
    if (p->opcode != 0x103)
        p = p->next;
    for (;;) {
        if (!p)
            return 0;
        if (!(p->flags & 1)) {
            p = p->next;
            continue;
        }
        int op = p->opcode;
        if (op == 0 || (unsigned)op >= 0x4f5) {
            p = p->next;
            continue;
        }
        int dope = Opcode_dope[op].flags;
        if (dope & 4)
            return p;
        if (dope & 2)
            return 0;
        if (op == 0x103) {
            Tuple *s = p->src;
            if (s->kind != 4 || s->opcode != 0x506)
                return 0;
            p = ((SrcSym *)s->field_24)->tuple;
            if (++count > 3)
                return p;
            continue;
        }
        p = p->next;
    }
}
