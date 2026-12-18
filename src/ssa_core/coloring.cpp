// build: /O2
#include "ssa.h"

struct RenameStateTable {
    char field_0[0x10];
    void *head_10;
};
extern __declspec(thread) RenameStateTable *tls_11534;
extern __declspec(thread) int tls_114e4;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[0x14];         // 0x04
    unsigned field_18;          // 0x18
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};

extern "C" void __fastcall Remove(Tuple *t);

// @ 0x10178fe0 open regalloc: the profile saves func in esi at the entry and walks the RenameStateTable list in ecx;
// this build keeps func in ecx and walks that list in edx, and moves the cold Remove block to the end.
void SsaColor(tagFUNC *func)
{
    tls_114e4 = 0;
    RenameStateTable *state = tls_11534;
    for (void *b = state->head_10; b; b = *(void **)b) {
        for (unsigned char *e = (unsigned char *)b + 0xc;
             e < *(unsigned char **)((char *)b + 4); e += 0x64) {
            if (e[8] == 0x10)
                continue;
            *(int *)(e + 0x58) = 0;
        }
    }
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *last = block->last;
        Tuple *t = block->first->next;
        while (t != last) {
            Tuple *next = t->next;
            if (t->flags & 1) {
                unsigned op = t->opcode;
                if (op != 0x529 && op != 0x52a)
                    Remove(t);
            }
            t = next;
        }
        block->field_18 &= ~2;
    }
}
