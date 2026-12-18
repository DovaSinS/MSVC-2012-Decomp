// Global data-flow: compute the gen/kill sets of a block for available expressions.
#include "globopt.h"

void __fastcall GdfZeroGenKillForAvail();
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define DD64 (*(void **)(tls_0 + 0xdd64))
#define DD68 (*(void **)(tls_0 + 0xdd68))
#define DD6C (*(void **)(tls_0 + 0xdd6c))

struct BlockExt {
    char pad_0[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
};
struct Head { char pad_0[4]; Tuple *first; };

// @ 0x10057f40 open regalloc: the original keeps the TLS base in ebx and the block in edi, stores the three fields before computing the TLS base, and keeps the top-check loop; this build swaps those registers and rotates the loop
void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block)
{
    tagBLOCK *volatile saved = block;
    BlockExt *b = (BlockExt *)block;
    DD64 = b->field_44;
    DD68 = b->field_48;
    DD6C = b->field_4c;
    GdfZeroGenKillForAvail();
    tagBLOCK *p = saved;
    for (Tuple *t = ((Head *)p->field_1c)->first; t != p->first; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            GdfUpdateGenKillForAvail(t);
    }
    DD64 = 0;
    DD68 = 0;
    DD6C = 0;
}
