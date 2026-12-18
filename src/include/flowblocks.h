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
    void *field_4;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *marker;
    Tuple *last;
    char field_24[0x8c];
    tagNATURALLOOP *loop;
    int field_b4;
    int number;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
