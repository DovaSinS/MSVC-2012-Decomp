// Internal compiler structures, reconstructed from the offsets used by the back-end functions.
#pragma once
#include "tuple.h"

struct tagBV;

struct tagSYM {
    int field_0;
    int field_4;
    union { int field_8; unsigned char byte_8; };
    union { tagSYM *field_c; unsigned char byte_c; };                                // back pointer used by operand checks
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    tagBV *field_38;
    tagSYM *field_3c;
};

// The operand list of a tuple, and the symbol that a register operand refers to.
struct tagREGION {
    int field_0;
    int field_4;
    int field_8;
    tagREGION *next;
};

void SbvSetBit(tagBV *bv, unsigned __int64 bit);
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagASMINFO;
struct _eh_info;
struct SCOPESTACK;
struct tagPASBVPAIR;
struct BottomUpInformation;

Tuple *NColInstrContainsImmed(Tuple *instr, Tuple *a);
