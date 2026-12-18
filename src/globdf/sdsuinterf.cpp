// Global data-flow: does one SDSU operand chain interfere with definitions in a range?
#include "globopt.h"

int __fastcall GdfSDSUInterfHelper(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall ItfDefInRange(Tuple *first, Tuple *last, Tuple *other);

// The definition hanging off a symbol is read twice by the original, once for the test and once for the call.
struct tagSDSU {
    char field_0[0x18];
    Tuple *volatile def;
};

// @ 0x1016c350 exact
int __fastcall GdfSDSUInterfHelper(Tuple *a, Tuple *b, Tuple *c)
{
    for (Tuple *t = a->src; t; t = t->next) {
        unsigned bit = 1u << t->kind;
        if (!(bit & 0x180)) {
            int result;
            if (bit & 6) {
                tagSDSU *sym = (tagSDSU *)t->sym;
                if (sym->def) {
                    result = GdfSDSUInterfHelper(sym->def, b, c);
                } else {
                    result = (int)ItfDefInRange(b->next, c->prev, t);
                    if (result)
                        return 1;
                }
            } else {
                result = (int)ItfDefInRange(b->next, c->prev, t);
                if (result)
                    return 1;
            }
            if (result)
                return 1;
        }
    }
    return 0;
}
