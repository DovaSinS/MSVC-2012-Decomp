// Look up a symbol in the per-thread IV rename hash.
#include "tuple.h"

struct tagSYM;
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);

enum SR_Action { SR_NONE = 0, SR_ONE = 1 };

struct RenameEntry {
    tagSYM *sym;                                    // 0x0
    tagSYM *result;                                 // 0x4
    char pad_8[4];                                  // 0x8
    int action;                                     // 0xc
    RenameEntry *next;                              // 0x10
};

struct RenameState {
    char pad_0[0xf1dc];
    RenameEntry *table[0x40];                       // 0xf1dc
};
extern __declspec(thread) RenameState tls_0;

// @ 0x1008f5d0 open regalloc: the original keeps the hash base in eax and the entry in esi; the build's registers and its chained walk differ
tagSYM *__fastcall LurFindInIvRenameHash(tagSYM *sym, SR_Action action)
{
    unsigned h = (*(unsigned *)((char *)sym + 0xc) >> 3) & 0x3f;
    RenameEntry *p = tls_0.table[h];
    while (p) {
        if (p->action == (int)action && SymCmpSym(sym, p->sym))
            return p->result;
        p = p->next;
    }
    return 0;
}
