// Resetting the sink-pad flags before the block is optimised.
#include <intrin.h>

extern int tls_index;

struct tagBLOCK;
struct tagFUNC;
struct tagLOOP {
    char pad_0[0x1c];
    tagBLOCK *block;                               // 0x1c
};

void __fastcall GoptOptimizeBlock(tagBLOCK *b, tagFUNC *f);

// @ 0x10158e20 open regalloc: the original keeps fs:[0x2c] in eax and tls_index in esi, loads loop->block between the two, and pops esi after the two byte writes; the build swaps eax and esi, pops esi early and loads the block last. Using __declspec(thread) makes the fs read a relocation to tls_array, which is worse. No source order or /O or ltcg setting changed the allocation.
void __fastcall LoptOptimizeSinkPad(tagLOOP *loop, tagFUNC *func)
{
    char **slots = (char **)__readfsdword(0x2c);
    char *tls = slots[tls_index];
    tls[0xde58] = 0;
    tls[0xde60] = 0;
    GoptOptimizeBlock(loop->block, func);
}
