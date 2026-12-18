// build: ltcg /Ob1
#include "ssa.h"

struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

int PpSsaWLItemIsInList(tagPPSSAWORKLIST *list, Tuple *item);

// A duplicate succeeds even when the work list is full.
int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *list, Tuple *item);

int PpSsaWLAllVisited(tagPPSSAWORKLIST *list);

struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

namespace PpSsaFoldMemOpEqNS {

bool IsLoad(Tuple *);
bool IsMemory(Tuple *);

// @ 0x10185ab0 open regalloc: the original calls MscIsTupCopy without an edx setup (dead second argument), while the build materialises 0 in edx; the profile also places the copy branch after the false return
bool IsLoad(Tuple *t)
{
    if (MscIsTupCopy(t, 0)) {
        if (t->dst->kind == 1) {
            unsigned char k = t->src->kind;
            if (k == 6 || k == 2)
                return true;
        }
    }
    unsigned op = t->opcode;
    if (op == 0x13b || op == 0x162 || op == 0x160 || op == 0x15d ||
        op == 0x15b || op == 0x153 || op == 0x158) {
        if (t->dst->kind == 1 && t->dst->reg && t->dst->reg->kind == 1 && IsMemory(t->src))
            return true;
    }
    return false;
}

// Only fold a single-use load of the store destination.
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand);

bool IsMemory(Tuple *operand);

bool MatchPattern1(Tuple *op, Tuple *store, Tuple *&result);

bool MatchPattern3(Tuple *op, Tuple *store);

}
