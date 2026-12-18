// Inserting security side effects and wrapping calls.
#include "fleet/bgi_s029.h"

// @ 0x101c7840 open frame: the original reserves the stack argument with push ecx and writes through ecx=esp to form the TupleType argument to MakeExcept; the build pushes the value directly and has a two-byte shorter prologue
void __fastcall InsertSecuritySideEffect(tagFUNC *fn, Tuple *t)
{
    Tuple *addr = (Tuple *)*(unsigned *)((char *)t + 0x34);
    Tuple *tmp = (Tuple *)*(unsigned *)((char *)addr + 0x10);
    TupleType argType = tmp->type;
    Tuple *e = MakeExcept(0x577, argType);
    *(unsigned char *)((char *)e + 0x3c) |= 2;
    AppendSrc(e, (Tuple *)*(unsigned *)((char *)t + 0x34));
    InsertAfter(t, e);
    Tuple *src = (Tuple *)*(unsigned *)((char *)t + 0x34);
    Tuple *b = (Tuple *)*(unsigned *)((char *)src + 0x24);
    SSSetPASIndex((tagSYMBOL *)*(unsigned *)((char *)b + 4), 1);
    src = (Tuple *)*(unsigned *)((char *)t + 0x34);
    src = (Tuple *)*(unsigned *)((char *)src + 0x24);
    *(unsigned char *)((char *)src + 0xa) |= 4;
}
