#include "decls.h"

// @ 0x1008a4f0 open  regalloc: the original saves ecx/esi/edi and keeps t in esi, the loop in edi and the recursion element in ecx; this build saves ebx/esi/edi and keeps t in edi, the loop in ebx and the element in esi, with the mod-list call in a different block
struct UnknownSym {
    char field_0[0x18];             // 0
    Tuple *field_18;                // 0x18
};

int __fastcall LurHasUnknownLeaf(Tuple *t, tagLOOP *loop)
{
    unsigned mask = 1u << t->kind;
    if ((mask & 0x180) || (mask & 0x18))
        return 1;
    if (!(mask & 6)) {
        if (LurTupIsPrimaryOrRenamableSecondary(t, loop))
            return 1;
        return LurTupInModifiedList((tagTUPLIST *)loop->lur->field_5c, t, 0);
    }
    UnknownSym *sym = (UnknownSym *)t->field_24;
    Tuple *p = sym ? sym->field_18 : 0;
    if (p) {
        for (Tuple *x = p->src; x; x = x->next) {
            if (LurHasUnknownLeaf(x, loop))
                return 1;
        }
    } else if (LurTupIsPrimaryOrRenamableSecondary(t, loop)) {
        return 1;
    }
    return LurTupInModifiedList((tagTUPLIST *)loop->lur->field_5c, t, 0);
}
