// msil.obj constant generators and RVA helpers.
#include "tuple.h"

struct tagCILMETASCOPE;
struct RVAMapStruct;

extern void *g_103fa184;
extern void *g_103fa16c;
extern int g_103fa170;

struct TlsState {
    char field_0[8];
    char field_8[0xdc98];
    int nullValue;
    char field_dc9c[0x129a8 - 0xdc9c];
    int constCache;
};
extern __declspec(thread) TlsState tls_state;

// @ 0x101fd5c0 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst0(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 0);
}

// @ 0x101fd600 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 1);
}

// @ 0x101fd640 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst2(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 2);
}

// @ 0x101fd680 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst3(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 3);
}

// @ 0x101fd6c0 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst4(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 4);
}

// @ 0x101fd700 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst5(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 5);
}

// @ 0x101fd740 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst6(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 6);
}

// @ 0x101fd780 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst7(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 7);
}

// @ 0x101fd7c0 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConst8(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, 8);
}

// @ 0x101fd800 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILGenConstM1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    if (tls_state.constCache)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103fa184, -1);
}

// @ 0x101feb60 open other: the original reads a thread-local through add eax,8 and passes TupleType through a push/mov stack slot
Tuple *__fastcall MSILLoadNull(Tuple *t)
{
    Tuple *old = t->prev;
    Tuple *r = Tuple::MakeIntConst(*(TupleType *)&tls_state.nullValue, 0);
    r->set_isGcPtrRef(1);
    r->prev = old;
    return r;
}
