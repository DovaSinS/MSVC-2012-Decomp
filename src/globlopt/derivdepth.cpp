// Find how many derivation steps remove a symbol from its induction variable.
#include "globopt.h"

struct DepNode {
    DepNode *next;                              // +0
    char pad_4[4];
    tagSYM *sym;                                // +8
};

Tuple *__fastcall LoptTupConstK(tagSYM *sym, tagSYM *same);
unsigned char __fastcall LoptRegionConstRequiresReg(Tuple *t);
int __fastcall LoptHasNonIncUse(tagSYM *sym);
int __fastcall LoptIsDependentInduc(tagSYM *dep, tagSYM *sym);

// @ 0x1015b400 open schedule: the original places its early-return blocks at the end and top-tests the dependency chain; this build's blocks are ordered with the tests inline and the loop bottom-tested
int LoptDerivationDepth(tagSYM *sym, tagSYM *same, int depth)
{
    if (LoptRegionConstRequiresReg(LoptTupConstK(sym, same)))
        return -1;
    int best = -1;
    if (LoptHasNonIncUse(sym))
        best = depth;
    for (DepNode *node = (DepNode *)sym->field_3c; node; node = node->next) {
        if (LoptIsDependentInduc(node->sym, sym)) {
            int d = LoptDerivationDepth(node->sym, sym, depth + 1);
            if (d > best)
                best = d;
        }
    }
    return best;
}
