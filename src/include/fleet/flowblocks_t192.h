// src/include/flowblocks.h as fleet session t192 wrote it; its files build with this one
#pragma once
#include "tuple.h"

struct tagNATURALLOOP;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char field_10[0x14];
    int field_24;
};

struct tagBLOCK {
    tagBLOCK *next;
    void *field_4;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[4];
    tagBLOCK *dfoNext;                  // 0x14
    char field_18[4];
    Tuple *marker;
    Tuple *last;
    char field_24[0x4c];
    int ehState;
    char field_74[0x3c];
    tagNATURALLOOP *loop;
    int field_b4;
    int number;
    short field_bc;
    short field_be;
    short field_c0;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
    char field_8[4];
    tagBLOCK *dfoHead;                  // 0xc, head of the depth-first-order chain
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;
};
