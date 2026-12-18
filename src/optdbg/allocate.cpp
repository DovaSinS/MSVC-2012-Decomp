// Pooled Allocate helpers (optdbg.obj).
// build: /EHs-c-
#include "fleet/optdbg_s038.h"

template <int Pool, class T, class A, class B>
T *Allocate(A &&func, B &&syms)
{
    char *mem = getmem(Pool, sizeof(T));
    if (!mem) {
        T *result = 0;
        return result;
    }
    return new (mem) T(func, syms);
}

// @ 0x101daa40 open frame: the compiler drops the push ecx/pop ecx pair and the jmp-over-xor block that the original has

template <int Pool, class T, class A, class B, class C>
T *Allocate(A &&a, B &&b, C &&c)
{
    char *mem = getmem(Pool, sizeof(T));
    if (!mem)
        return 0;
    return new (mem) T(a, b, c);
}

// @ 0x101daa00 open frame: the original saves ecx on entry and jumps over an xor eax,eax on the return path, this build drops both
template OptDbg::SymDefRangeInfo *Allocate<8, OptDbg::SymDefRangeInfo,
    const char *&, unsigned long &, CV_LVARFLAGS &>(
    const char *&, unsigned long &, CV_LVARFLAGS &);
template OptDbg::CDbgInfoGenerator *Allocate<8, OptDbg::CDbgInfoGenerator,
    tagFUNC *&, DebugInfoClasses::DebugSOptimizedCodeSymbols *const>(
    tagFUNC *&, DebugInfoClasses::DebugSOptimizedCodeSymbols *const &&);
