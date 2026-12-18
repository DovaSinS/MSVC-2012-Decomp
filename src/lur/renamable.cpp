// Recognise a primary or renamable secondary induction variable.
#include "tuple.h"

struct tagLOOP {
    char pad_0[0x40];
    void *ivs;                                      // 0x40
    void *secondary;                                // 0x44
};

struct tagSYM;
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);
int __fastcall LurCanRenameSecondaryIV(void *node);

struct RenameNode {
    Tuple *t;                                       // 0x0
    void *next;                                     // 0x14
};

struct IvInfo {
    char pad_0[0x48];
    tagSYM *sym;                                    // 0x48
};

// @ 0x1008a560 open other: both symbol comparisons and the secondary scan are present; the build places the early exits and the second comparison differently
int __fastcall LurTupIsPrimaryOrRenamableSecondary(Tuple *t, tagLOOP *loop)
{
    if (t->kind == 2) {
        tagSYM *sym = *(tagSYM **)((char *)t + 0x24);
        IvInfo *iv = (IvInfo *)loop->ivs;
        if (iv && iv->sym && SymCmpSym(sym, iv->sym))
            return 1;
        for (RenameNode *p = (RenameNode *)loop->secondary; p; p = (RenameNode *)p->next) {
            if (!LurCanRenameSecondaryIV(p))
                return 0;
            tagSYM *cand = *(tagSYM **)((char *)p->t + 0x24);
            if (SymCmpSym(sym, cand))
                return 1;
        }
    }
    return 0;
}
