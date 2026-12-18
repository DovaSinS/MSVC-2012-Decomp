// Propagating an operand that goes global: mark its reaching definitions (interf.obj).
#include "internal.h"

struct tagSYMBOL;

extern __declspec(thread) int tls_index;

struct SbvCursor {
    unsigned char field_0[0x10];
};
struct RegGlobalInfo {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    char pad[8];
};

extern __declspec(thread) RegGlobalInfo *tls_ec28;      // per-register global mark table
extern __declspec(thread) tagBV *tls_5c8[];             // BV free lists by size byte

unsigned __fastcall SbvNextEx(tagBV *bv, SbvCursor *pos);
tagBV *__fastcall SymReachingDefs(tagSYM *sym, tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
int __fastcall WpaSymIsUserRestrict(tagSYM *sym);
int __fastcall WpaSymCanBeRestrict(tagSYM *sym);
unsigned __fastcall SSGetIsWpaNoRestrict(tagSYMBOL *scope);
void __fastcall ItfMarkParamDeref(Tuple *t);

// The nested walk follows a kind-0x12 operand's src chain; both paths converge on the same return block in the
// original, which the profile leaves as one shared tail (another branch is a cold block).
// @ 0x100d0ba0 open regalloc: the original saves ebx/esi/edi together at entry; this build shrink-wraps esi/edi, and the kind-3 walk uses a shared tail that is placed differently
void __fastcall ProcessOprGoingGlobal(Tuple *t, tagBV *bv)
{
    if (((*(unsigned char *)((char *)t + 0x1c)) & 0x80) != 0)
        return;

    unsigned char kind = t->kind;
    if (kind == 0)
        return;
    if (kind > 2) {
        if (kind == 3) {
            Tuple *inner = (Tuple *)((char *)t->field_24 + 0x18);
            unsigned char ik = *(unsigned char *)((char *)inner + 0xc);
            if (ik == 0xe || *(unsigned *)((char *)inner + 8) == 0x53d)
                return;
            if (ik == 0x12)
                ProcessOprGoingGlobal((Tuple *)((char *)inner + 0x30), (tagBV *)t->field_28);
            else
                inner = (Tuple *)((char *)inner + 0x30);
            while (inner) {
                ProcessOprGoingGlobal(inner, bv);
                inner = (Tuple *)((char *)inner + 4);
            }
            return;
        }
        if (kind != 5)
            return;
        Tuple *dst = (Tuple *)((char *)t + 0x30);
        tagSYMBOL *sym = *(tagSYMBOL **)((char *)dst + 0xc);
        if (!SSGetIsWpaNoRestrict(*(tagSYMBOL **)((char *)sym + 4)))
            ItfMarkParamDeref(dst);
        return;
    }

    tagSYM *sym = t->sym;
    if (*(int *)((char *)sym + 0x18) != 0) {
        // A deref of a memory operand: walk to its scope symbol and recurse.
        Tuple *inner = (Tuple *)((char *)sym + 0x18);
        unsigned ik = *(unsigned char *)((char *)inner + 0xc);
        if (ik == 0xe || *(unsigned *)((char *)inner + 8) == 0x53d)
            return;
        if (ik == 0x12) {
            ProcessOprGoingGlobal((Tuple *)((char *)inner + 0x30), bv);
        } else {
            inner = (Tuple *)((char *)inner + 0x30);
            while (inner) {
                ProcessOprGoingGlobal(inner, bv);
                inner = (Tuple *)((char *)inner + 4);
            }
        }
        return;
    }

    sym = t->sym;
    if (!(((unsigned char *)sym)[9] & 8))
        return;

    tagBV *defs = SymReachingDefs(sym, bv);
    SbvCursor pos;
    for (unsigned r = SbvNextEx(defs, &pos); r != (unsigned)-1; r = SbvNextEx(0, &pos))
        tls_ec28[r].field_14 = 1;

    bool keep = WpaSymIsUserRestrict(sym) != 0 || WpaSymCanBeRestrict(sym) != 0;
    if (!keep && defs) {
        SbvFreeList(defs);
        int bucket = (signed char)((unsigned char *)defs)[4];
        *(tagBV **)defs = tls_5c8[bucket];
        tls_5c8[bucket] = defs;
    }
}
