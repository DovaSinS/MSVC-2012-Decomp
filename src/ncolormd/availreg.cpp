// Clearing a register's availability bits in the allocator's thread state.
#include "regasg.h"

void __fastcall SbvClrBit(void *, unsigned);

struct AvailNode {
    char pad0[0x10];
    AvailNode *next;             // +0x10
    char pad14[0xc];
    unsigned bit;                // +0x20
    unsigned kind;               // +0x24
};

// @ 0x10197f00 open schedule: the original's je uses the ZF from `add esi,[temp]` with the null-case bv load in a block at the end; this build hoists that load and emits a separate `test esi,esi`, 96 bytes either way
void __fastcall NColMdClrAvailReg(unsigned long reg)
{
    AvailNode *p = (AvailNode *)((char *)tls_0.temp + reg * 0x64);
    do {
        void *bv = *(void **)((char *)&tls_0 + 0x11978);
        if (p)
            switch (p->kind) {
            case 8:  bv = *(void **)((char *)&tls_0 + 0x1197c); break;
            case 0x10: bv = *(void **)((char *)&tls_0 + 0x11974); break;
            case 0x20: bv = *(void **)((char *)&tls_0 + 0x1197c); break;
            default: bv = *(void **)((char *)&tls_0 + 0x11970); break;
            }
        SbvClrBit(bv, p->bit);
        p = p->next;
    } while (p);
}
