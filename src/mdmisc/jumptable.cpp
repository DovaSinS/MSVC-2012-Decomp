// Removal of jump-table code from the instruction stream.
#include "tuple.h"

void __fastcall MdmDeleteTmpVarDef(tagSYM *, Tuple *, int);

// @ 0x10184d50 forced 0,6,1,5,7/2,3,4
void __fastcall MdmRemoveJumpTableCode(Tuple *fn)
{
    for (Tuple *t = fn->src; t; t = t->next) {
        if (t->kind == 1) {
            Tuple *sub = (Tuple *)t->sym;
            if ((unsigned char)sub->opcode == 3 && sub->prev == 0) {
                MdmDeleteTmpVarDef((tagSYM *)sub, fn, fn->field_44 != 0);
            }
        }
    }
}
