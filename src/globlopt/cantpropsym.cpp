// Whether a symbol may not be copied into, from the compiler's bit vector of such symbols.
#include <intrin.h>
#include "tuple.h"

extern "C" int __tls_index;

struct tagBV;
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                             // 0x20
};

struct TlsState {
    char pad_0[0xdd98];
    tagBV *bv;                                     // 0xdd98
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned bit);

// @ 0x10199ef0 open regalloc: the original reads sym->field_20 into edx first, then fs:[0x2c] into eax and __tls_index into ecx, adds 8 to the module base and reads the bitvector at +0xdd98. The build loads the index into edx, keeps fs:[0x2c] in ecx, saves esi, and folds 8+0xdd98 into one displacement. __declspec(thread) changes neither the folding nor the register order.
unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym)
{
    char *module = *(char **)((char *)__readfsdword(0x2c) + __tls_index * 4);
    TlsState *state = (TlsState *)(module + 8);
    return SbvTestBit(state->bv, sym->field_20) != 0;
}
