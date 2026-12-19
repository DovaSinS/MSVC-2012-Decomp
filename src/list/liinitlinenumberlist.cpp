#include "tuple.h"

struct tagSYM {
    char pad_0[4];
    tagSYM *next;                           // +0x4
    char pad_8[4];
    unsigned char kind;                     // +0xc
    char pad_d[0x13];
    unsigned short line;                    // +0x20
};

struct tagBLOCK;

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                    // +0x8
    char pad_c[0x48 - 0xc];
    int field_48;                           // +0x48
};

struct tagBLOCK {
    tagBLOCK *next;                         // +0x0
    char pad_4[8];
    int field_c;                            // +0xc
    char pad_10[0xc];
    tagSYM *first;                          // +0x1c
    tagSYM *last;                           // +0x20
};

struct tagSOURCEHASH;

struct LiState {
    char pad_0[0x6b4];
    tagBLOCK *field_6b4;                    // +0x6b4
    char pad_6b8[0x987c - 0x6b8];
    void *field_987c;                       // +0x987c
    void *field_9880;                       // +0x9880
    char pad_9884[4];
    int field_9888;                         // +0x9888
    int field_988c;                         // +0x988c
    char pad_9890[0xdcb0 - 0x9890];
    unsigned long field_dcb0;               // +0xdcb0
    char pad_dcb4[0xdcc4 - 0xdcb4];
    unsigned short *field_dcc4;             // +0xdcc4
};

extern __declspec(thread) LiState tls_0;

unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
unsigned char __fastcall LiFSetNewFile();
void __fastcall LiAddLineNum(unsigned long);

// @ 0x101ceaf0 exact
void __fastcall LiInitLineNumberList(tagFUNC *func)
{
    tls_0.field_9880 = 0;
    tls_0.field_987c = 0;
    tls_0.field_9888 = 0;
    tls_0.field_988c = 0;
    for (tagBLOCK *p = tls_0.field_6b4; p; p = p->next)
        p->field_c = 0;
    unsigned long prev = 0;
    // Two slots: the original keeps the hash pointer in the second dword of an 8-byte local at ebp-8,
    // with the address temporary above it, so the frame is 0xc.
    tagSOURCEHASH *hash[2];
    tls_0.field_dcb0 = 0;
    for (tagSYM *sym = func->graph->first->first; sym; sym = sym->next) {
        unsigned short line = sym->line;
        if (line && sym->kind != 0x16) {
            hash[1] = 0;
            unsigned long addr = line + func->field_48;
            unsigned long physical = LinVirtualToPhysicalExtended(addr, &tls_0.field_dcc4, &hash[1]);
            if (physical != 0xfeefee && physical != 0xf00f00) {
                tls_0.field_dcb0 = physical;
                if (LiFSetNewFile()) {
                    LiAddLineNum(tls_0.field_dcb0 - 1);
                    prev = 0;
                }
                if (prev != tls_0.field_dcb0) {
                    prev = tls_0.field_dcb0;
                    LiAddLineNum(tls_0.field_dcb0);
                }
            }
        }
    }
}
