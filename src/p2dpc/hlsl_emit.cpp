// HLSL emitter helpers from p2dpc.obj.
#include "p2dpc.h"

// @ 0x102323e0 open regalloc: the original saves ecx in the prologue; no local formulation under /O1 reproduces it
void DPCCodeEmitter::GenReadDouble(Tuple *a, Tuple *b)
{
    GenDoubleUse(a, 1);
    text.Append(g_10019430);
    GenMemResourceLoad(b, 0, 0);
    text.Append(g_1003afdc);
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
    GenDoubleUse(a, 0);
    text.Append(g_10019430);
    GenMemResourceLoad(b, 1, 0);
    text.Append(g_1003afdc);
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}
