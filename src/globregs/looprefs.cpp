// Symbols referred to by a loop, collected into a bit vector per loop (globregs.obj).
struct tagBV;
struct tagLOOP;

enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetAll(tagBV *bv, unsigned long n);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
int __fastcall LoopSharesExits(tagLOOP *loop);
int __fastcall LoopTailsBadFlow(tagLOOP *loop);

struct tagBV {
    int field_0;
    unsigned char field_4;
    char pad_5[0x2b];
};

struct Tup {
    void *vtable;                               // 0
    Tup *next;                                  // 4
    int opcode;                                 // 8
    unsigned char kind;                         // 0xc
    unsigned char flags;                        // 0xd
    char pad_e[0xe];
    Tup *field_1c;                              // 0x1c
    Tup *field_20;                              // 0x20
    void *field_24;                             // 0x24
    Tup *field_28;                              // 0x28
    void *field_2c;                             // 0x2c
    Tup *src;                                   // 0x30
    Tup *dst;                                   // 0x34
    void *field_38;                             // 0x38
    char pad_3c[0xc];
    tagBV *field_48;                            // 0x48
};

struct LoopTail {
    Tup *block;                                 // 0
    LoopTail *next;                             // 4
};

struct LoopRegs {
    char pad_0[0x1c];
    Tup *first;                                 // 0x1c
    Tup *end;                                   // 0x20
    char pad_24[0x24];
    tagBV *field_48;                            // 0x48
};

struct tagLOOP {
    tagLOOP *next;                              // 0
    tagLOOP *inner;                             // 4
    char pad_8[0xc];
    LoopRegs *regs;                             // 0x14
    void *field_18;
    LoopTail *tails;                            // 0x24
    char pad_28[0xc];
    tagBV *field_38;                            // 0x38
    char pad_3c[0x10];
    unsigned char byte_4c;                      // 0x4c
};

// @ 0x1016ae80 open regalloc: the statements and calls follow the original, but the original keeps the loop in esi and a bit vector in ebx; ours chooses different callee-saved registers and an extra stack local
void __fastcall InitLoopRefdSyms(tagLOOP *loop, unsigned long bvnum)
{
    tagBV *common = BvAllocPbv(MEMPOOL_9);
    common->field_4 = 9;
    while (loop) {
        tagBV *bv = BvAllocPbv(MEMPOOL_9);
        bv->field_4 = 9;
        loop->field_38 = bv;
        SbvSetAll(bv, bvnum);
        if (!(loop->byte_4c & 1) && !LoopSharesExits(loop) && !LoopTailsBadFlow(loop)) {
            SbvCopy(common, loop->regs->field_48);
            for (LoopTail *tail = loop->tails; tail; tail = tail->next)
                SbvAnd(common, tail->block->field_48);
            SbvMinus(bv, common);
        }
        for (Tup *it = loop->regs->first; it != loop->regs->end; it = it->next) {
            if (it->flags & 1) {
                Tup *dst = it->dst;
                if (dst && dst->kind == 6 && dst->opcode == 0x4fe) {
                    Tup *reg = dst->src->field_28;
                    if (reg && reg->field_24 && ((Tup *)reg->field_24)->kind == 2) {
                        Tup *ref = (Tup *)((Tup *)reg->field_24)->field_38;
                        if (ref && ref->next)
                            SbvAnd(common, (tagBV *)ref->next->field_48);
                    }
                }
            }
        }
        InitLoopRefdSyms(loop->inner, bvnum);
        loop = loop->next;
    }
    SbvFree(common);
}
