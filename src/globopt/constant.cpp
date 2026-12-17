// Constant-return block optimisation.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xde80];

// @ 0x101c3140 open other: the build simplifies the opcode range test and keeps the tuple argument in a different register
void GoptConstantReturnBlk(tagBLOCK *blk, tagFUNC *fn)
{
    Tuple *t = FindPrevLabelOrInstrBB(blk->first);
    if (!t)
        return;
    if (t->kind == 0x11 && t->field_3c == 0) {
        unsigned op = t->opcode;
        if (op != 0x54d && op > 0x5bb && op < 0x71d &&
            op != 0x627 && op != 0x63f && op != 0x6ae && op == 0x6af) {
            t = FindPrevLabelOrInstrBB(t);
            if (!t || t->kind != 0xf)
                return;
            Tuple *d = t->src;
            if (((1u << d->kind) & 0x180) == 0) {
                unsigned base = d->type.BaseType();
                if (base != 6 && base != 7 &&
                    !ItfKilledInRange(d, t->prev, blk->field_1c)) {
                    for (void *f = blk->field_8; f; f = *(void **)((char *)f + 4)) {
                        struct F {
                            void *next;
                            void *field_4;
                            void *field_8;
                            unsigned char pad[0x4c];
                        } *fp = (F *)f;
                        *(void **)&tls[0xde08] = *(void **)((char *)fp->field_8 + 0x54);
                        Tuple *r = MakeTmpUnary(0x510, t->type, d,
                                                Tuple::InsertAfter, t);
                        if (GoptCopyPropagation(r)) {
                            Tuple *s = r->src;
                            if (((1u << s->kind) & 0x180) != 0) {
                                Tuple::Free(r);
                                continue;
                            }
                        }
                        Tuple::Free(r);
                        tls[0xde5e] = 0;
                        return;
                    }
                }
            }
        }
    }
}
