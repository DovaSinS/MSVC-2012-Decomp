// Recognising a call instruction that is the root of an expression.
#include "tuple.h"

struct CallSym { char pad_0[8]; unsigned char field_8; char pad_9[2]; unsigned char field_b; char pad_c[0xc]; void *field_18; };

// @ 0x101a2780 open layout: the original moves the 0x12/0xdf opcode test into a cold block; the build keeps it inline
unsigned char __fastcall GoptIsExpressionRootCallInstruction(Tuple *t)
{
    unsigned char found = 0;
    Tuple *d = t->dst;
    if (d) {
        unsigned char k = d->kind;
        if (((1u << k) & 6) != 0) {
            CallSym *sym = (CallSym *)d->sym;
            if (sym->field_8 == 3 && ((1u << k) & 6) != 0 && !sym->field_18 &&
                (sym->field_b & 4) != 0) {
                Tuple *s = t->src;
                d = s->dst;
                while (d) {
                    k = d->kind;
                    if (((1u << k) & 6) != 0) {
                        sym = (CallSym *)d->sym;
                        if (sym->field_18) {
                            Tuple *p = (Tuple *)sym->field_18;
                            if (p->opcode == 0x524 ||
                                (p->kind == 0x12 && p->field_48 == 0xdf)) {
                                found = 1;
                                break;
                            }
                        }
                    }
                    d = d->next;
                }
            }
        }
    }
    return found;
}
