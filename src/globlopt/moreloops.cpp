// Assorted loop-optimisation helpers.
#include "globopt.h"

struct tagBV;
struct tagSBVNEXTPOS { char pad[12]; };

struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;                           // 0x14
    char pad_18[0x1c - 0x18];
    tagBLOCK *field_1c;                         // 0x1c
    char pad_20[0x3c - 0x20];
    void *field_3c;                             // 0x3c
};

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned key);
void SbvOr(tagBV *a, tagBV *b);
unsigned char LoptIsInductionVariable(Tuple *t);
void *getmem(unsigned, unsigned);

struct LoopBlock {
    char pad_0[4];
    Tuple *next;                                // +4
    char pad_8[0x1c - 8];
    Tuple *first;                               // +0x1c
    Tuple *last;                                // +0x20
    char pad_24[0x2c - 0x24];
    tagBV *syms;                                // +0x2c
};

struct InitNode {
    InitNode *next;                             // +0
    char pad_4[0x3c - 4];
    void *field_3c;                             // +0x3c
};

struct SymExt {
    char pad_0[0x48];
    void *bits;                                 // +0x48
};

struct AlterState {
    char pad_0[0xdd98];
    tagBV *keys;                                // 0xdd98
    char pad_dd9c[0xde14 - 0xdd9c];
    tagBV *altered;                             // 0xde14
};
extern __declspec(thread) AlterState tls_alter;

// @ 0x1015dd10 open schedule: the original starts the scan at the first tuple and iterates until the list tail; this build starts one tuple later and the compiler emitted a different prologue and loop test
void LoptSaveInitInfo(tagLOOP *loop)
{
    LoopBlock *b = (LoopBlock *)loop->field_10;
    Tuple *t = b->first->next;
    while ((char *)t != (char *)b->last) {
        if (t->opcode == 0x510) {
            if (LoptIsInductionVariable((Tuple *)t->dst)) {
                InitNode *node = (InitNode *)getmem(8, 0xc);
                Tuple *copy = Tuple::Copy(t, 0);
                *((Tuple **)((char *)node + 4)) = copy;
                node->field_3c = loop->field_3c;
                loop->field_3c = node;
            }
        }
        t = t->next;
    }
}

// @ 0x1015c0a0 open regalloc: the original keeps the loop's symbol set in ecx and the bit position in a stack local; this build keeps the block in esi and hoists the null test and bit-vector walk into different registers
void LoptUpdateLoopAltered(tagLOOP *loop)
{
    if (!loop->field_1c)
        return;
    tagSBVNEXTPOS pos;
    unsigned long key = SbvNextEx(((LoopBlock *)loop->field_1c)->syms, &pos);
    while (key != (unsigned long)-1) {
        tagSYM *sym = SymKeyToSym(key);
        if (SbvTestBit(((LoopBlock *)loop->field_1c)->syms, sym->field_20)) {
            SbvOr(tls_alter.altered, (tagBV *)((SymExt *)sym)->bits);
        }
        key = SbvNextEx(((LoopBlock *)loop->field_1c)->syms, &pos);
    }
}
