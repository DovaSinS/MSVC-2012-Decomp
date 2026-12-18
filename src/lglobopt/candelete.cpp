// Deciding whether a tuple may be deleted after global optimisation.
#include "tuple.h"

struct SrcInfo { char pad_0[8]; unsigned char byte8; char pad_9[0x20 - 9]; int reg; };
struct DUEntryBits { int field_0; int count; char pad_8[4]; };
struct DUHeadBits { char pad_0[8]; DUEntryBits *entries; };

extern const unsigned long RegAttrib[];                 // ?RegAttrib@@3QBKB
extern int NoCodeGenPass;
extern __declspec(thread) int tls_index;
extern __declspec(thread) DUHeadBits tls_ed04_bits;
extern void *__tls_array;

// @ 0x1007c0f0 open other: the original's rare branches (the NoCodeGenPass case, the sym-set test and the kind-2 subtest) sit in the cold area; this source follows the same checks in one pass
int __fastcall LgoCanDeleteTup(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    unsigned char kind = t->kind;
    unsigned one = 1;
    if (((one << kind) & 6) != 0) {
        if (kind != 1)
            return 0;
        if (!dst->field_28)
            return 0;
        SrcInfo *info = (SrcInfo *)dst->field_28;
        if (info->byte8 != kind || (RegAttrib[info->reg] & 4))
            return 0;
        unsigned idx = (unsigned)dst->field_14 >> 2;
        if (!idx || (dst->field_24 & 0x2100))
            return 0;
        void *base = *(void **)((char *)__tls_array + (unsigned)tls_index * 4);
        void *pogo = *(void **)((char *)base + 0xdccc);
        if (dst->field_28 == (int)*((void **)pogo + 0x1f) ||
            dst->field_28 == (int)*((void **)pogo + 0x1e) ||
            dst->field_28 == (int)*((void **)pogo + 0x20) ||
            dst->field_28 == (int)*((void **)pogo + 0x21))
            return 0;
        base = *(void **)base;
        unsigned char *p = *(unsigned char **)((char *)base + 0xed04);
        if (!((DUEntryBits *)(p + idx * 0xc))->count)
            return 1;
    } else if (((one << kind) & 0x60) == 0) {
        return 0;
    }
    if (kind == 2) {
        Tuple *src = t->src;
        if (src && src->field_28 && !*(unsigned *)((char *)src->field_28 + 0x10))
            return 1;
    }
    return 0;
}
