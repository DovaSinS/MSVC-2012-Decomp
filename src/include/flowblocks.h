#pragma once
#include "tuple.h"

struct tagNATURALLOOP;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *marker;
    Tuple *last;
    char field_24[0x30];
    struct tagBV *availOut;
    char field_58[0x18];
    int ehState;
    char field_74[0x3c];
    tagNATURALLOOP *loop;
    int field_b4;
    int number;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;
};
