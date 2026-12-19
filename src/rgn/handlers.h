#pragma once
#include "tuple.h"

enum REGIONKIND { RK_TRY = 3, RK_EXCEPT, RK_FINALLY, RK_FILTER, RK_CATCH = 8 };
struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};
struct HandlerInfo {
    int field_0;
    int kind;
    char field_8[0x10];
    unsigned char flags;
    char field_19[0x37];
    unsigned char filterFlag : 1;
    unsigned char exceptFlag : 1;
    unsigned char field_50 : 2;
    unsigned char filterFlag4 : 1;
};
struct tagREGION {
    int id;
    REGIONKIND kind;
    Tuple *start;
    tagREGIONLIST *children;
    tagREGION *parent;
    unsigned attributes;
    char field_18[8];
    HandlerInfo *info;
    union { int tryKind; tagREGION *owner; };
    union { int catchCount; tagREGION *partner; tagREGION *exceptRegion; };
    union {
        tagREGION **catches;
        tagREGION *filterRegion;
        struct {
            unsigned filterFlag : 1;
            unsigned filterFlag4 : 1;
        };
    };
    unsigned exceptFlag : 1;
    char field_34[0x10];
    unsigned flags;
    char field_48[0x1c];
};
struct Block {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct Graph {
    Block *entry, *exit;
};
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x20];
    tagREGION *root;
    tagREGIONLIST *regions;
    char field_34[0xb0];
    unsigned flags;
};
extern __declspec(thread) tagREGION *tls_113fc, *tls_113f8;
extern __declspec(thread) tagFUNC *tls_11400;
tagREGION *RgnMakeRegion(REGIONKIND, Tuple *, int, tagREGION *);
