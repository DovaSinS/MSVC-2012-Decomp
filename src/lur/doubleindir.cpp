// LurIsDoubleIndirLoad: recognise an indirect load through another indirect load.

#include "lur.h"
#include "sym.h"

extern "C" const unsigned char RegAttrib[];

int __fastcall LurIsDoubleIndirLoad(tagLOOP *loop, Tuple *t);
int __fastcall LurInvariantTree(tagLOOP *loop, Tuple *t, int flag);
int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);

struct DISym { char pad_0[8]; unsigned char byte_8; };
struct DIInfo { char pad_0[0x24]; void *field_24; char pad_28[4]; void *field_2c; };

// layout: the recursion, opcode chain and register-attribute test are complete, but the build shares the
// return-true/false epilogues and places the cold 0x528 block differently; the profiled original also moves that
// block away and keeps the first operand in ebx rather than esi.
// @ 0x100882d0 open layout: the build shares the return epilogues and places the cold 0x528 block differently
int __fastcall LurIsDoubleIndirLoad(tagLOOP *loop, Tuple *t)
{
    if (((1u << t->kind) & 6) == 0 || !t->sym)
        return 0;
    Tuple *s = (Tuple *)((DIInfo *)t->sym)->field_24;
    if (!s)
        return 0;
    unsigned op = s->opcode;
    if (op == 0x510 || op == 0x52c || op == 0x52d) {
        Tuple *n = s->src;
        if (!n)
            return 0;
        if (LurIsDoubleIndirLoad(loop, n))
            return 1;
        s = n->next;
    } else if (op != 0x528) {
        return 0;
    }
    Tuple *d = s->src;
    if (!d || d->kind != 6)
        return 0;
    Tuple *e = d->src;
    if (!e || ((1u << e->kind) & 6) == 0 || !((DIInfo *)e->sym)->field_24)
        return 0;
    if (!LurInvariantTree(loop, d, 0))
        return 0;
    if (e->kind == 1) {
        Tuple *x = (Tuple *)((DIInfo *)e->sym)->field_2c;
        if (x && ((DISym *)x)->byte_8 == 1) {
            Tuple *r = (Tuple *)((DIInfo *)e->sym)->field_24;
            if (r && r->sym && !(RegAttrib[((tagSYM *)r->sym)->field_20 & 0xff] & 4))
                return 1;
            return 0;
        }
        return LurIsInstrInLoop(loop, e) ? 0 : 1;
    }
    return 0;
}
