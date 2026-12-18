#pragma once

struct tagSYMBOL {
    char field_0[0x1c];
    unsigned size;
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[10];
    unsigned char storage;

    __forceinline bool IsAutomatic() const { return kind == 1 && (storage & 0xe) == 2; }
};

struct StackLocation {
    char field_0[0x18];
    int offset;
};

struct tagSYM {
    int field_0;
    StackLocation *location;
    unsigned char kind;
    unsigned char flags;
    unsigned char flags_a;
    unsigned char field_b;
    tagSYM *equiv;
    tagSYM *nextEquiv;
    char field_14[0x18];
    int offset;
};
