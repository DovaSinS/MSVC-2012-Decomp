// Recognising an argument that is a structure passed by value.
#include "internal.h"

struct CheckC { char pad[4]; int field_4; };
struct CheckR { char pad[0x43]; unsigned char flag : 1; unsigned char : 7; };
struct CheckP {
    char pad[4];
    CheckR *field_4;
    char pad2[4];
    CheckC *field_c;
};
struct CheckM { char pad[0xc]; CheckP *field_c; };
struct CheckN {
    char pad[0xc];
    unsigned char byte_c;
    char pad_d[0x17];
    CheckM *field_24;
};
struct CheckF18 {
    char pad[8];
    int opcode;                             // 0x50d for the intrinsic of interest
    char pad_c[0x24];
    CheckN *field_30;
};
struct CheckSym { char pad[0x18]; CheckF18 *field_18; };

// @ 0x100d0700 open regalloc: the original walks the chain in ecx/edx and keeps a separate return-1 block (xor eax,eax; inc eax; ret); this build walks it in eax/ecx and folds the final flag test into the return value. The conditions and offsets are otherwise identical.
int __fastcall ItfArgIsStructurePassedByValue(Tuple *t)
{
    if (!((1 << t->kind) & 6))
        return 0;
    CheckF18 *f = ((CheckSym *)t->sym)->field_18;
    if (!f || f->opcode != 0x50d)
        return 0;
    CheckN *n = f->field_30;
    if (n->byte_c != 3)
        return 0;
    CheckP *p = n->field_24->field_c;
    if (!p->field_c->field_4)
        return 0;
    if (!p->field_4->flag)
        return 0;
    return 1;
}
