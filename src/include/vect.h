// Records reached from Tuple::field_3c in the vectoriser. Offsets are read off the code of 17.00.61030.
#pragma once
#include "tuple.h"

struct VectListNode {
    VectListNode *next;
    int field_4;
};

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    union { int field_8; Tuple *addend; };
    int field_c;
    union { int field_10; Tuple *factor; };
    int field_14, field_18;
};

struct Subscript {
    Subscript *next;
    Coefficient *coefficients;
    int field_8, field_c;
    Tuple *owner;
    char field_14[0x14];
    int field_28;
    int number;
    char field_30[8];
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
    Tuple *lowerBound;
    Tuple *upperBound;
    char field_8[0x14];
    Tuple *stride;
    Tuple *iv;
    Tuple *firstMarker;
    int field_28;
    Tuple *endMarker;
    int field_30;
    int level;
    char field_38[0x30];
    Tuple *inner;
    Tuple *sibling;
    Tuple *outer;
    char field_74[0x2c];
    unsigned field_a0;
    unsigned field_a4;
    union { VectListNode *field_a8; Coefficient *lowerCoefficients; };
    union { VectListNode *field_ac; Coefficient *upperCoefficients; };
    char field_b0[3];
    bool badDependence;
};

Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub);            // vect/subscript.cpp
bool __fastcall VECT_MatchLeafs(Tuple *a, Subscript *b, Tuple *c, Subscript *d);   // vect/leafs.cpp
void __fastcall VECT_CreateMinMaxStmt(Tuple *t, QuestionInfo &a, unsigned long op, Tuple *b);
int __fastcall SsaCountRealUses(int ssa);
