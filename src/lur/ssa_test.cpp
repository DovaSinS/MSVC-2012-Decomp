// Deriving a test tuple from an SSA definition (lur.obj).
#include "lur.h"

struct DerSym {
    char pad_0[8];
    unsigned char op;                                  // 0x8
    unsigned char f9;                                  // 0x9
    unsigned char fa;                                  // 0xa
    char pad_b[1];
    void *field_c;                                     // 0xc
    char pad_10[0x34];
    unsigned char flags44;                             // 0x44
};
struct DerInner { char pad_0[0x10]; int field_10; };

// @ 0x10087300 open  layout: profile moved the NoCodeGenPass and kind-2 checks into a cold block; this compiler keeps one body and also turns the final opcode test into branchless masking
Tuple *__fastcall LurDeriveTestFromSsa(Tuple *t)
{
    Tuple *next = t->src->next;
    unsigned char kind = next->kind;
    bool ok;
    if (g_103e78cc) {
        ok = kind == 1 || (kind == 2 && (((DerSym *)next->sym)->flags44 & 4) != 0);
    } else {
        ok = false;
        if (kind == 2) {
            DerSym *sym = (DerSym *)next->sym;
            if (((DerInner *)sym->field_c)->field_10 == 0) {
                unsigned char op = sym->op;
                if (op == 3 || op == 4 || op == 5 ||
                    (op == 6 && (!(sym->f9 & 2) || !(sym->fa & 0x80))))
                    ok = true;
            }
        }
    }
    if (!ok)
        return 0;
    Tuple *p = (Tuple *)next->prev;
    if (!p)
        return 0;
    p = (Tuple *)p->prev;
    if (p->opcode != 0x53d)
        return 0;
    return p;
}
