// The CLR type signature of a tuple's source value.
#include "fleet/lowerw_s007.h"

extern "C" tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *, int, int);
extern "C" int __fastcall WvmCorsigsAreSame(tagCORSIG *, tagCORSIG *);
extern "C" unsigned char *__fastcall WvmCorsigSkipCMod(tagCORSIG *);
extern "C" tagCORSIG *__fastcall WvmGetNativeIntSig(unsigned);

// @ 0x100f1a50 open layout: the opcode dispatch uses a jump table and most cases sit in the cold area;
// plain source uses branches and the block order cannot be reproduced without forcing.
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *t)
{
    tagCORSIG *sig = 0;
    unsigned op = t->opcode;

    if (op == 0x510)
        return WvmGetTypeSigOperand(t);

    if (op == 0x545)
        sig = WvmGetTypeSigCallSrc(t);
    else if (op == 0x553)
        sig = WvmGetTypeSigIntrinsic(t, 0, 1);
    else if (op == 0x525 || op == 0x50d || op == 0x524 || op == 0x52c || op == 0x52d) {
        void *region = *(void **)((char *)t + 0x30);
        tagCORSIG *first = WvmGetTypeSigOperand((Tuple *)region);
        tagCORSIG *second = WvmGetTypeSigOperand((Tuple *)*(void **)((char *)region + 4));
        if (!first) {
            sig = second;
        } else if (!second) {
            sig = first;
        } else if (WvmCorsigsAreSame(first, second)) {
            unsigned char *p = WvmCorsigSkipCMod(first);
            unsigned char c = *p;
            if (c == 0xf || c == 0x10)
                sig = first;
            else if (c == 0x45 && t->opcode == 0x52d)
                sig = WvmGetNativeIntSig(*(unsigned short *)((char *)t + 0x10) & 0xfff);
            else
                sig = second;
        } else {
            sig = first;
        }
    }
    return sig;
}
