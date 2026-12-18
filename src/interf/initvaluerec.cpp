// Inserting a new record into a symbol's initial-value points-to set.
#include "internal.h"

struct tagSYMBOL {
    char pad[0x28];
    __int64 field_28;                       // read as a dword, then narrowed to a byte
};

struct tagBV {
    int field_0;
    unsigned char field_4;                  // the pool that owns the bit vector
};

struct InitValueRec {
    tagSYMBOL *sym;                         // 0x00
    tagBV *bv;                              // 0x04
    InitValueRec *next;                     // 0x08
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

extern InitValueRec *g_103e7aa0[];

// @ 0x1012d440 open type: the original loads sym->field_28 as a dword and then narrows (mov eax,[esi+0x28]; movzx ebx,al) while this build folds it into one byte load, 5 bytes shorter. Registers, scheduling and the rest of the body are identical.
tagBV *__fastcall ItfInsertInitValueRec(tagSYMBOL *sym)
{
    unsigned kind = (unsigned char)sym->field_28;
    InitValueRec *rec = (InitValueRec *)getmem(5, 0xc);
    rec->sym = sym;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)5);
    bv->field_4 = 5;
    rec->bv = bv;
    rec->next = g_103e7aa0[kind];
    g_103e7aa0[kind] = rec;
    return rec->bv;
}
