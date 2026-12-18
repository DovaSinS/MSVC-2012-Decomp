// MSIL byte-code readers: turn immediate operands into literal tuples.
#include "msil.h"

struct FlagStruct { char pad[0x129a8]; unsigned field; };
struct Wrapper { __int64 pad; FlagStruct flags; };
extern __declspec(thread) Wrapper tls_wrapper;
struct s_realt { double value; };
extern void *g_rva_head;

// The thread block's state struct starts at +8 in the block; materialising its
// address in a local keeps the compiler's add of 8 separate from the field offset.
struct TlsState {
    char pad0[0xdc98];
    int nullValue;                                    // +0xdc98
    char pad1[0x129a8 - 0xdc9c];
    int constCache;                                   // +0x129a8
};
extern __declspec(thread) unsigned char tls_0[0x129b0];

// @ 0x10200650 open
// frame: original accesses TLS as `add eax,8; cmp [eax+0x129a8]`; ours emits a single `cmp [eax+0x129b0]`.
Tuple *__fastcall MSILReadU4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    if (tls_wrapper.flags.field != 0)
        return 0;
    unsigned value = *(unsigned *)*pp;
    Tuple *t = Tuple::MakeIntConst(g_103fa1a4.type, value);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffa90 open
// frame: same TLS access difference as 0x10200650.
Tuple *__fastcall MSILReadI1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    if (tls_wrapper.flags.field != 0)
        return 0;
    signed char value = *(signed char *)*pp;
    Tuple *t = Tuple::MakeIntConst(g_103fa184.type, value);
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x102005b0 exact
Tuple *__fastcall MSILReadU1(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa1a4.type, **pp);
    // The byte is consumed even when no tuple is made.
    *counter -= 1;
    *pp += 1;
    return t;
}

// @ 0x101ffae0 exact
Tuple *__fastcall MSILReadI4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa184.type, *(int *)*pp);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x101ffb30 exact
Tuple *__fastcall MSILReadI8(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa190.type, *(__int64 *)*pp);
    *counter -= 8;
    *pp += 8;
    return t;
}

// @ 0x10200600 exact
Tuple *__fastcall MSILReadU2(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    TlsState *state = (TlsState *)(tls_0 + 8);
    Tuple *t = 0;
    if (!state->constCache)
        t = Tuple::MakeIntConst(g_103fa1a4.type, *(unsigned short *)*pp);
    *counter -= 2;
    *pp += 2;
    return t;
}

extern Tuple *__fastcall MSILMakeSymTupleFromToken(tagCILMETASCOPE *, unsigned long);
extern unsigned __fastcall IMetaGetRVA(tagCILMETASCOPE *, unsigned long);
extern void __fastcall MSILAddRVA(unsigned long, int);
extern s_realt *__fastcall FMr4_rt(s_realt *, float *);
extern s_realt *__fastcall FMr8_rt(s_realt *, double *);

// @ 0x10200550 open
// frame: original uses `add eax,8; cmp [eax+0x129a8]` for TLS; ours cannot reproduce that offset.
Tuple *__fastcall MSILReadToken(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    unsigned long token = *(unsigned long *)*pp;
    Tuple *t = 0;
    if (tls_wrapper.flags.field != 0) {
        unsigned rva = IMetaGetRVA(scope, token);
        if (rva)
            MSILAddRVA(rva, token);
    } else {
        t = MSILMakeSymTupleFromToken(scope, token);
    }
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x10200460 open
// frame: same TLS access difference as 0x10200650.
Tuple *__fastcall MSILReadRVA(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    unsigned long token = *(unsigned long *)*pp;
    Tuple *t = 0;
    if (tls_wrapper.flags.field == 0) {
        unsigned rva = IMetaGetRVA(scope, token);
        if (rva) {
            MSILAddRVA(rva, token);
        } else {
            tagSYMBOL *sym = (tagSYMBOL *)g_rva_head;
            if (sym)
                t = Tuple::MakeUserAddr(sym);
        }
    }
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x10200360 open
// frame: same TLS access difference as 0x10200650; also uses a security cookie.
Tuple *__fastcall MSILReadR4(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    if (tls_wrapper.flags.field != 0)
        return 0;
    float value = *(float *)*pp;
    s_realt real;
    FMr4_rt(&real, &value);
    Tuple *t = Tuple::MakeFloatConst(g_103fa194.type, &real);
    *counter -= 4;
    *pp += 4;
    return t;
}

// @ 0x102003e0 open
// frame: same TLS access difference as 0x10200650; also uses a security cookie.
Tuple *__fastcall MSILReadR8(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    if (tls_wrapper.flags.field != 0)
        return 0;
    double value = *(double *)*pp;
    s_realt real;
    FMr8_rt(&real, &value);
    Tuple *t = Tuple::MakeFloatConst(g_103fa198.type, &real);
    *counter -= 8;
    *pp += 8;
    return t;
}

// @ 0x102004d0 open
// frame: same TLS access difference as 0x10200650.
Tuple *__fastcall MSILReadSwitch(tagCILMETASCOPE *scope, unsigned char **pp, unsigned int *counter)
{
    unsigned count = *(unsigned *)*pp;
    *counter -= 4;
    *pp += 4;
    Tuple *head = 0, *tail = 0;
    for (unsigned i = 0; i < count; i++) {
        Tuple *t = MSILReadI4(scope, pp, counter);
        if (tail)
            *(Tuple **)((char *)tail + 4) = t;
        else
            head = t;
        tail = t;
    }
    return head;
}
