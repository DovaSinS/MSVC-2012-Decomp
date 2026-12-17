// Local declarations for the pogoopt.obj functions. Field names with `field_` are offsets read off the code of
// 17.00.61030; a name where the meaning is known is used instead.
#pragma once
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagTRACE;
struct tagREGION;
struct tagBV;
struct tagSYM;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagFLOWGRAPH;

// An edge in the flow graph: the compiler walks this list from tagBLOCK::successors.
struct tagARC {
    tagARC *next;                                   // 0
    int field_4;                                    // 4
    int field_8;                                    // 8
    tagBLOCK *dest;                                 // 0xc
};

struct tagBLOCK {
    void *vtable;                                   // 0
    tagBLOCK *next;                                 // 4
    int field_8;                                    // 8
    tagARC *successors;                             // 0xc
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    int field_18;                                   // 0x18
    Tuple *firstTuple;                              // 0x1c
    Tuple *endTuple;                                // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    int field_30;                                   // 0x30
    int field_34;                                   // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    int field_48;                                   // 0x48
    int field_4c;                                   // 0x4c
    int field_50;                                   // 0x50
    int field_54;                                   // 0x54
    int field_58;                                   // 0x58
    int field_5c;                                   // 0x5c
    int field_60;                                   // 0x60
    int field_64;                                   // 0x64
    int field_68;                                   // 0x68
    int field_6c;                                   // 0x6c
    int field_70;                                   // 0x70
    int field_74;                                   // 0x74
    int field_78;                                   // 0x78
    int field_7c;                                   // 0x7c
    int field_80;                                   // 0x80
    int field_84;                                   // 0x84
    int field_88;                                   // 0x88
    int field_8c;                                   // 0x8c
    int field_90;                                   // 0x90
    int field_94;                                   // 0x94
    int field_98;                                   // 0x98
    tagBV *bitvec;                                  // 0x9c
    int field_a0;                                   // 0xa0
    int field_a4;                                   // 0xa4
    int field_a8;                                   // 0xa8
    int field_ac;                                   // 0xac
    int field_b0;                                   // 0xb0
    int field_b4;                                   // 0xb4
    int weightLo;                                   // 0xb8
    int weightHi;                                   // 0xbc
    int field_c0;                                   // 0xc0
    int field_c4;                                   // 0xc4
    int field_c8;                                   // 0xc8
    int field_cc;                                   // 0xcc
    int field_d0;                                   // 0xd0
    int field_d4;                                   // 0xd4
};

struct tagFUNC {
    int field_0;                                    // 0
    int field_4;                                    // 4
    tagFLOWGRAPH *flow;                             // 8
    int field_c;                                    // 0xc
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    int field_20;                                   // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    int field_30;                                   // 0x30
    int field_34;                                   // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    int lineBase;                                   // 0x48
    int field_4c;                                   // 0x4c
    int field_50;                                   // 0x50
    int field_54;                                   // 0x54
    int field_58;                                   // 0x58
    int field_5c;                                   // 0x5c
    int field_60;                                   // 0x60
    int field_64;                                   // 0x64
    int field_68;                                   // 0x68
    int field_6c;                                   // 0x6c
    int field_70;                                   // 0x70
    int field_74;                                   // 0x74
    int field_78;                                   // 0x78
    int field_7c;                                   // 0x7c
    int field_80;                                   // 0x80
    int field_84;                                   // 0x84
    int field_88;                                   // 0x88
    int field_8c;                                   // 0x8c
    int field_90;                                   // 0x90
    int field_94;                                   // 0x94
    int field_98;                                   // 0x98
    int field_9c;                                   // 0x9c
    int field_a0;                                   // 0xa0
    int field_a4;                                   // 0xa4
    int field_a8;                                   // 0xa8
    int field_ac;                                   // 0xac
    int field_b0;                                   // 0xb0
    int field_b4;                                   // 0xb4
    int field_b8;                                   // 0xb8
    int field_bc;                                   // 0xbc
    int field_c0;                                   // 0xc0
    int field_c4;                                   // 0xc4
    int field_c8;                                   // 0xc8
    int field_cc;                                   // 0xcc
    int field_d0;                                   // 0xd0
    int field_d4;                                   // 0xd4
    int field_d8;                                   // 0xd8
    int field_dc;                                   // 0xdc
    int field_e0;                                   // 0xe0
    int flags;                                      // 0xe4
    int field_e8;                                   // 0xe8
    int field_ec;                                   // 0xec
    int field_f0;                                   // 0xf0
    int field_f4;                                   // 0xf4
    int field_f8;                                   // 0xf8
    tagBLOCK *field_fc;                             // 0xfc
};

struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;                           // 0
    tagBLOCK *lastBlock;                            // 4
    int field_8;                                    // 8
    int field_c;                                    // 0xc
};

struct tagTRACE {
    int field_0;                                    // 0
    tagTRACE *next;                                 // 4
    int field_8;                                    // 8
    int field_c;                                    // 0xc
    int weightLo;                                   // 0x10
    int weightHi;                                   // 0x14
    int flags;                                      // 0x18
    int field_1c;                                   // 0x1c
    int field_20;                                   // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *firstLeaf;                               // 0x30
    int field_34;                                   // 0x34
};

// Helpers of pogoopt.obj that live in other objects. Declaring them here makes the compiler emit a call whose
// relocation names the original function.
int __fastcall csize(tagFUNC *, Tuple *);
char __fastcall FbvTestBit(tagBV *, unsigned);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall RgnRethreadRegions(tagFUNC *, int);
void __fastcall PogoOptCanonFlowGraph(tagFUNC *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall PogoOptLayoutTrace(tagTRACE **, tagTRACE *, tagTRACE ***);
unsigned __fastcall LinVirtualToPhysicalLine(unsigned);
int __cdecl PogoWriteLog(const char *, ...);

extern __declspec(thread) int tls_dc54;
extern __declspec(thread) int tls_1073c;

// Tuple's own helpers used by pogoopt.obj (appended to tuple.h would reach every file; these declarations here are
// private to this folder by putting them in the same class through the header instead - see tuple.h additions).
