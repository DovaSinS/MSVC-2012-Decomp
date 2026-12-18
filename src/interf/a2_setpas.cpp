// interf.obj: PAS index numbers for the tuples of a WPA phase.
#include "internal.h"

enum WPA_PHASE { WPAP_BEGIN };

Tuple *__fastcall EhFuncletTuples(Tuple *t);
void __fastcall WpaBUEnterTupList(Tuple *t, WPA_PHASE phase);

// @ 0x10098ec0 open layout: same instructions except the original copies the loop-head null test (test eax,eax / je) onto the sources path and puts the two call blocks before the loop head (profile order); a for-pass, do-while, array and flag variants all keep the shared head
void __fastcall ItfWPASetPasIndexTupList(Tuple *list, WPA_PHASE phase)
{
    for (Tuple *t = list; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x555:
            ItfWPASetPasIndexTupList((Tuple *)t->field_3c, phase);
            break;
        case 0x579:
            WpaBUEnterTupList(EhFuncletTuples(t), phase);
            break;
        default: {
            // the first register leaf of the destinations, then of the sources
            Tuple *leaf = t->dst;
            int pass = 0;
            for (;;) {
                while (leaf) {
                    if (leaf->kind == 6) {
                        leaf->field_28 = 1;
                        break;
                    }
                    leaf = leaf->next;
                }
                if (pass++)
                    break;
                leaf = t->src;
            }
        }
        }
    }
}
