// Vectoriser: scalar invariance in user variables.
#include "vect.h"
#include "flowblocks.h"

struct VectBlock { char pad[0xac]; Tuple *field_ac; };
static Tuple *&Info20(VectInfo *info) { return *(Tuple **)((char *)info + 0x20); }
static Tuple *&At24(Tuple *t) { return *(Tuple **)((char *)t + 0x24); }

// The mask of tuple kinds that take the fast path.
static bool InMask(unsigned kind, unsigned mask) { return ((1u << kind) & mask) != 0; }

// @ 0x10174dc0 open layout: rare blocks were moved to the cold area; the build's block order also differs
bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *other)
{
    VectInfo *info = (VectInfo *)other->field_3c;
    if (t == Info20(info))
        return false;
    const unsigned char kind = t->kind;
    const unsigned int mask = 1u << kind;
    if (!InMask(kind, 6) || !InMask(kind, 6) || At24(t)->prev != 0)
        return false;
    Tuple *p = t->prev;
    if (!p || !p->prev)
        return false;
    Tuple *q = p->prev;
    if (q->kind == 0x1f) {
        Tuple *chain = q->prev;
        if (chain) {
            VectInfo *scope = (VectInfo *)chain->field_3c;
            if (scope && Info20(scope) == q && Info20(info) != q)
                return false;
        }
        return false;
    }
    if (kind != 2)
        return false;
    if (*(unsigned char *)((char *)At24(t) + 8) == 3)
        return false;
    Tuple *src = t->prev;
    if (!src)
        return false;
    Tuple *prev = src->prev;
    if (!prev)
        return false;
    if (prev->kind == 0x17)
        return true;
    tagBLOCK *block = Tuple::FindBlock(prev);
    return ((VectBlock *)block)->field_ac != other;
}
