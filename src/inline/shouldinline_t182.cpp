// ShouldInlineInlinee: the decision whether a candidate call is worth inlining.
#include "fleet/tuple_s012.h"

struct tagSYM;
struct tagSYMBOL;
struct Candidate;

extern int __fastcall InDPStubProcessing();
extern tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
extern unsigned char __fastcall SSGetEEAlwaysPartialInline(tagSYM *s);
extern int __fastcall InlAllocaRelatedChecks(tagSYM *s, tagSYMBOL *entry, int bit, int a, int b);
extern unsigned char __fastcall InlArgumentsTypeMatch(Candidate *callee, void *callerArgs);
extern unsigned char __fastcall IsReadDeterministic(Candidate *s);
extern int __fastcall FPMPrecisionsMatch(tagFUNC *f, Tuple *t);
extern int __fastcall InlineeIsTooBig(tagFUNC *f, Tuple *t);
extern int __fastcall PogoShouldAbortInline(tagFUNC *f);
extern void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, const char *msg);

extern int NoCodeGenPass;
extern const char g_100281f4[];
extern const char g_10028204[];
extern const char g_10028214[];
extern const char g_1002821c[];

struct tagFUNC {
    tagSYM *sym;                                  // +0
    int field_4;                                  // +4
    char pad_8[0x18];
    int flags_20;                                 // +0x20
    char pad_24[0xe4 - 0x24];
    unsigned flags_e4;                            // +0xe4
};

struct Candidate {
    char pad_0[4];
    Candidate *field_4;                           // +4
    char pad_8[4];
    unsigned char kind;                           // +0xc
    char pad_d[3];
    unsigned field_10;                            // +0x10
    char pad_14[4];
    Candidate *field_18;                          // +0x18
    char pad_1c[8];
    Candidate *field_24;                          // +0x24
    void *field_28;                               // +0x28
    char pad_2c[0x58 - 0x2c];
    void *field_58;                               // +0x58
    unsigned field_5c;                            // +0x5c
};

struct TlsState {
    char pad_0[0x858];
    void *table[1];                               // +0x858: entry table, indexed by candidate & 0x3ff
    char pad_85c[0xdcf4 - 0x85c];
    int flag_dcf4;                                // +0xdcf4
    char pad_dcf8[0xead8 - 0xdcf8];
    int field_ead8;                               // +0xead8
    int field_eadc;                               // +0xeadc
    char pad_eae0[0xeba8 - 0xeae0];
    void *field_eba8;                             // +0xeba8
    char pad_ebac[0x1073c - 0xebac];
    int mode_1073c;                               // +0x1073c
};
extern __declspec(thread) TlsState tls_state;
extern int tls_index;

// @ 0x10094bc0 open layout: reconstructed from the disassembly; block order differs (profiled split function)
int __fastcall ShouldInlineInlinee(tagFUNC *caller, tagFUNC *callee, Tuple *call, Tuple *entry,
                                    long *cost, int flags, int extra)
{
    if (InDPStubProcessing())
        return 1;

    tagSYMBOL *cand = GetCandidateEntry(call);
    tagSYM *sym = caller->sym;
    if (SSGetEEAlwaysPartialInline(sym))
        return 0;
    if (InlAllocaRelatedChecks(sym, cand, (caller->flags_e4 >> 12) & 1, flags, extra))
        return 0;

    Candidate *e = (Candidate *)*(void **)((char *)callee + 0x30);
    Candidate *chain = e ? e->field_4 : 0;
    Tuple *args = (Tuple *)*(void **)((char *)entry + 0x2c);
    if (callee->field_4) {
        if (NoCodeGenPass && InlineeIsTooBig(caller, entry)) {
            *cost += tls_state.field_ead8;
            tls_state.field_eadc -= tls_state.field_ead8;
            return 0;
        }
        if (PogoShouldAbortInline(caller))
            return 0;
    }

    for (; chain; chain = chain->field_4) {
        unsigned bits = (1u << chain->kind) & 6;
        if (!bits)
            goto checkKind10;
        Candidate *x = chain->field_24;
        if (!x || !x->field_18)
            goto checkKind10;
        x = x->field_18;
        if (x->field_10 == 0x50d) {
            if (!args)
                return 0;
            if (!InlArgumentsTypeMatch(chain, args))
                return 0;
            args = (Tuple *)args->next;
            chain = chain->field_4;
            continue;
        }
        if (x->field_10 == 0x524)
            goto checkFPM;
checkKind10:
        if (!chain)
            return 0;
        if ((chain->field_10 & 0x1f000) == 0x5000)
            return 0;
        if ((chain->field_10 & 0xfff) == 8)
            goto checkFPM;
        return 0;
    }

checkFPM:
    if (!caller->sym)
        return 0;
    if (!(caller->flags_e4 & 2))
        if (!FPMPrecisionsMatch(caller, entry))
            return 0;

    Candidate *c = (Candidate *)cand;
    for (;;) {
        if (c->field_5c & 0x2000)
            return 0;
        if (*(int *)((char *)caller + 0x20) & 0x10000000)
            return 0;
        if (tls_state.mode_1073c == 2)
            return 0;
        if (!tls_state.flag_dcf4)
            return 0;
        if (!c->field_58)
            return 0;
        if (!IsReadDeterministic(c))
            return 0;

        int idx = *(int *)c->field_28 & 0x3ff;
        Candidate *ev = (Candidate *)tls_state.table[idx];
        if (!ev)
            return 0;
        if (ev->field_4 != c)
            return 0;
        if (ev->kind & 1)
            return 0;

        if (!tls_state.flag_dcf4)
            return 0;
        if (!(caller->flags_20 & 0x200000))
            return 0;
        if (callee->flags_e4 & 0x80) {
            if (tls_state.mode_1073c != 2)
                return 0;
            PogoInlineWarn(caller, entry, g_10028214);
            return 0;
        }
        if (tls_state.mode_1073c != 0)
            return 0;
        if (c->field_5c & 0x2000)
            return 0;
        if (tls_state.field_eba8)
            return 0;
        return 1;
    }
}
