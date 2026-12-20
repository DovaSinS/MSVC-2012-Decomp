// build: ltcg /Ob1
#include "memory_args.h"

// In this standalone LTCG link the thread state starts at +0x10.
struct LoopState {
    char field_10[0xdd08 - 0x10];
    int enableLoops;
};
extern __declspec(thread) LoopState tls_10;
int CgiBlkMovToCallLegal(Tuple *, Tuple *[]);

// @ 0x101af070 open 93% regalloc: keeps t in esi across the fill check instead of keeping it in ecx
int CgiGcpuBlkInitOrMovToCallWorthIt(Tuple *t, Tuple *args[], int, int allowCall)
{
    if (!allowCall)
        return 0;
    if (t->intrinsic == 0x97) {
        Tuple *fill = args[1];
        if (fill->kind == 7 && !fill->value)
            return 1;
        return t->elementSize == 1;
    }
    return CgiBlkMovToCallLegal(t, args) != 0;
}

// @ 0x101af000 forced 0,1,7,8,2,4,6,5,3~
int CgiGcpuBlkInitOrMovToLoopWorthIt(Tuple *t, Tuple *args[], int count,
                                    unsigned __int64, int alignment, int allowCall)
{
    if (!tls_10.enableLoops || (unsigned)count - 2 > 1)
        return 0;
    if (args[1]->kind == 7 || args[1]->size == 8) {
        if (alignment == 8)
            return 1;
        return !CgiGcpuBlkInitOrMovToCallWorthIt(t, args, alignment, allowCall);
    }
    return 0;
}
