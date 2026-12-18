// Lowering: the alignment to require for an operand.
#include "fleet/lower_main.h"

struct OperandAlignSym {
    char pad[0x30];
    unsigned char alignment;
};

// @ 0x100467d0 open regalloc: the original keeps the alignment result in esi across the allshl calls and returns it with mov eax,esi; every source form here keeps the result of the kind-6 path in eax and inverts the two bound branches
unsigned __fastcall LoGetCorrectOprAlignment(Tuple *t, unsigned align, unsigned maxAlign)
{
    unsigned result = align;
    unsigned char kind = t->kind;
    do {
        if (kind == 0)
            return 0;
        if (kind <= 3) {
            unsigned char n = ((OperandAlignSym *)t->sym)->alignment;
            if (n == 0)
                return 0;
            n--;
            if (result >= (unsigned)(1ULL << n)) {
                result = maxAlign;
                break;
            }
            return 0;
        }
        if (kind == 5) {
            result = 1;
            break;
        }
        if (kind != 6)
            return 0;
        unsigned char m = (unsigned char)t->field_3c;
        m--;
        result = (unsigned)(1ULL << m);
        if (result == 0)
            result = 1;
        if (result >= maxAlign)
            result = maxAlign;
    } while (0);
    return result;
}
