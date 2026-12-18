// Building the value a loop's induction variable starts from.
#include "tuple.h"

struct tagLOOP;
unsigned char __fastcall GoptCopyPropagation(Tuple *t);

struct LoopInfo {
    char pad[0x50];
    int value;
};
struct Loop {
    char pad[0x10];
    LoopInfo *info;
};

struct LoopState {
    char pad[0xde00];
    int initValue;
};
extern __declspec(thread) LoopState tls_8;

// @ 0x101597f0 open regalloc: the original computes the TLS pointer in ecx with add ecx,8 and reloads loop->info into eax; the build keeps it in esi and uses edx as the TLS pointer.
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop)
{
    Tuple *block = Tuple::MakeBlock();
    Tuple *u = Tuple::MakeUnary(0x510, t->type, t, t, Tuple::InsertListAfter, block);
    tls_8.initValue = ((Loop *)loop)->info->value;
    GoptCopyPropagation(u);
    Tuple *copy = Tuple::Copy(u->src, 0);
    Tuple::Free(block);
    Tuple::Free(u);
    return copy;
}
