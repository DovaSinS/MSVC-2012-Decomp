// Decode the scheduling callbacks for an instruction: several opcodes get their own interpretation of the
// operand list, the low twelve bits of field_10 and the register attributes of the destination.
#include "tuple.h"

struct Sym32 {
    char field_0[0x20];
    int attrib;                     // 0x20
    char field_24[4];
    Tuple *def;                     // 0x28
};

extern unsigned char RegAttrib[];

int __fastcall SchmdHasMemoryAccesses(Tuple *t, int which, int scanSrc);

static int scanForReg(Tuple *list)
{
    for (Tuple *e = list; e; e = e->next) {
        if (e->kind == 6 || ((1u << e->kind) & 0x18) || e->kind == 2)
            return 1;
    }
    return 0;
}

// @ 0x100e6520 open layout: the original's rare opcode cases live in a cold area reached through a jump table; this source keeps every case in one switch, so the block placement cannot match without forcing the layout.
int __fastcall SchmdDecoderCallbacks(Tuple *t)
{
    unsigned opcode = t->opcode;
    switch (opcode) {
    case 0xf5: {
        unsigned sub = t->type.bits & 0xfff;
        if (sub == 1)
            return 2;
        if (sub == 2)
            return 3;
        return SchmdHasMemoryAccesses(t, 1, 1) ? 3 : 2;
    }
    case 0x13e:
        return SchmdHasMemoryAccesses(t, 1, 0) + 1;
    case 0x163: {
        Tuple *src = t->src;
        if (src && src->kind == 7) {
            Sym32 *sym = (Sym32 *)src->field_28;
            if (sym && sym->def && sym->def->kind == 1)
                return 2;
        }
        return 3;
    }
    case 0x200:
    case 3: {
        Tuple *dst = t->dst;
        Sym32 *sym = dst ? (Sym32 *)dst->field_28 : 0;
        if (sym && sym->attrib && (RegAttrib[sym->attrib] & 2))
            return SchmdHasMemoryAccesses(t, 1, 0) ? 2 : 3;
        return 3;
    }
    case 0x125: {
        unsigned sub = t->type.bits & 0xfff;
        if (sub == 1)
            return 2;
        return scanForReg(t->src) ? 3 : 2;
    }
    default: {
        unsigned sub = t->type.bits & 0xfff;
        return scanForReg(t->src) ? (sub == 2 ? 3 : 2) : 1;
    }
    }
}
