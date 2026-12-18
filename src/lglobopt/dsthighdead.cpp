// Computing the high dead bits of a tuple's destination.
#include "tuple.h"

extern __declspec(thread) int tls_index;
struct DeadNode {
    DeadNode *next;
    Tuple *field_4;
    Tuple *field_8;
};
extern __declspec(thread) DeadNode **tls_ed10;
extern __declspec(thread) unsigned char *tls_ed14;

unsigned __fastcall LmdComputeSrcHighDead(Tuple *, Tuple *);

// @ 0x101994b0 open layout: the profile moves the loop-advance test and the cached-value return into the cold area, with an inverted je/jmp pair that plain source does not produce
unsigned __fastcall LgoGetDstHighDead(Tuple *t)
{
    unsigned idx = (unsigned)t->field_14 >> 2;
    if (*(unsigned char volatile *)&tls_ed14[idx] == 0xff) {
        unsigned result = 0x40;
        DeadNode *p = tls_ed10[idx];
        while (p) {
            unsigned d = LmdComputeSrcHighDead(p->field_8, p->field_4);
            if (result >= d)
                result = d;
            if (!result)
                break;
            p = p->next;
        }
        tls_ed14[idx] = (unsigned char)result;
        return result;
    }
    return tls_ed14[idx];
}
