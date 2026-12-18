// Vectoriser: simplify the conditional at the body of a vectorisable loop.
// The tuple record behind field_3c is overlaid here so its offsets keep names.
#include "vect.h"
#include "vnf.h"

extern "C" {
    Tuple *__fastcall FindNextInstr(Tuple *t);
    int __fastcall FgInArcCount(Tuple *t);
    Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    void *__fastcall getmem(int bytes);
    bool __fastcall VNF_CopyDebugTagsAndRegion(Tuple *dst, Tuple *src);
    void __fastcall RemoveBranch(Tuple *t);
    Tuple *__fastcall tup_Copy(Tuple *t, int pool);
    Tuple *__fastcall tup_MakeBinary(unsigned long op, Tuple *a, Tuple *b, void *insert, Tuple *c);
    Tuple *__fastcall tup_ChangeLeafType(Tuple *t, unsigned int typeBits);
    Tuple *__fastcall tup_MakeIntConst(unsigned int typeBits, __int64 value);
    Tuple *__fastcall tup_MakeTmpBinary(unsigned long op, Tuple *a, Tuple *b, void *insert, Tuple *c);
    Tuple *__fastcall tup_MakeTmpCompare(unsigned long op, Tuple *a, Tuple *b, void *insert, Tuple *c);
    Tuple *__fastcall tup_MakeBranch(unsigned long op, unsigned char cond, Tuple *a, Tuple *b, void *insert, Tuple *c);
    Tuple *__fastcall tup_MakeTmpVar(Tuple *t, void *arg);
    Tuple *__fastcall tup_ReplaceSrc(Tuple *where, Tuple *src);
    int __fastcall tup_CmpLeafs(Tuple *a, Tuple *b);
    void __fastcall tup_Unlink(Tuple *t);
}

extern __declspec(thread) int tls_10734;

#pragma pack(1)
struct Vt {
    int field_0;
    int field_4;
    int field_8;
    unsigned char field_c, field_d, field_e, field_f;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    int field_5c;
};
#pragma pack()

static inline Vt *V(void *p) { return (Vt *)p; }
static inline Vt *P(int p) { return (Vt *)(unsigned long)p; }
static inline void *ins(Tuple *a, Tuple *b) { (void)a; (void)b; return 0; }

// @ 0x101afdf0 open other: the rebuilt branch/compare chain uses a different frame and register assignment than the profiled original
void __fastcall VECT_SimplifyLoopBodyIf(tagFUNC *func, Tuple *arg, Tuple *second, Tuple *fourth)
{
    (void)func; (void)second; (void)getmem;
    Vt *a = V(arg);
    VectInfo *vi = (VectInfo *)a->field_3c;

    Tuple *start = FindNextInstr(vi->stride);
    if (!start)
        return;

    Vt *cond = P(P(P(V(start)->field_2c)->field_20)->field_18);
    if (cond->field_c != 0x11)
        return;

    Vt *inner = P(cond->field_3c);
    if (!inner) {
        unsigned op = (unsigned)cond->field_8;
        if (op == 0x54d || (op > 0x5bb && op < 0x71d &&
                            op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af))
            return;
    }
    if ((cond->field_d & 8) != 0)
        return;

    if (((unsigned char *)vi)[0x39] != 5)
        return;

    Vt *leaf = P(inner->field_30);
    if ((leaf->field_d & 1) == 0)
        return;
    if (leaf->field_24 == 0 || leaf->field_18 == 0)
        return;
    Vt *via = P(leaf->field_18);
    if (via->field_24 == 0 || via->field_18 == 0)
        return;
    if (P(via->field_18)->field_c != 0x1f)
        return;
    if (via->field_18 != via->field_18)
        return;

    if ((cond->field_f & 0x1f) != 6)
        return;

    Vt *lhs = P(((Vt *)vi)->field_28);
    Vt *rhs = P(P(P(lhs->field_20)->field_24)->field_38);
    if (rhs && rhs->field_20 != leaf->field_20)
        return;
    if (tup_CmpLeafs((Tuple *)((Vt *)vi)->field_14, (Tuple *)leaf->field_4) != 0)
        return;

    Vt *pred = P(P(P(cond->field_30)->field_34)->field_38);
    if (FgInArcCount((Tuple *)pred->field_28) > 2)
        return;
    if (FindNextLabelOrInstr((Tuple *)pred))
        return;

    Vt *probe = V(fourth);
    if ((probe->field_d & 1) == 0)
        return;
    if (*(unsigned char *)probe->field_34 == 3)
        return;
    if (probe->field_c != 2)
        return;

    Vt *hdr = P(arg->field_3c);
    Tuple *copy = tup_Copy((Tuple *)hdr->field_8, 0);
    Tuple *nb = tup_MakeBinary(0x52d, copy, (Tuple *)hdr->field_8, ins(0, 0), (Tuple *)hdr->field_34);
    hdr->field_8 = (unsigned long)nb;

    unsigned int ty = (unsigned short)P(P(V(fourth)->field_18)->field_18)->field_20 & 0xfff;
    Tuple *l1 = tup_ChangeLeafType(tup_Copy((Tuple *)hdr->field_18, 0), ty);
    Tuple *l2 = tup_ChangeLeafType(tup_Copy((Tuple *)hdr->field_10, 0), ty);
    Tuple *zero = tup_MakeIntConst(0, 0);
    Tuple *sum = tup_MakeTmpBinary(0x52e, zero, l2, ins(0, 0), 0);
    Tuple *cmp = tup_MakeTmpCompare(0x53d, sum, l1, ins(0, 0), (Tuple *)hdr->field_24);
    VNF_CopyDebugTagsAndRegion(cmp, arg);

    Tuple *branch = tup_MakeBranch(0x546, 3, cmp, cmp->dst, ins(0, 0), (Tuple *)V(fourth)->field_2c);
    Vt *use = P(V(branch)->field_30);
    *(int *)((char *)use + 0x1c) |= 0x4000;
    VNF_CopyDebugTagsAndRegion(branch, arg);

    if (tls_10734 == 2)
        return;

    RemoveBranch((Tuple *)cond);
    tup_Unlink((Tuple *)inner);

    Tuple *tmp = tup_MakeTmpVar((Tuple *)hdr->field_20, 0);
    Vt *list = V(arg);
    Vt *end = P(list->field_24);
    Vt *b = end;
    while (b != end) {
        Vt *li = P(b->field_18);
        if (li->field_20 == b->field_38)
            break;
        if ((li->field_d & 1) != 0) {
            if (li->field_30 && P(li->field_30)->field_24 != 0) {
                if (tup_CmpLeafs((Tuple *)P(li->field_30)->field_4, tmp) != 0) {
                    Tuple *rr = tup_ReplaceSrc((Tuple *)li, tmp);
                    tup_ChangeLeafType(rr, 0);
                } else {
                    Vt *cur = b;
                    while (cur && cur != P(b->field_38))
                        cur = P(cur->field_4);
                }
            }
        } else {
            b = P(b->field_4);
        }
        b = P(b->field_4);
    }

    a->field_20 = (unsigned long)tup_Copy((Tuple *)hdr->field_8, 0);
    a->field_34 = (unsigned long)tup_Copy((Tuple *)hdr->field_8, 0);
}
