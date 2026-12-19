#pragma once

struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    unsigned short size : 12;
    unsigned short : 4;
    char field_12[6];
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    __int64 value;
    Tuple *src, *dst;
    char field_38[8];
    short elementSize;
    char field_42[6];
    unsigned short intrinsic;

    static void Remove(Tuple *, int);
    static void RemoveSrc(Tuple *, Tuple *);
    static void Free(Tuple *);
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
    char field_1c[0x14];
    unsigned char alignment;
};
