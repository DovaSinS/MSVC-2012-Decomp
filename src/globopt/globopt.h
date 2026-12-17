// Structures and helpers shared by the global-optimisation functions.
#pragma once
#include "tuple.h"

#pragma pack(push, 1)
struct tagCORSIG {
    unsigned char field_0[0x20];
    unsigned field_20;
    unsigned char field_24[0x31];
    void *field_55;
};

struct tagSYM {
    unsigned bits;                  // a type, in the low 17 bits
    void *field_4;
    unsigned short field_8;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    unsigned field_20;              // flags
    void *field_24;
    void *field_28;
    void *field_2c;
    void *field_30;
    void *field_34;
    void *field_38;
    void *field_3c;
    unsigned char field_40[0x15];
    void *field_55;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned field_20;
    unsigned char field_24[0x13];
    void *field_37;
};

struct tagWcstr {
    void *field_0;
    void *field_4;
};
#pragma pack(pop)

struct tagWcsData {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned short field_c;
    unsigned short field_e;
    unsigned short field_10;
    unsigned short field_12;
    unsigned short field_14;
    unsigned short field_16;
    unsigned short field_18;
    unsigned field_1a;
};

int SsrIsInConst(tagSYMBOL *sym);
void GoptUnlinkAndFreeArgs(Tuple *t);
void GoptRemove(Tuple *t);

unsigned char WvmSymRequiresIndir(tagSYM *sym);

struct tagBLOCK {
    unsigned char field_0[8];
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    Tuple *first;
    unsigned char field_24[0x18];
    void *field_3c;
};

Tuple *FindPrevLabelOrInstrBB(Tuple *t);
int ItfKilledInRange(Tuple *a, Tuple *b, void *c);
Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a,
                    void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
unsigned char GoptCopyPropagation(Tuple *t);
void TupleFree(Tuple *t);
