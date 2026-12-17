// Declarations shared by the Pogo instrumentation functions in this folder.
#pragma once
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagSYMBOL;
struct tagSYMLIST;
struct tagPROBEINFO;
struct tagPOGOVALUETEMPLATE;
struct tagNCOLREGION;

enum POGOARCTYPES { POGOARCTYPES_FALLTHROUGH = 0 };
enum POGOARCPROBE_ENUM { POGOARCPROBE_NONE = 0 };

// The branch/counter records walked by PogoIntrinBranchFromCount.
struct PogoCount {
    char pad_0[0x20];
    __int64 count;
};

struct PogoBranch {
    char pad_0[8];
    unsigned int opcode;
    unsigned char kind;
    char pad_d[0xb];
    PogoBranch *field_18;
    char pad_1c[4];
    __int64 *field_20;
    char pad_24[4];
    PogoCount *field_28;
    void *field_2c;
    char pad_30[0xc];
    int field_3c;
};

#pragma pack(1)
struct PogoLabel {
    char pad_0[0x47];
    unsigned short field_47;
};
#pragma pack()
