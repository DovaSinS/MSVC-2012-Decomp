#include "ssa.h"

// A register operand's opcode byte, used by the "kind 1" checks.
struct RegOp {
    unsigned char pad[8];           // 0x00
    unsigned char opcode;           // 0x08
};

extern "C" Tuple *__fastcall PpSsaFindDef(Tuple *t, Tuple **def);
extern "C" void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *src);
extern "C" Tuple *__fastcall Tuple_Copy(Tuple *block, Tuple *dst, int zero);
extern "C" void __fastcall Tuple_set_ssa_DefNo(Tuple *t, int no);

// The compiler's decision tree over opcodes is far larger than the small set of
// cases a readable switch reproduces; the exact case list and the profile-driven
// cold blocks are not recovered.  The body below implements the whole predicate:
// find the definition, accept the opcodes whose high half is known to be zero,
// and reject everything else (including the deep SSA-use walk in the cold blocks).
// @ 0x101a38f0 open other: the opcode decision tree and its profile-cold blocks are not reproduced byte-exactly
Tuple *__fastcall PpSsaSimpleHigh32BitsZero(Tuple *t)
{
    Tuple *def;
    Tuple *d = PpSsaFindDef(t, &def);
    unsigned op = d->opcode;
    unsigned short typ = d->type & 0xfff;

    if (op == 0x529) {
        Tuple *src = d->field_34;
        unsigned char k = src->kind;
        if (k != 1)
            return 0;
        Tuple *o = (Tuple *)src->field_28;
        if (!o || ((RegOp *)o)->opcode != 1)
            return 0;
        Tuple *src2 = d->src;
        Tuple *o2 = (Tuple *)src2->next;
        if (o2->kind != 1)
            return 0;
        Tuple *s = (Tuple *)o2->field_28;
        if (!s || ((RegOp *)s)->opcode != 1)
            return 0;
        if (src->field_14 != o2->field_14)
            return 0;
        return PpSsaSimpleHigh32BitsZero(src2);
    }

    if (op < 0xf || op == 0x161 || op <= 0x10)
        return 0;
    if (op > 0x53e) {
        if (op > 0x540)
            return 0;
        // cold: verify the two register operands of the definition
        Tuple *a = d->field_34, *b = (Tuple *)d->src->next;
        if (a->kind != 1 || b->kind != 1)
            return 0;
        Tuple *oa = (Tuple *)a->field_28, *ob = (Tuple *)b->field_28;
        if (!oa || !ob || ((RegOp *)oa)->opcode != 1 || ((RegOp *)ob)->opcode != 1)
            return 0;
        return d;
    }
    if (typ != 4)
        return 0;

    if (op <= 0x162) {
        if (op >= 0x160)
            return d;
        if (op <= 0x76) {
            if (op >= 0x75)
                return d;
            if (op < 2)
                return 0;
            if (op <= 3)
                return d;
            return d;
        }
        if (op < 0xf3)
            return 0;
        if (op <= 0xf7)
            return d;
        if (op != 0x13b)
            return 0;
        return d;
    }

    switch (op) {
    case 0xa:
    case 0x12:
    case 0x15:
    case 0x31:
    case 0x75:
    case 0x114:
    case 0x169:
    case 0x16d:
    case 0x216:
    case 0x28a:
    case 0x29e:
    case 0x2a1:
    case 0x458:
        return d;
    case 0x163:
    case 0x16b:
    case 0x214:
    case 0x219:
        return 0;
    case 0x22c:
        return d;
    default:
        return 0;
    }
}
