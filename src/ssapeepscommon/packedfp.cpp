#include "ssa.h"

union tagYMMVALTYPE { unsigned char bytes[64]; unsigned int words[16]; };

extern "C" int __cdecl FMadd(double *, double *, double *, int);
extern "C" int __cdecl FMsub(double *, double *, double *, int);
extern "C" int __cdecl FMmul(double *, double *, double *, int);
extern "C" int __cdecl FMdiv(double *, double *, double *, int);
extern "C" int __cdecl FMrt_r4(float *, float *);

// Fold a packed floating-point operation on constants. The original dispatches
// on the opcode to one of the FM* helpers and loops over the packed elements;
// the exact opcode map and element loop are not reconstructed.
// @ 0x1021fbc0 open other: the opcode-to-FM*-helper dispatch and element loop are not reproduced
int __fastcall PpSsaPackedFpConstFold(Tuple *t, tagYMMVALTYPE *a, tagYMMVALTYPE *b, tagYMMVALTYPE *c)
{
    (void)t; (void)a; (void)b; (void)c;
    return 0;
}
