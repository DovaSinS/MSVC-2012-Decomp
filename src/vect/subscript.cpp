// Subscripted-memory recognition in the vectoriser.
#include "vect.h"

Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub);

struct VectSym {
    char field_0[0x18];
    Tuple *field_18;
};

// @ 0x101b2c90 open schedule: the original stores the out-parameter after loading src; the build stores it before
Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub)
{
    if (((1 << t->kind) & 6) != 0) {
        VectSym *sym = (VectSym *)t->sym;
        Tuple *m = sym->field_18;
        if (m && m->opcode == 0x512) {
            sub = (Subscript *)m->field_14;
            return m->src;
        }
    }
    sub = 0;
    return t;
}
