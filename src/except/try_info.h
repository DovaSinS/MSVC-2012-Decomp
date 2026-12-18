#pragma once
struct tagSEHINFO {
    tagSEHINFO *next;
    int handler;
    int opcode;
    int level;
    int field_10;
    int field_14;
    char field_18[0x24];
    struct sehSymFilterDefTab *filters;
};
