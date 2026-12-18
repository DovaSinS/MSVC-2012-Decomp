// Unwind metadata (unwindmd.obj).
#pragma once
#include "tuple.h"

struct tagFUNCLOC { int field_0; int field_4; char field_8[12]; };
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);

struct tagWRAPLST {
    tagWRAPLST *next;
    struct tagWRAPRGN *region;
};

struct tagWRAPRGN {
    char field_0[0x10];
    tagWRAPRGN *parent;
    tagWRAPLST *children;
    char field_18[0x10];
    long mask;
    unsigned short field_2c;
    unsigned char slots;
    char field_2f[5];
    struct tagUWLIST *codes;
    char field_38[0x20];
    unsigned char flags;
};

struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};

struct SegmentSymbol {
    char field_0[0x47];
    unsigned char flags;
};
struct tagSEGDSCR {
    SegmentSymbol **primary;
    SegmentSymbol *symbol;
    int field_8;
};

char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) tagSEGDSCR *tls_119f8;
