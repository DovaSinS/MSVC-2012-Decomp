#include "ssa.h"

// The first byte of the register tuple records which operand position it is.
struct RegOp {
    char pad[8];                    // 0x00
    unsigned char opcode;           // 0x08
    char rest[0x17];                // 0x09
    unsigned field_20;              // 0x20
};

// @ 0x1008f170 open other: the opcode dispatch and both matching paths are profile-cold blocks at 0x102cd667 and 0x102cd6ee; the source form of the second path is not recovered.
int __fastcall SsaIgnoreSrcMd(Tuple *t, Tuple *s)
{
    unsigned op = t->opcode;

    if (op <= 0x2b7) {
        if (op >= 0x2b5)
            return 1;
        if (op == 0x16d) {
            Tuple *src = t->src;
            Tuple *n = src->next;
            if (n->kind != 7 || s != src)
                return 0;
            if (n->field_28 == -1 && n->field_2c == -1)
                return 1;
            unsigned short parts = t->type & 0xfff;
            if (parts == 4 && n->field_28 == -1 && n->field_2c == 0)
                return 1;
            if (parts == 2 && n->field_28 == 0xffff && n->field_2c == 0)
                return 1;
            return 0;
        }
        if (op == 0x1ff)
            return 1;
        if (op != 0x21b)
            return 0;
        Tuple *src = t->src;
        if (src->kind != 1)
            return 0;
        Tuple *reg = (Tuple *)src->field_28;
        if (!reg || ((RegOp *)reg)->opcode != 1)
            return 0;
        Tuple *second = src->next;
        if (second->kind != 1)
            return 0;
        Tuple *reg2 = (Tuple *)second->field_28;
        if (!reg2 || ((RegOp *)reg2)->opcode != 1)
            return 0;
        if (reg->field_20 != reg2->field_20)
            return 0;
        if (s == src || s == second)
            return 1;
        return 0;
    }

    if (op == 0x3cc)
        return 1;
    return (op - 0x3e8) <= 1;
}
