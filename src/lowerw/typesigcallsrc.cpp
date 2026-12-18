// Finding the signature that describes a call instruction's source.
#include "tuple.h"

struct tagCORSIG;
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags_20;
    char pad_24[0x17];
    unsigned char flags_3b;
};
struct CallSymTuple {
    char pad[0x41];
    unsigned char flags_41;
};

tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *t);
tagCORSIG *__fastcall WvmGetRetTypeFromFnptrSig(tagCORSIG *sig);
tagCORSIG *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sym);
int __fastcall WvmSigIsET(tagCORSIG *sig, int et);

// @ 0x101b0e40 open other: the original inlines the call-symbol lookup through a cold block and uses an aligned frame; plain source keeps both paths inline
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *t)
{
    if (((Tuple *)t->src)->kind != 4) {
        tagCORSIG *sig = WvmGetTypeSigOperand(t);
        if (!sig || !WvmSigIsET(sig, 0x1b))
            return 0;
        return WvmGetRetTypeFromFnptrSig(sig);
    }
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (!sym || !(sym->flags_20 & 0x2000000))
        return 0;
    if ((sym->flags_3b & 0x1f) != 7)
        return WvmGetNontrivialRetTypeFromSig(sym);
    if (!(((CallSymTuple *)t)->flags_41 & 8))
        return 0;
    return WvmGetNontrivialRetTypeFromSig(sym);
}
