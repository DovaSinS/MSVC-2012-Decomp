// Avoiding lousy loads in loops, for the global-register pass.

enum tagMEMPOOL { tagMEMPOOL_9 = 9 };
struct tagBV;
struct tagLOOP;
struct tagFUNC;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

struct LoopBlock {
    LoopBlock *field_0;
    LoopBlock *field_4;
    char pad_8[0xc];
    LoopBlock *field_14;
    LoopBlock *field_18;
    char pad_1c[0x18];
    tagBV *field_34;
    char pad_38[0x10];
    unsigned char byte_4c;
};
struct LoopHead {
    LoopHead *field_0;
    LoopHead *field_4;
    LoopBlock *field_8;
    char pad_c[8];
    LoopHead *field_14;
    LoopHead *field_18;
    char pad_1c[0x30];
    unsigned char byte_4c;
};
struct TlsState {
    char pad_0[0xdf28];
    tagBV *field_df28;
};

// @ 0x1016b740 open other: the original allocates two bit vectors, walks the loop's blocks and children, ORs several fields, subtracts a TLS mask and recurses; this build has the same calls but different stack slots, register choices and block order
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, tagLOOP *loop)
{
    tagBV *first = BvAllocPbv(tagMEMPOOL_9);
    ((unsigned char *)first)[4] = 9;
    tagBV *second = BvAllocPbv(tagMEMPOOL_9);
    ((unsigned char *)second)[4] = 9;
    LoopHead *head = (LoopHead *)loop;
    if (!head) {
        SbvFree(first);
        SbvFree(second);
        return;
    }
    LoopBlock *walk = head->field_8;
    if (!walk) {
        if (head->byte_4c & 1) {
            SbvFreeList(first);
            SbvFreeList(second);
        }
    } else {
        for (LoopBlock *b = walk->field_14->field_4; b != walk->field_14; b = b->field_4) {
            SbvOr(first, b->field_34);
            SbvOr(second, b->field_34);
        }
        TlsState *tls = ((TlsState **)__readfsdword(0x2c))[tls_index];
        SbvMinus(second, first);
        SbvAnd(second, tls->field_df28);
        if (*(int *)second)
            SbvOr(first, walk->field_14->field_34);
        GrgAvoidLousyLoadsInLoops(func, (tagLOOP *)head->field_4);
    }
    SbvFree(first);
    SbvFree(second);
}
