// Shared declarations for the reconstructed ncolor decision functions.
#pragma once
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

extern __declspec(thread) int tls_index;
extern int FWvmSafe;
extern unsigned BIT_masks[];
extern unsigned g_100013b4[];

char *getmem(unsigned, unsigned);

// A physical register's avail record: the code reads a node count at 0xc and fields near 0x30.
struct tagNCOLPHYSREGAVAILS {
    char pad[8];
    unsigned field_8;
    unsigned count;                                 // 0xc
    char pad2[0x20];
    void *field_30;
    void *field_34;
    void *field_38;
    int field_3c;
};

// A block-data record, stride 0x34, at TLS 0xf648.
struct BlockData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    tagNCOLTRACE *trace;
};
extern __declspec(thread) BlockData *tls_f648;

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) void **tls_f64c;
extern __declspec(thread) int *tls_f670;
extern __declspec(thread) void *tls_f6cc;
extern __declspec(thread) int tls_f690;
extern __declspec(thread) int tls_f694;
extern __declspec(thread) void *tls_f6a4;
extern __declspec(thread) void *tls_f6a8;
extern __declspec(thread) int tls_f6b8;
extern __declspec(thread) void *tls_f6dc;
extern __declspec(thread) int tls_f6d8;

// Candidate register, 0x5c bytes (compare.cpp), at TLS 0xf640.
struct NColCandidate {
    void *field_0;
    void *field_4;
    void *field_8;
    char pad[0x3c];
    int priority;
    char pad2[0x10];
};
extern __declspec(thread) NColCandidate *tls_f640;

// The 0x18-byte cluster table at TLS 0xf680.
struct ClusterSlot {
    void *field_0;
    void *field_4;
    char pad[0x10];
};
extern __declspec(thread) ClusterSlot *tls_f680;

struct tagSYM;
struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    void *field_8;
    int field_c;
    int field_10;
    NCOLUSE *defUse;                                // 0x14
    NCOLUSE *lastUse;                               // 0x18
    char pad[0x30];
    unsigned field_4c;
};
struct tagFUNC {
    char pad[8];
    void *field_8;
};

struct tagNCOLRANGE {
    char pad[0x10];
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

// A run of tups in one region (walks.cpp).
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;
    unsigned end;
};
