// Types shared by the global-data-flow reconstruction files in this directory.
// Offsets are the ones the disassembly of c2.dll 17.00.61030 reads.
#pragma once

struct tagBV;
struct BvNode {
    unsigned base;          // +0  the 64-bit chunk this node describes
    unsigned lo;            // +4
    unsigned hi;            // +8
    BvNode *next;           // +0xc
};
struct tagBV {
    BvNode *nodes;          // +0
    signed char width;      // +4
    unsigned char pad[3];
};
struct tagSYM {
    unsigned char field_0[4];
    signed char id;         // +4
    unsigned char field_5[0x17];
    void *field_1c;
    unsigned flags_20;
    void *field_24;
    void *field_28;
    void *field_2c;
    void *field_30;
    void *field_34;
};

// A sparse bit vector is a sorted chain of 16-byte nodes.
BvNode *__fastcall SbvAlloc(tagBV *bv);
void *__fastcall SbvAddNode(tagBV *bv, BvNode *node);
void __fastcall SbvFreeNode(tagBV *bv, BvNode *node);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvSetAll(tagBV *dst, void *sym);
tagBV *__fastcall BvAllocPbv(int pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvUnionMinus(tagBV *a, tagBV *b, tagBV *c, tagBV *d);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

void *__fastcall getmem(unsigned pool, unsigned size);

extern __declspec(thread) unsigned char tls_globdf[0x11600];
