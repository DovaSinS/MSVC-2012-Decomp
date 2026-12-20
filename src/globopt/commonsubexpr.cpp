// Sharing a repeated expression: drop an instruction whose value is already available (globopt.obj).
// build: ltcg /Ob1
#include "cse_cprop.h"

extern __declspec(thread) tagGOPTLIST *tls_de44;    // the instructions still to be visited
extern __declspec(thread) tagBV *tls_de08;          // the expressions available here

// The optimiser's state, which starts 8 bytes into the thread's block.
struct GoptState {
    char field_0[0xde00];
    tagBV *available;
};
extern __declspec(thread) GoptState tls_8;

unsigned char FPMOperationIsAllowed(FPMOperation op);
unsigned char GoptIsSymAvail(tagSYM *sym);
int GoptCantCse(Tuple *t);
void GoptRemove(Tuple *t);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
int GoptDetermineCondition(tagBV *avail, tagSYM *cond);
Tuple *GoptRemoveRedundantCmp(Tuple *t, Tuple *use, Tuple *useSrc, tagBLOCK *blk, tagFUNC *func, int cond);

// Returning the tested kind, not 1, gives the original's `mov al, [..] / cmp al, 6` (see IsSymRef).
static __forceinline int IsIndirRef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (kind != 6)
        return 0;
    return kind;
}

// GoptIsSymAvail's body, which the last test has in line.
static __forceinline int IsAvail(tagSYM *sym)
{
    unsigned long bit = sym->number;
    if (sym->definition)
        return 0;
    return SbvTest(tls_de08, bit);
}

// @ 0x101565b0 open 91% frame: the original aligns its frame to 8 bytes (and esp, -8); then one dead load of tls_de44, registers and block order
Tuple *GoptCommonSubExpression(Tuple *t, tagBLOCK *blk, tagFUNC *func)
{
    if (t->type.BaseType() == 5 && !FPMOperationIsAllowed(FPMOperationCse))
        return t;

    if (t->opcode == OP_ASSIGN) {
        // a store of the value that the last store to the same place left there
        Tuple *src = t->src;
        if (!IsIndirRef(t->dst))
            return t;
        if (!IsSymRef(src))
            return t;
        tagSYM *sym = src->sym;
        if (!sym->value || !GoptIsSymAvail(sym))
            return t;
        tagHSHENTRY *value = sym->value;
        if (value->opcode != OP_STOREVALUE || Tuple::CmpLeafs(t->dst, value->target))
            return t;
        if (Tuple::QuerySideEffectHelper(t, 1))
            return t;
        // Never true: the destination is of kind 6, as tested above, and the mask has only the kinds 1 and 2. The original
        // has the test all the same.
        if ((t->type.BaseType() == 6 || t->type.BaseType() == 7) && ((1 << t->dst->kind) & 6) && t->dst->sym->storage == 3)
            return t;
        GoptRemove(t);
        return 0;
    }

    if (t->opcode == OP_CBRANCH || t->opcode == OP_CONDSET) {
        unsigned char cond = 1;
        if (t->opcode == OP_CONDSET && IsSymRef(t->dst)) {
            tagSYM *sym = t->dst->sym;
            if (sym->value && GoptIsSymAvail(sym)) {
                if (GoptCantCse(t))
                    return t;
                GoptRemove(t);
                return 0;
            }
        }
        if (!t->conditionSym)
            return t;
        GoptState *state = &tls_8;
        __assume(state != 0);
        switch (GoptDetermineCondition(state->available, t->conditionSym)) {
        case 1:
            break;
        case 2:
            cond = 0;
            break;
        default:
            return t;
        }
        if (t->opcode == OP_CONDSET) {
            Tuple *setter = t->src->sym->definition;
            return GoptRemoveRedundantCmp(setter, t, 0, blk, func, cond);
        }
        Tuple *useSrc;
        Tuple *use = Tuple::FindUse(t, &useSrc);
        return GoptRemoveRedundantCmp(t, use, useSrc, blk, func, cond);
    }

    Tuple *dst = t->dst;
    if (!dst || !IsSymRef(dst))
        return t;
    tagSYM *sym = dst->sym;
    if (!sym->value || !IsAvail(sym))
        return t;
    if (Tuple::QuerySideEffectHelper(t, 1) || t->dst->next)
        return t;
    if (t->cseState == 3) {
        t->flags |= 0x10;
        return t;
    }
    if (tls_de44)
        tls_de44 = GoptListRemove(tls_de44, t);
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
    return 0;
}
