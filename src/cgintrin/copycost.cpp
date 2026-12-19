#include "tuple.h"

extern __declspec(thread) int tls_dd08;
int CgiAllUsesCompareWithZero(Tuple *, int, int *);

// @ 0x101aecb0 open frame: even with /Oy- the constant return omits the original ebp frame
int CgiGcpuMemcpyAlignedStringWorthIt(Tuple *, Tuple *[], int, unsigned __int64, int)
{
    return 0;
}

// @ 0x101af0e0 forced 0,1,3,2
int CgiGcpuMemcpyToLoopWorthIt(Tuple *, Tuple *[], int count, unsigned __int64, int, int)
{
    if (tls_dd08)
        return (unsigned)count - 2 <= 2;
    return 0;
}

// Count full eight-byte transfers and one transfer per remaining power of two.
// @ 0x1014e870 open regalloc: the low remainder stays in esi instead of edi and the last two additions regroup
unsigned __int64 CgiEstimateUnrolledCount(unsigned __int64 bytes, unsigned __int64)
{
    unsigned __int64 count = bytes / 8;
    bytes %= 8;
    count += bytes / 4;
    bytes %= 4;
    count += bytes / 2;
    bytes %= 2;
    count += bytes;
    return count;
}

// @ 0x1014e820 open regalloc: the build compares kind in memory instead of using al and reloading the operand through ecx
int CgiCanReturnDifference(Tuple *value, int *result)
{
    Tuple *use = Tuple::FindUse(value, 0);
    if (!use || use->opcode != 0x32)
        return 0;
    Tuple *rhs = use->src->next;
    if (rhs->kind != 7 || rhs->field_28 || rhs->field_2c)
        return 0;
    if (!CgiAllUsesCompareWithZero(value, 0, result))
        return 0;
    return 1;
}
