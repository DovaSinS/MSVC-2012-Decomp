#include "lur.h"

extern int NoCodeGenPass;

struct TermInfo {
    char pad[8];
    char op;                                       // 0x8
    char f9;                                       // 0x9
    char fa;                                       // 0xa
    char pad2[1];
    int field_c;                                   // 0xc
    char pad3[8];
    int field_18;                                  // 0x18
    char pad4[0x28];
    char field_44;                                 // 0x44
};

struct BlockInfo { char pad[0xac]; tagLOOP *owner; };

int __fastcall FPMOperationIsAllowed(int op);
tagBLOCK *__fastcall FindBlock(tagBLOCK *b);

// @ 0x101aa560 open layout: this function has cold blocks moved to the far area; the build keeps the flag in a register
// where the original uses bh and places the NoCodeGenPass and the register-attribute checks in a different order.
int __fastcall LurCheapDivision(tagLOOP *l, Tuple *t)
{
    if ((t->field_14 & 0x1f000) == 0x5000)
        return 0;
    Tuple *s = t->dst->next;
    int kind = s->kind;
    unsigned int bit = 1u << kind;
    if (!(bit & 0x180))
        return 0;
    if (!FPMOperationIsAllowed(0xb))
        return 0;
    if (NoCodeGenPass) {
        if (kind == 1)
            return 1;
        if (kind == 2 && (((TermInfo *)s->field_24)->field_44 & 4))
            return 1;
        return 0;
    }
    if (kind == 1)
        return 1;
    if (kind != 2)
        return 0;
    TermInfo *ti = (TermInfo *)s->field_24;
    if (ti->field_c != 0)
        return 0;
    char op = ti->op;
    if (op == 3 || op == 5)
        return 1;
    if (op == 4) {
        if (!(ti->f9 & 2))
            return 0;
        if (ti->fa & 0x80)
            return 0;
        return 1;
    }
    if (op != 6 || !s->block)
        return 0;
    return ((BlockInfo *)FindBlock(s->block))->owner != l;
}
