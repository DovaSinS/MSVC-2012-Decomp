// Lifetime count of a callee in an inline candidate.
#include "fleet/tuple_s012.h"

struct tagSYMBOL;

struct TlsState {
    char pad_dcf4[0xdcf4];
    int flag;
    char pad_eb6c[0xeb6c - 0xdcf4 - 4];
    unsigned char byte_eb6c;
};
extern __declspec(thread) TlsState tls_dcf4;

extern int NoCodeGenPass;
extern tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
extern bool __fastcall IsReadDeterministic(tagSYMBOL *s);
extern int __fastcall SSGetIsExpanding(tagSYMBOL *s);

// @ 0x101c9db0 open regalloc: the build computes the TLS base before the call; the original after
unsigned char __fastcall InlGetCalleeMaxLifeTimes(Tuple *t)
{
    TlsState *p = &tls_dcf4;
    tagSYMBOL *s = GetCandidateEntry(t);
    if (!s || !p->flag || !*(int *)((char *)s + 0x58))
        return p->byte_eb6c;
    if (!IsReadDeterministic(s) && NoCodeGenPass && !SSGetIsExpanding(s))
        return *(unsigned char *)((char *)*(void **)((char *)s + 0x58) + 0xf2);
    return p->byte_eb6c;
}
