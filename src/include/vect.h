// Records reached from Tuple::field_3c in the vectoriser. Offsets are read off the code of 17.00.61030.
#pragma once
#include "tuple.h"

struct VectListNode {
    VectListNode *next;
    int field_4;
};

struct Subscript {
    char field_0[8];
};

struct QuestionInfo {
    char field_0[0x14];
    Tuple *field_14;
    Tuple *field_18;
    int field_1c;
    Tuple *field_20;
    Tuple *field_24;
    unsigned char field_28;
    char field_29[3];
    char field_2c[8];
};

// The record behind Tuple::field_3c.
struct VectInfo {
    char field_0[0xa0];
    unsigned field_a0;
    unsigned field_a4;
    VectListNode *field_a8;
    VectListNode *field_ac;
};

Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript &sub);
bool __fastcall VECT_MatchLeafs(Tuple *t, Subscript *a, Subscript *b);
void __fastcall VECT_CreateMinMaxStmt(Tuple *t, QuestionInfo &a, unsigned long op, Tuple *b);
int __fastcall SsaCountRealUses(int ssa);
