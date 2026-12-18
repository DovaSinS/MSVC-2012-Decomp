// The scatter-gather symbol bits of the symbols tied to one symbol.
#include "fleet/tuple_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *next;                                      // 0xc
    tagSYM *field_10;                                  // 0x10
    char pad_14[0x10];
    int field_24;                                      // 0x24
    int field_28;                                      // 0x28
    char pad_2c[0x10];
    unsigned field_3c;                                 // 0x3c
};

// @ 0x1017a780 open schedule: the original keeps the null/same-symbol tests at the loop head and jumps back to them; c2 rotates the loop into a bottom test. The overlap logic matches; only block placement and branch polarity differ.
unsigned NColDdsGetSymBits(tagSYM *sym)
{
    unsigned bits = 0;
    tagSYM *s = sym->next;
    while (s && s != sym) {
        if (s->field_28 < sym->field_24 + sym->field_28 &&
            sym->field_28 < s->field_24 + s->field_28)
            bits |= s->field_3c;
        s = s->field_10;
    }
    return bits;
}
