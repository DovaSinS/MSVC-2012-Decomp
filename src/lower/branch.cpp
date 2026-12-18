// Lowering: turn a branch tuple into an adjacent comparison.
#include "fleet/lower_main.h"

extern __declspec(thread) void *tls_113f4;

struct BranchInfo { char pad[0x10]; unsigned bits; };
struct BranchSym { char pad[0x18]; BranchInfo *field_18; };

// @ 0x10044ee0 open regalloc: the original reserves a word with push ecx / pop ecx and computes the new condition code in cl from a copy held in dl; every source form here emits one word less and computes it in al from a copy in cl
Tuple * __fastcall LoBranch(Tuple *t)
{
    Tuple *second = t->src->next;
    if ((((BranchSym *)second->sym)->field_18->bits & 0x1f000) == 0x2000) {
        unsigned char old = t->condition;
        unsigned char inv = TupCCUnsigned[old & 0x1f];
        t->condition = (unsigned char)(old ^ ((old ^ inv) & 0x1f));
    }
    second->reg = (tagSYM *)((char *)tls_113f4 + 0x89e4);
    t->opcode = MapOpcode(0xff);
    LoMakeCmpAdjacent(t, (Tuple *)((BranchSym *)second->sym)->field_18);
    return t;
}
