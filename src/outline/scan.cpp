// Scanning the instruction list after outlining.
#include "fleet/tuple_s062.h"

struct tagFUNC;

int __fastcall OtlScanTuplist(tagFUNC *func, tagFUNC *func2, Tuple *list, unsigned long flags, int extra);

// @ 0x101df600 open frame: the original realigns the stack with `and esp,-8` in this wrapper; no source form found that emits it without extra prologue code
int __fastcall OtlScanTuplist(tagFUNC *func, tagFUNC *func2, Tuple *list, unsigned long flags)
{
    return OtlScanTuplist(func, func2, list, flags, 0);
}
