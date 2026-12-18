// interf.obj: create a dummy global definition for a symbol.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ec80;
char *getmem(unsigned pool, unsigned size);

Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, unsigned a, unsigned b,
                            unsigned c, unsigned d, unsigned e);
Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);

struct DummyNode { void *head; Tuple *def; };

// @ 0x10052120 open other: the makers' by-value TupleType and insert callbacks need the compiler's exact frame
void __fastcall CreateDummyGlobalDef(tagSYM *sym, Tuple *t)
{
    TupleType type;
    type.bits = (unsigned)sym->field_0;
    Tuple *indir = MakeIndir(0x504, type, sym, 0xff, 0, 0, 0, (unsigned)sym);
    Tuple *s = MakeSym(0x4fd, type, sym);
    Tuple *unary = MakeUnary(0x510, type, s, indir, Tuple::InsertAfter, 0);
    *(unsigned char *)((char *)unary + 0x25) = 1;
    DummyNode *node = (DummyNode *)getmem(8, 8);
    node->def = unary;
    node->head = tls_ec80;
    tls_ec80 = node;
}
