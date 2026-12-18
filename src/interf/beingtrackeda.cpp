// Tracking an operand that is already on the list: merge its reaching definitions (interf.obj).
#include "internal.h"

struct tagPAS;
struct DEFINFO {
    char pad_0[8];
    tagBV *field_8;
};
struct TrackingDefInfo {
    char pad_0[0xc];
    unsigned char kind;
    char pad_d[0x37];
    unsigned short intrinNum;      // +0x48
};
struct IntrinsicRecord {
    int attrs;
};
extern IntrinsicRecord Intrin_attrs[];
extern void *g_102e767c[];
extern __declspec(thread) tagBV *tls_5c8[];

tagBV *__fastcall BvAllocPbv(unsigned n);
tagBV *__fastcall SymReachingDefs(tagSYM *sym, tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvFreeList(tagBV *bv);
int __fastcall ItfCheckForMBarg(tagSYM *sym);
tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

// The intrinsic and multi-byte-argument tests have cold blocks in the original.  The shared free-and-return tail is
// reached from every branch; keeping it shared here only changes where the blocks stand.
// @ 0x100d07a0 open layout: the MBarg test and the first-recursion block are cold in the original
int __fastcall ProcessOprBeingTrackedAux(Tuple *t, tagBV *bv, DEFINFO *info, int flag, int *out)
{
    int result = 0;
    if (((*(unsigned char *)((char *)t + 0x1c)) & 0x80) != 0)
        return result;

    unsigned char kind = t->kind;
    if (kind == 5) {
        Tuple *dst = (Tuple *)((char *)t + 0x30);
        tagSYM *sym = (tagSYM *)((char *)dst + 0x30);
        if (ItfCheckForMBarg(sym) && info) {
            info->field_8 = (tagBV *)AddToPas((tagPAS *)info->field_8, sym, 8);
        }
        return result;
    }
    if (kind == 0)
        return result;
    if (kind > 2) {
        if (kind == 3)
            return ProcessOprBeingTrackedAux((Tuple *)((char *)t + 0x30), bv, info, flag, out);
        if (kind != 6 && kind != 0xa)
            return result;
        t = (Tuple *)((char *)t + 0x30);
        // fall through to the deref walk below
    } else {
        unsigned mask = (1u << kind) & 6;
        if (!mask)
            return result;
    }

    tagSYM *sym = t->sym;
    if (*(int *)((char *)sym + 0x18) != 0) {
        Tuple *inner = (Tuple *)((char *)sym + 0x18);
        unsigned op = *(unsigned *)((char *)inner + 8);
        if (op == 0x53d)
            return result;
        unsigned char ik = *(unsigned char *)((char *)inner + 0xc);
        if (ik == 0xe)
            return result;
        if (ik != 0x12)
            flag = (op >= 0x514 && op != 0x52c) ? flag : 0;
        for (Tuple *p = (Tuple *)((char *)inner + 0x30); p; p = (Tuple *)((char *)p + 4)) {
            if (ProcessOprBeingTrackedAux(p, bv, info, flag, out))
                return 1;
        }
        if (ik == 0x12)
            return ProcessOprBeingTrackedAux((Tuple *)((char *)inner + 0x30), bv, info, flag, out);
        return result;
    }

    sym = t->sym;
    if (!(((unsigned char *)sym)[9] & 8))
        return result;

    tagBV *defs = SymReachingDefs(sym, bv);
    if (info && !info->field_8) {
        info->field_8 = BvAllocPbv(9);
        ((unsigned char *)info->field_8)[4] = 9;
    }
    if (info)
        SbvOr(info->field_8, defs);
    if (defs) {
        SbvFreeList(defs);
        int bucket = (signed char)((unsigned char *)defs)[4];
        *(tagBV **)defs = tls_5c8[bucket];
        tls_5c8[bucket] = defs;
    }
    if (!flag && out)
        *out = result;
    return result;
}
