// The final per-call inline decision.
#include "fleet/tuple_s012.h"

struct tagCANDIDATES;
struct tagFUNC;
struct tagSYM {
    unsigned char kind;
    char pad_1[0x1f];
};

extern int NoCodeGenPass;
extern int PogoMasterFlag;
extern int PogoAllowInline(void *a, void *b);
extern int PogoAlwaysInline(tagSYM *s);
extern int IsReadDeterministic(tagSYM *s);
extern void MarkCalleesBottomupSafe(tagSYM *s);
extern int InlCallGraphDecision(tagSYM *s, tagCANDIDATES *c, int a, __int64 b);
extern int InlBadCandidate(tagFUNC *f, tagSYM *s, int cold);
extern int InlCanInlineDllImport(tagSYM *s, int deep);
extern void PogoPrint(int a, int b, int c, int d, int e);

struct TlsInline {
    char pad_0[0x858];
    void *buckets;
    char pad_85c[0xdcf4 - 0x858 - 4];
    int flag;
    char pad_dcf8[0xdd24 - 0xdcf4 - 4];
    void *entry;
    char pad_dd28[0xeadc - 0xdd24 - 4];
    int threshold;
    char pad_eadc[0xeba0 - 0xeadc - 4];
    void *counter;
    char pad_eba4[0x1073c - 0xeba0 - 4];
    int state;
};
extern __declspec(thread) TlsInline tls_dcf4;

// @ 0x1010bc30 open layout: 301 bytes of rare blocks were moved away; the decision chain does not match byte-exactly
int __fastcall ShouldInlineCallTuple(tagCANDIDATES *c, tagFUNC *f, int a, int b,
                                     long c2, unsigned char d, __int64 e)
{
    tagSYM *s = *(tagSYM **)((char *)*(void **)((char *)c + 4) + 0x30);
    if (s->kind != 4)
        s = *(tagSYM **)((char *)s + 0x24);
    tagSYM *entry = s;
    if (!tls_dcf4.flag || !*(void **)((char *)s + 0x58))
        return 0;
    if (!IsReadDeterministic(s))
        return 0;
    unsigned idx = *(unsigned *)((char *)s + 0x28) & 0x3ff;
    tagSYM *bucket = ((tagSYM **)tls_dcf4.buckets)[idx];
    if (bucket && *(tagSYM **)((char *)bucket + 4) == s) {
        if (*(unsigned char *)((char *)bucket + 0xc) & 1)
            return 0;
    }
    tagSYM *callee = *(tagSYM **)((char *)s + 0x58);
    MarkCalleesBottomupSafe(callee);
    if (tls_dcf4.entry && (*(int *)((char *)tls_dcf4.entry + 0x5c) & 0x8000000))
        return 0;
    if (tls_dcf4.state || PogoMasterFlag == 2)
        return 0;
    if (tls_dcf4.counter) {
        int allow = PogoAllowInline(c, f);
        if (!allow)
            return 0;
        *(int *)((char *)c + 0x1c) = allow;
        if (allow && InlBadCandidate(f, callee, allow))
            return 0;
    }
    if (PogoAlwaysInline(s))
        return 0;
    if (*(int *)((char *)s + 0x5c) & 0x2000)
        return 0;
    if (a > b)
        return 0;
    if (*(int *)((char *)s + 0x3b) & 0x400)
        return 0;
    if (!callee)
        return 0;
    if (tls_dcf4.threshold <= 0x11170 && InlCallGraphDecision(callee, c, a, e))
        return 1;
    if (tls_dcf4.threshold > 0x88b8)
        return 0;
    if (c2 < *(short *)((char *)s + 0x60) || *(short *)((char *)s + 0x60) <= 0x28)
        return 0;
    if (!InlCanInlineDllImport(s, 1))
        return 0;
    (void)d;
    (void)entry;
    return 1;
}
