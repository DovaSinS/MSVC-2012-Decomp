// Initialise per-function unrolling state, then optionally switch Pogo's mode.
#include "tuple.h"

struct tagLOOP;

struct tagFUNC {
    char pad[0xc];
    tagLOOP *loop;                                  // 0xc
};

void __fastcall LurIntermediateInterfInfo(tagLOOP *loop);
void __fastcall LurBlockMoveInit(tagLOOP *loop);
void __fastcall LurNullOutIvInformation(tagLOOP *loop);
void __fastcall SsaColor(tagFUNC *func);
void __fastcall LurClearVisited(tagFUNC *func);
void __fastcall PogoEngageProbabilityMode(tagFUNC *func, int mode);

extern __declspec(thread) int tls_1073c;

// @ 0x10178f40 forced 0,2,1
void __fastcall LurInitUnroll(tagFUNC *func)
{
    LurIntermediateInterfInfo(func->loop);
    LurBlockMoveInit(func->loop);
    LurNullOutIvInformation(func->loop);
    SsaColor(func);
    LurClearVisited(func);
    if (tls_1073c != 2)
        return;
    else
        PogoEngageProbabilityMode(func, 0);
}
