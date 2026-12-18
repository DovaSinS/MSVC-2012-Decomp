// src/unwindmd/unwind.h as fleet session s078 wrote it; its files build with this one
// Unwind metadata (unwindmd.obj).
#pragma once
#include "fleet/tuple_s078.h"

struct tagFUNCLOC { int field_0; int field_4; };
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);

struct tagWRAPRGN { char pad[0x10]; tagWRAPRGN *parent; char pad2[0x44]; unsigned char flags; };

struct tagUWLIST {
    int field_0;
    unsigned char field_4;
    unsigned char field_5;
    char pad[6];
    tagUWLIST *field_c;
};

struct tagSEGDSCR { int field_0; };

char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) char *tls_119f8;
