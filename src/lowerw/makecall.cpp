// Building a call instruction and recording its call descriptor.
#include "tuple.h"

struct tagCALLDESCR;
extern __declspec(thread) unsigned char tls_0[];
extern int tls_index;
extern void *g_10304a04;
extern Tuple *g_12438;
extern void __fastcall InsertBefore(Tuple *where, Tuple *t);

struct TlsState {
    char pad[0xdccc];
    int flags;
};

Tuple *__fastcall MakeCall(unsigned long opcode, TupleType type, Tuple *src, Tuple *extra,
                            unsigned char flags, void (__fastcall *insert)(Tuple *, Tuple *),
                            void *descr);

// @ 0x100ebe60 open other: the original builds a seven-argument MakeCall through a stack slot and homes the incoming opcode; no plain declaration reproduces the pushed argument order
Tuple *__fastcall WvmMakeCall(unsigned long opcode, TupleType type, Tuple *src, unsigned char flags,
                            tagCALLDESCR *descr)
{
    int *tls = *(int **)(*(char **)tls_index + 0x2c);
    TlsState *state = (TlsState *)((char *)tls + 0xdccc);
    state->flags |= 0x4000;
    Tuple *result = MakeCall(opcode, type, src, 0, flags, InsertBefore, descr);
    result->field_3c = (int)descr;
    return result;
}
