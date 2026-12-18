// The per-physical-register fixups after spilling.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern "C" unsigned char RegAttrib[];
extern __declspec(thread) unsigned char *tls_113f4;
extern __declspec(thread) unsigned *tls_f6d0;
extern __declspec(thread) int tls_dd08;

extern "C" {
    void *__fastcall sub_1006d040(void *, void *);     // MscGetCorrespondingXMMRegister
    void __fastcall sub_100ca950(void *);              // NColSpillAllocatedReg
}

// @ 0x1006cfa0 open regalloc: the original aligns esp to 8 and pushes ecx in the prologue, keeps the loop index in esi as a byte offset into the symbol table and the register number in edi, and splits the cold register-name block out of the function; this compiler uses a plain prologue, recomputes the offset by an imul each iteration, and keeps the block inline.
void __fastcall NColPostspill(void)
{
    for (unsigned i = 1; i * 0x64 < 0x8e30; i++) {
        unsigned reg = i * 4;
        if (!(RegAttrib[reg] & 1))
            continue;
        void *entry = tls_113f4 + i * 0x64;
        if (sub_1006d040(entry, 0) != entry)
            continue;
        unsigned v = tls_f6d0[i];
        if (!v || v == 0x7fffffff)
            continue;
        if (!tls_dd08) {
            if (*(int *)((char *)entry + 0x20) < 0x70)
                sub_100ca950(entry);
            continue;
        }
        if (v < 3)
            sub_100ca950(entry);
    }
}
