// Collect parameter comparisons and the instruction costs of their successors.
struct tagFUNC;
struct tagBV;
struct tagBLOCK;
struct tagSYMBOL;
class Tuple;

#pragma pack(push, 1)
struct LabelInfo {
    char pad[0x37];
    Tuple *label;                              // 0x37
};
struct InlineStats {
    char pad[0xed];
    unsigned short stores;
    unsigned char calls;
};
struct tagPARAMCMP;
typedef tagPARAMCMP CMPARR[];
struct tagPARAMCMP {
    unsigned char condition;
    unsigned char constant : 1;
    unsigned char integral : 1;
    unsigned char backward : 1;
    unsigned char loop : 1;
    unsigned char field_1 : 4;
    unsigned char parameter;
    union { int value; unsigned char other; };
    int field_7;
    int field_b;
    unsigned short takenCost, otherCost;
    unsigned short takenCount, otherCount;
    CMPARR *taken, *fallthrough;
};
struct tagPARAMCMPLIST {
    tagPARAMCMPLIST *next;
    Tuple *label;
    char pad[8];
    tagPARAMCMPLIST *child;
    unsigned short field_14, childCount;
    tagPARAMCMP cmp;                           // 0x18
};
#pragma pack(pop)
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *root;
    char pad_10[8];
    Tuple *def;
    char pad_1c[0x1c];
    unsigned flags;                            // 0x38
};
struct Profile {
    int field_0, kind, id;
    char pad_c[8];
    unsigned char index;
    char pad_15;
    unsigned short flags;
    char pad_18[0xc];
    unsigned marks;
};
struct CaseRange {
    int field_0;
    CaseRange *next;
    char pad[8];
    unsigned low, high;
    Tuple *target;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    unsigned type;
    char pad_14[0x10];
    union { tagSYM *sym; LabelInfo *labelInfo; };
    union { tagBLOCK *block; Profile *profile; int value; };
    int field_2c;
    Tuple *src, *dst;
    int offset;
    union { Tuple *fallback; unsigned char cc; };
    CaseRange *cases;
    static int QueryCallSideEffect(Tuple *);
    static int GetParameterNumber(Tuple *, Tuple *);
    static int GetParameterNumberFromSym(Tuple *, tagSYM *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *FindDef(Tuple *, Tuple *, Tuple **);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *FindPrevInstr(Tuple *);
    static int HasFallThrough(Tuple *);

    __forceinline bool HasSym() const { return ((1u << kind) & 6) != 0; }
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad[0x14];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x80];
    tagBV *blocks;
    char pad_a8[0x10];
    int number;
    short field_bc;
    short depth;
};
struct InlineFunc {
    char pad[0x58];
    InlineStats *stats;
};
struct InlineState {
    InlineFunc *func;
    tagSYMBOL *symbol;
    tagBLOCK **entry;
};
struct State {
    char pad[0xdcc4];
    InlineState *inliner;
    char pad_dcc8[0xead8 - 0xdcc8];
    unsigned count;
    char pad_eadc[0xeb4c - 0xeadc];
    unsigned short branchCost;
    short field_eb4e;
    unsigned short selectCost;
    char pad_eb52[0x10734 - 0xeb52];
    int mode;
};
extern __declspec(thread) State tls_8;
extern const unsigned char TupCCInverse[];
struct tagFBVNEXTPOS { unsigned field_0, field_4; };
void FbvSetBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
tagBLOCK *FgFindBlock(int);
tagSYM *SSGetBESym(tagSYMBOL *);
char *getmem(unsigned, unsigned);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, int *);
CMPARR *InlNewParamCmpTable(tagPARAMCMPLIST *, unsigned short);

static __forceinline tagPARAMCMPLIST *NewComparison()
{
    return (tagPARAMCMPLIST *)getmem(8, sizeof(tagPARAMCMPLIST));
}

static __forceinline void CountStore(Tuple *t, Tuple *params)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (dst->kind != 6)
        return;
    if (!((1u << src->kind) & 0x180) && !((1u << src->kind) & 0x18) &&
        (!src->HasSym() || src->sym->kind != 5))
        return;
    Tuple *addr = dst->src;
    unsigned indexed = 0;
    if (addr && addr->HasSym() && addr->sym->def) {
        Tuple *def = addr->sym->def;
        if (def->opcode != 0x52c)
            return;
        addr = def->src;
        if (!((1u << addr->kind) & 0x1e) || addr->next->kind != 7)
            return;
        indexed = 1;
    }
    if (!addr || !((1u << addr->kind) & 0x1e) || addr->kind == 4)
        return;
    if (addr->sym->kind != 5)
        return;
    tagSYM *sym = addr->sym;
    if (tls_8.inliner->symbol && SSGetBESym(tls_8.inliner->symbol)->root == sym->root)
        return;
    if (Tuple::GetParameterNumber(params, addr) == 1)
        tls_8.inliner->func->stats->stores += (unsigned short)(indexed + 1);
}

