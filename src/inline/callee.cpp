// Register-preservation information about a callee.
#include "fleet/tuple_s012.h"

struct tagSYMBOL;

struct TlsState {
    char pad_dcf4[0xdcf4];
    int flag;
    char pad_eb68[0xeb68 - 0xdcf4 - 4];
    unsigned char byte_eb68;
};
extern __declspec(thread) TlsState tls_dcf4;

extern int NoCodeGenPass;
extern tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
extern bool __fastcall IsReadDeterministic(tagSYMBOL *s);
extern int __fastcall SSGetIsExpanding(tagSYMBOL *s);

// @ 0x101c9e20 open regalloc: the original loads the TLS base after the call into ebx; the build loads it before into edi
unsigned char __fastcall InlGetCalleeRegPres(Tuple *t)
{
    tagSYMBOL *s = GetCandidateEntry(t);
    TlsState *p = &tls_dcf4;
    if (!s || !p->flag || !*(int *)((char *)s + 0x58))
        return p->byte_eb68;
    if (!IsReadDeterministic(s) && NoCodeGenPass && !SSGetIsExpanding(s))
        return *(unsigned char *)((char *)*(void **)((char *)s + 0x58) + 0xf1);
    return p->byte_eb68;
}
