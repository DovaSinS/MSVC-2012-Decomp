// Lowering: the extra register masks passed to calls with packed float operands.
#include "tuple.h"

enum tagMEMPOOL;
extern int RegAttrib[];
extern unsigned __fastcall MapOpcode(unsigned op);
extern int g_103fa7e4;

struct BvRange {
    unsigned base;
    unsigned mask[2];
    BvRange *next;
};
struct tagBV {
    BvRange *ranges;
    unsigned char field_4;
    unsigned char pad[3];
    unsigned words[1];
};
struct tagSBVNEXTPOS { char data[12]; };
struct TlsRegs { char pad[0x113f4]; void *reg_base; };
extern __declspec(thread) TlsRegs tls_0;
extern int tls_index;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned bit);
int __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvAnd(tagBV *dst, tagSYM *sym);
void __fastcall SbvMinus(tagBV *dst, tagSYM *sym);
int __fastcall FindDstRegInterf(Tuple *t, void *reg);
Tuple *__fastcall MakeRegSet(Tuple *t);
void __fastcall AppendDst(Tuple *t, Tuple *d);

// @ 0x1019bcb0 open regalloc: the original holds the bit vector in esi and the loop counter in edi; this build has them the other way round and emits the loop counter before the allocation call
void __fastcall LoAddCallXMMXHRegs(Tuple *t)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)1);
    bv->field_4 = 1;
    unsigned off = 0x4b00;
    for (int i = 0xc0; i <= 0xcf; ++i, off += 0x64) {
        if ((RegAttrib[i] & 3) == 1) {
            void *reg = (char *)tls_0.reg_base + off;
            if (!FindDstRegInterf(t, reg))
                SbvSetBit(bv, i);
        }
    }
    if (bv->ranges) {
        Tuple *set = MakeRegSet(t);
        AppendDst(t, set);
    } else {
        SbvFree(bv);
    }
}

// @ 0x10142750 open schedule: the original walks the two bit vectors and the destination list in one interleaved loop with the allocations in the cold area; this build keeps the three walks separate
void __fastcall LoUseYMMXHRegsInCall(Tuple *t)
{
    tagBV *available = BvAllocPbv((tagMEMPOOL)8);
    available->field_4 = 8;
    tagBV *used = BvAllocPbv((tagMEMPOOL)8);
    used->field_4 = 8;

    for (unsigned i = 0x76; i <= 0x7f; ++i) {
        unsigned group = i & ~0x3f;
        unsigned slot = i & 0x3f;
        BvRange *r = available->ranges;
        while (r && r->base < group)
            r = r->next;
        if (r && r->base == group) {
            r->mask[0] |= (unsigned long long)1 << slot;
            r->mask[1] |= ((unsigned long long)1 << slot) >> 32;
            BvRange *u = used->ranges;
            while (u && u->base < group)
                u = u->next;
            if (u && u->base == group) {
                u->mask[0] |= (unsigned long long)1 << slot;
                u->mask[1] |= ((unsigned long long)1 << slot) >> 32;
            }
        }
    }

    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == 0xa) {
            SbvAnd(available, d->sym);
            SbvMinus(used, d->sym);
        }
    }

    tagSBVNEXTPOS pos;
    for (int pass = 0; pass < 2; ++pass) {
        tagBV *v = pass ? used : available;
        tagSBVNEXTPOS here;
        int bit = SbvNextEx(v, &here);
        while (bit != -1) {
            char *thread = *(char **)((char *)&tls_0 + 0x113ec);
            TupleType ty;
            ty.bits = g_103fa7e4;
            unsigned reg = (unsigned)(*(unsigned *)(thread + (bit + 0x10) * 0x64));
            Tuple *r = new Tuple;
            r->vtable = (void *)0;
            r->kind = 1;
            r->opcode = (int)MapOpcode(0x4fb);
            r->type = ty;
            r->sym = (tagSYM *)reg;
            r->field_28 = (int)reg;
            AppendDst(t, r);
            bit = SbvNextEx(v, &pos);
        }
    }
    SbvFree(available);
    SbvFree(used);
}
