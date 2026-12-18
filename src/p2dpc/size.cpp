// build: ltcg
// HLSL size queries of the DPC code emitter.
#include "fleet/tuple_s015.h"

struct tagSYM {
    char field_0[0x24];
    int field_24;                                   // HLSL array size
};

class DPCCodeEmitter {
protected:
    static __declspec(noinline) unsigned int __fastcall GetSymHLSLArraySize(tagSYM *sym);
    static unsigned int __fastcall GetSymHLSLSize(tagSYM *sym);
    static unsigned int __fastcall GetTupHLSLSize(Tuple *t);
    static int __fastcall UseArray(tagSYM *sym);
    static int __fastcall UseDwordType(Tuple *t);
};

// @ 0x10234330 open other: the original keeps idiv for the divide by 4, this compiler always strength-reduces it to shifts
unsigned int __fastcall DPCCodeEmitter::GetSymHLSLArraySize(tagSYM *sym)
{
    return (sym->field_24 + 3) / 4;
}

// @ 0x10234340 open other: the compiler tail-calls GetSymHLSLArraySize instead of the original's call/jmp
unsigned int __fastcall DPCCodeEmitter::GetSymHLSLSize(tagSYM *sym)
{
    if (UseArray(sym))
        return GetSymHLSLArraySize(sym);
    return 4;
}

// @ 0x10234360 exact
unsigned int __fastcall DPCCodeEmitter::GetTupHLSLSize(Tuple *t)
{
    if (UseDwordType(t))
        return 4;
    return *(unsigned short *)((char *)t + 0x10) & 0xfff;
}
