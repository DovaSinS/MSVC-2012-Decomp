// Generation of the trip count for a vectorised loop.
#include "vect.h"
#include "vnf.h"

extern __declspec(thread) int tls_1073c;

struct tagSYMBOL;
typedef void (__fastcall *InsCB)(Tuple *, Tuple *);

Tuple *__fastcall sub_100ae7a0(TupleType, __int64);                       // Tuple::MakeIntConst
bool  __fastcall sub_100cce90(const TupleType &, const TupleType &);      // TupleType::EquivType
Tuple *__fastcall sub_100bf6e0(unsigned long, TupleType, Tuple *, Tuple *, InsCB, Tuple *); // MakeTmpBinary
Tuple *__fastcall sub_100cec10(TupleType);                                // Tuple::MakeTmpVar
Tuple *__fastcall sub_10163030(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, unsigned char, InsCB, Tuple *); // MakeTmpQuestion
Tuple *__fastcall sub_10163110(unsigned long, TupleType, Tuple *, Tuple *, InsCB, Tuple *); // MakeTmpCompare
int   __fastcall sub_10045050(Tuple *);                                   // QuesNoJumpsNeeded
tagSYMBOL *__fastcall sub_101231f0();                                     // newlabel
Tuple *__fastcall sub_10113930(tagSYMBOL *);                              // Tuple::MakeLabel
Tuple *__fastcall sub_10111740(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, InsCB, Tuple *); // MakeBranch
Tuple *__fastcall sub_100c0170(unsigned long, TupleType, Tuple *, InsCB, Tuple *); // MakeTmpUnary
Tuple *__fastcall sub_100da710(Tuple *);                                  // Tuple::UseLeaf
Tuple *__fastcall sub_10146cd0(Tuple *, TupleType);                       // ChangeLeafType
void  __fastcall sub_10111510(Tuple *, Tuple *);                          // Tuple::InsertBefore
char *__fastcall sub_10128440(unsigned, unsigned);                        // getmem
Tuple *__fastcall sub_10093630(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsCB, Tuple *); // MakeBinary

// @ 0x101a6f10 open regalloc: the original's 826-byte body keeps ebx/esi/edi differently across the calls; the first difference is in the prologue at +6.
Tuple *__fastcall VNF_GenerateTripCount(Tuple *p1, Tuple *p2, Tuple *a3, __int64 v4, TupleType t5, bool b6, bool b7, Tuple *tail)
{
    TupleType type = t5;
    Tuple *zero = sub_100ae7a0(type, 0);
    Tuple *limit = sub_100ae7a0(type, v4);

    if (!sub_100cce90(*(const TupleType *)&p2->type, type)) {
        Tuple *leaf = sub_100da710(p2);
        *(int *)((char *)leaf + 0x1c) &= 0xffffffbf;
        p2 = sub_10146cd0(leaf, type);
    }
    if (!sub_100cce90(*(const TupleType *)&p1->type, type)) {
        Tuple *leaf = sub_100da710(p1);
        *(int *)((char *)leaf + 0x1c) &= 0xffffffbf;
        p1 = sub_10146cd0(leaf, type);
    }

    Tuple *diff = sub_100bf6e0(0x52d, type, p1, p2, sub_10111510, tail);
    Tuple *count = sub_100bf6e0(0x52c, type, diff->dst, limit, sub_10111510, tail);
    Tuple *result = count->dst;

    if (!b6)
        result = sub_100bf6e0(0x52c, type, result, zero, sub_10111510, tail)->dst;
    if (!b7)
        return sub_100bf6e0(0x534, type, result, limit, sub_10111510, tail)->dst;

    Tuple *var = sub_100cec10(type);
    Tuple *cmp = sub_10163110(0x53d, type, result, limit, sub_10111510, tail);
    Tuple *ques = sub_10163030(0x546, type, cmp, var, limit, 3, sub_10111510, tail);
    if (!sub_10045050(ques))
        return ques;

    Tuple *l1 = sub_10113930(sub_101231f0());
    Tuple *l2 = sub_10113930(sub_101231f0());
    Tuple *v = sub_100cec10(type);
    sub_10111740(0x546, 3, l1, v->dst, v, sub_10111510, tail);
    sub_100c0170(0x510, type, v, sub_10111510, tail);
    sub_10111740(0x547, 0, l2, v->dst, v, sub_10111510, tail);
    sub_10111510(l1, tail);
    sub_100c0170(0x510, type, v, sub_10111510, tail);
    sub_10111510(l2, tail);
    sub_10111510(ques, tail);
    sub_100c0170(0x510, type, v, sub_10111510, tail);
    if (tls_1073c == 2) {
        char *m = sub_10128440(0x50, 0);
        *(void **)m = *(void **)l1;
    }
    return v;
}
