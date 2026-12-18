// Propagate the maximum stack alignment over the symbols of a function (stack.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;

struct AlignState {
    char pad_0[0x10];
    void *first;                                // +0x10
};
extern __declspec(thread) AlignState *tls_1152c;

struct AlignSym {
    int bits;                                   // +0
    int field_4;                                // +4
    unsigned char byte_8;                       // +8
    char pad_9[2];
    unsigned char byte_b;                       // +0xb
    AlignSym *field_c;                          // +0xc
    char pad_10[0x30 - 0x10];
    unsigned char byte_30;                      // +0x30
    char pad_31[0x64 - 0x31];
};

struct AlignList {
    void *next;                                 // +0
    void *innerEnd;                             // +4
    char pad_8[0xc - 8];
    AlignSym inner;                             // +0xc
};

struct AlignFunc {
    char pad_0[0x4c];
    int field_4c;                               // +0x4c
    char pad_50[0xc];
    unsigned char byte_5c;                      // +0x5c
};

extern TupleType g_103f3398;
extern TupleType g_103f339c;
extern TupleType g_103f33a0;

static __forceinline int BumpAlign(int align, AlignSym *s)
{
    unsigned __int64 r = (unsigned __int64)1 << (s->byte_30 - 1);
    return align < (int)r ? (int)r : align;
}

// @ 0x10092af0 open regalloc: the original keeps align in esi and the three type constants in esi/eax/edi with a 0x18-byte frame; this compiler uses edi for align, compares the constants in memory and has a 0x14-byte frame. Its rare final block is also moved to the cold area. No /O or ltcg setting changes this.
void __fastcall StkSetStackAlignment(tagFUNC *func)
{
    AlignFunc *f = (AlignFunc *)func;
    int align = 16;
    int max = f->field_4c;
    if (max <= 16) {
        max = 16;
        f->field_4c = 16;
    }
    AlignState *state = tls_1152c;
    for (AlignList *o = state ? (AlignList *)state->first : 0; o; o = (AlignList *)o->next) {
        for (AlignSym *s = &o->inner; (char *)s < (char *)o->innerEnd;
             s = (AlignSym *)((char *)s + 0x64)) {
            unsigned char kind = s->byte_8;
            if (kind == 0x10 || s->field_c != s)
                continue;
            if (kind == 3) {
                if (s->byte_b & 0x10) {
                    align = BumpAlign(align, s);
                } else if (s->field_c->field_4 == 0) {
                    unsigned bits = (unsigned)s->bits;
                    if (bits == g_103f3398.bits || bits == g_103f339c.bits || bits == g_103f33a0.bits) {
                        if ((bits & 0xfff) <= 0x10 && (s->byte_b & 4))
                            align = BumpAlign(align, s);
                    } else {
                        unsigned base = (bits >> 12) & 0x1f;
                        if ((base == 0xc || base == 0xd || base == 0xe) && (bits & 0xfff) <= 0x10)
                            align = BumpAlign(align, s);
                    }
                }
            } else if (kind == 4 || kind == 5 || kind == 6) {
                align = BumpAlign(align, s);
            }
        }
    }
    if (max < align) {
        f->byte_5c |= 1;
        f->field_4c = align;
    }
}