// @ 0x10083ba0 open 85% partial: cold profile paths and comparison costs need verification
unsigned InlCollectBlockCmpInfo(tagFUNC *func, tagBLOCK *root, Tuple *params,
                               CMPARR **table, unsigned short *size, unsigned short *total, unsigned *effects)
{
    unsigned cost = 0;
    unsigned comparisons = 0;
    tagPARAMCMPLIST *list = 0;
    tagFBVNEXTPOS pos;
    FbvSetBit(root->blocks, root->number);
    tagBLOCK *block = 0;
    for (unsigned long bit = FbvNextEx(root->blocks, &pos); bit != -1UL; bit = FbvNextEx(0, &pos)) {
        if (!block) {
            block = FgFindBlock2(bit, root);
        } else {
            while (block && block->number < (int)bit)
                block = block->next;
            if (!block || block->number != (int)bit)
                block = FgFindBlock(bit);
        }
        if (block->flags & 1)
            continue;
        block->flags |= 1;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->opcode == 0x53d) {
                Tuple *left = t->src;
                tagSYM *sym = 0;
                int invert;
                bool swapped = false;
                Tuple *other = 0;
                if (left->HasSym() && InlParamBasedSrc(left, t, &sym, &invert)) {
                    other = t->src->next;
                } else {
                    left = t->src;
                    if (left->next->HasSym() && InlParamBasedSrc(left->next, t, &sym, &invert)) {
                        other = t->src;
                        swapped = true;
                    }
                }
                if (other && !(sym->root->flags & 1)) {
                    int literal = other->kind == 7;
                    if (literal || (other->HasSym() && other->sym->kind == 5 && !(other->sym->root->flags & 1))) {
                        int param = Tuple::GetParameterNumberFromSym(params, sym);
                        if (param != -1) {
                            Tuple *operand;
                            Tuple *use = Tuple::FindUse(t, &operand);
                            ++comparisons;
                            tagPARAMCMPLIST *entry = NewComparison();
                            entry->next = list;
                            list = entry;
                            tagPARAMCMP &cmp = entry->cmp;
                            cmp.parameter = (unsigned char)param;
                            cmp.integral = (t->type & 0x1f000) == 0x1000;
                            if (literal) {
                                cmp.value = other->value;
                                cmp.constant = 1;
                            } else {
                                cmp.other = (unsigned char)Tuple::GetParameterNumber(params, other);
                            }
                            if (use->kind == 0x10) {
                                cmp.condition = use->cc;
                                cmp.takenCost = cmp.otherCost = tls_8.selectCost;
                            } else {
                                cmp.condition = use->condition & 31;
                                entry->label = use->src->labelInfo->label;
                                if (tls_8.mode == 1) {
                                    Profile *p = use->profile;
                                    cmp.field_7 = p->id;
                                    cmp.field_b = p->index;
                                    p->flags |= 0x800;
                                }
                                tagBLOCK *target = entry->label->block;
                                if (target->number <= block->number) {
                                    cmp.backward = 1;
                                    cmp.takenCost = cmp.otherCost = tls_8.branchCost;
                                } else {
                                    if (block->depth) {
                                        cmp.loop = 1;
                                        if (block->depth > 1)
                                            cmp.backward = 1;
                                    }
                                    unsigned n = InlCollectBlockCmpInfo(func, use->next->block, params,
                                                    &cmp.fallthrough, &cmp.otherCount, total, effects);
                                    cost += n;
                                    cmp.otherCost = (unsigned short)(tls_8.branchCost + n);
                                    Tuple *prev = Tuple::FindPrevInstr(entry->label);
                                    if (prev && Tuple::HasFallThrough(prev)) {
                                        cmp.takenCost = 2;
                                    } else {
                                        n = InlCollectBlockCmpInfo(func, target, params, &cmp.taken,
                                                                   &cmp.takenCount, total, effects);
                                        cost += n;
                                        cmp.takenCost = (unsigned short)(tls_8.branchCost + n);
                                    }
                                }
                            }
                            if (!invert) {
                                unsigned short minCost = cmp.takenCost < cmp.otherCost ? cmp.takenCost : cmp.otherCost;
                                cmp.takenCost = cmp.otherCost = minCost;
                            }
                            if (swapped)
                                cmp.condition = TupCCInverse[cmp.condition];
                        }
                    }
                }
            } else if (t->opcode == 0x550) {
                Tuple *src = t->src;
                int offset = 0;
                Profile *profile = 0;
                if (tls_8.mode == 1) {
                    Tuple *p = t;
                    do {
                        p = Tuple::FindPrev(p, 0x14);
                    } while (p && (p->kind != 0x14 || p->opcode != 0x58f ||
                                   (p->profile->kind != 9 && p->profile->kind != 5)));
                    if (p) {
                        profile = p->profile;
                        if (profile->kind == 9 && (profile->marks & 1))
                            src = 0;
                    }
                }
                if (src && src->HasSym() && src->sym->kind == 3 && !src->sym->def) {
                    Tuple *operand;
                    Tuple *def = Tuple::FindDef(t, src, &operand);
                    if (def->src && def->src->kind == 5) {
                        offset = def->src->offset;
                        src = def->src->src;
                    }
                }
                if (src && src->HasSym() && src->sym->kind == 5) {
                    int param = Tuple::GetParameterNumber(params, src);
                    if (param != -1) {
                        unsigned casesCost = 0;
                        tagPARAMCMPLIST *head = 0, *last = 0;
                        for (CaseRange *range = t->cases; range; range = range->next) {
                            unsigned n = 0;
                            unsigned value = range->low;
                            int adjusted = (int)value - offset;
                            do {
                                tagPARAMCMPLIST *entry = NewComparison();
                                tagPARAMCMP &cmp = entry->cmp;
                                if (value == range->low) {
                                    n = InlCollectBlockCmpInfo(func, range->target->block, params, &cmp.taken,
                                                               &cmp.takenCount, total, effects);
                                    cost += n;
                                    casesCost += n;
                                }
                                cmp.constant = cmp.integral = 1;
                                cmp.takenCost = 0;
                                cmp.otherCost = (unsigned short)n;
                                cmp.condition = 1;
                                cmp.parameter = (unsigned char)param;
                                cmp.value = adjusted;
                                if (!last) {
                                    ++comparisons;
                                    entry->next = list;
                                    list = head = entry;
                                } else {
                                    last->childCount = 1;
                                    last->child = entry;
                                    ++*total;
                                }
                                last = entry;
                                ++adjusted;
                            } while (value++ < range->high);
                        }
                        unsigned fallback = 0;
                        if (t->fallback && last) {
                            fallback = InlCollectBlockCmpInfo(func, t->fallback->block, params, &last->cmp.fallthrough,
                                                              &last->cmp.otherCount, total, effects);
                            casesCost += fallback;
                            cost += fallback;
                        }
                        if (last)
                            last->cmp.takenCost = (unsigned short)(casesCost - fallback);
                        for (tagPARAMCMPLIST *p = head; p; p = p->child)
                            p->cmp.otherCost = (unsigned short)(casesCost - p->cmp.otherCost);
                        if (tls_8.mode == 1 && profile && head) {
                            head->cmp.field_b = -1;
                            head->cmp.field_7 = profile->id;
                            profile->marks |= 1;
                        }
                    }
                }
            } else {
                Tuple *dst = t->dst;
                if (dst && dst->HasSym() && dst->sym->kind == 5)
                    dst->sym->root->flags |= 1;
            }
            if (t->kind == 0xe && t->src->HasSym() && t->src->sym->kind == 5)
            {
                State *callState = &tls_8;
                __assume(callState != 0);
                ++callState->inliner->func->stats->calls;
            }
            if (!(t->flags & 1) || (t->kind == 0xf && t->next && t->next->kind == 0x11))
                continue;
            State *state = &tls_8;
            __assume(state != 0);
            ++state->count;
            ++cost;
            if (t->kind == 0x11 || t->kind == 0x13)
                continue;
            if (t->kind == 0xe) {
                if (Tuple::QueryCallSideEffect(t))
                    *effects = 1;
                continue;
            }
            if (*tls_8.inliner->entry != root)
                continue;
            if (cost >= 450) {
                *table = 0;
                *size = 0;
                tls_8.count = 9000;
                return 0;
            }
            if (t->opcode == 0x510)
                CountStore(t, params);
        }
    }
    *table = comparisons ? InlNewParamCmpTable(list, (unsigned short)comparisons) : 0;
    *total += (unsigned short)comparisons;
    *size = (unsigned short)comparisons;
    return cost;
}
