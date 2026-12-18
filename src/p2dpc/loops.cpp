// Loop helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

struct tagLOOP { char field_0[8]; tagLOOP *next; };
struct tagBLOCK { char field_0[0xac]; tagLOOP *first_loop; };

// @ 0x102343e0 exact
int __fastcall DPCCodeEmitter::InLoopNest(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *p = block->first_loop; p; p = p->next) {
        if (p == loop) return 1;
    }
    return 0;
}
