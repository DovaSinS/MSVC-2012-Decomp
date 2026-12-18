// Whether a symbol needs a single-successor airlock at the end of a block.
#include "tuple.h"
#include "sym.h"

struct tagBLOCK {
    char pad[0x20];
    Tuple *first;
};

// @ 0x1019dbe0 open schedule: the original loads the last tuple's kind first and tests the special opcode in a cold block; the plain build pairs the opcode and kind tests in one block, 51 bytes instead of 95
unsigned char __fastcall NColMdRequiresSingleSuccAirlock(tagSYM *sym, tagBLOCK *block)
{
    Tuple *t = (Tuple *)block->first->prev;
    for (;;) {
        unsigned kind = t->kind;
        if (kind == 0xf) {
            if (t->opcode == 0x550) {
                Tuple *x = t->src;
                if (x && x->kind == KIND_REG) {
                    tagSYM *reg = (tagSYM *)x->reg;
                    if (reg && sym->field_c == reg->field_c)
                        return 1;
                }
                return 0;
            }
            t = (Tuple *)t->prev;
            continue;
        }
        if ((1u << kind) & 0xa0000)
            return 1;
        return 0;
    }
}
