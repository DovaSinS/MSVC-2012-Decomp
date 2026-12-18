// Tuple layout as used by the SSA peepholes. Offsets are read off 17.00.61030.
#pragma once

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    volatile int field_28;          // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *field_34;                // 0x34

    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static void Remove(Tuple *t, int flags);
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall PpSsaTupReplaceDst(Tuple *t, Tuple *dst);
