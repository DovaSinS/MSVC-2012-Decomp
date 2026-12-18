// Remove enter-loads that are only used by floating point constants (globregs.obj).
struct tagBV;
struct Tup;
struct tagBLOCK;
struct tagFUNC;
struct tagSYM;

enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvUnionMinus(tagBV *dst, tagBV *a, tagBV *b, tagBV *c);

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
    Tup *field_1c;
    Tup *field_20;
    void *field_24;
    Tup *field_28;
    void *field_2c;                             // 0x2c
    Tup *src;                                   // 0x30
    Tup *dst;                                   // 0x34
    tagBV *field_38;                            // 0x38
    int field_b8;                               // 0xb8
    tagBV *field_3c;                            // 0x3c
    tagBV *field_48;                            // 0x48
    tagBV *field_4c;                            // 0x4c
    tagBV *field_58;                            // 0x58
};

struct BlockList {
    Tup *first;                                 // 0
    Tup *end;                                   // 4
};

struct tagFUNC {
    char pad_0[8];
    BlockList *blocks;                          // 8
    char pad_c[0x2c];
    tagBV *field_34;                            // 0x34
    tagBV *field_38;                            // 0x38
    tagBV *field_3c;                            // 0x3c
    tagBV *field_48;                            // 0x48
    tagBV *field_4c;                            // 0x4c
    tagBV *field_58;                            // 0x58
    char pad_5c[0x5c];
    int field_b8;                               // 0xb8
};

struct ThreadState2c {
    char pad_0[0xdf2c];
    tagBV *field_df2c;                          // 0xdf2c
};
extern __declspec(thread) ThreadState2c tls_2c;

// @ 0x101c37f0 open regalloc: both passes over the block list follow the original, but the original keeps the accumulator in ebx and the block in edi; ours chooses other registers and a different frame
void __fastcall GrgAvoidFpEnterloads(tagFUNC *fn)
{
    if (tls_2c.field_df2c && *(int *)tls_2c.field_df2c) {
        tagBV *acc = BvAllocPbv(MEMPOOL_9);
        acc->field_4 = 9;
        Tup *block = fn->blocks->first;
        while (block) {
            if ((int)fn->field_b8 != -1 && (int)block->field_b8 != -1 && fn->field_b8 > block->field_b8) {
                SbvCopy(acc, fn->field_38);
                SbvAnd(acc, tls_2c.field_df2c);
            } else {
                SbvAnd(acc, fn->field_3c);
                SbvAnd(acc, tls_2c.field_df2c);
            }
            block = block->next;
        }
        SbvCopy(fn->field_38, acc);
        SbvOr(fn->field_34, acc);
        SbvFree(acc);
    }

    if (fn->field_3c) {
        tagBV *acc2 = BvAllocPbv(MEMPOOL_9);
        acc2->field_4 = 9;
        Tup *block = fn->blocks->first->next;
        while (block) {
            if ((int)fn->field_b8 != -1 && (int)block->field_b8 != -1 && fn->field_b8 < block->field_b8) {
                SbvCopy(acc2, fn->field_4c);
                SbvAnd(acc2, tls_2c.field_df2c);
            } else {
                SbvAnd(acc2, fn->field_48);
                SbvAnd(acc2, tls_2c.field_df2c);
            }
            block = block->next;
        }
        SbvCopy(fn->field_4c, acc2);
        SbvUnionMinus(acc2, fn->field_48, fn->field_34, fn->field_38);
        SbvCopy(tls_2c.field_df2c, acc2);
        SbvMinus(acc2, fn->field_38);
        SbvMinus(acc2, fn->field_48);
        SbvOr(acc2, fn->field_34);
        tagBV *tmp = BvAllocPbv(MEMPOOL_9);
        tmp->field_4 = 9;
        fn->field_58 = tmp;
        SbvCopy(tmp, acc2);
        SbvFree(acc2);
    }
}
