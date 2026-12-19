// build: ltcg /Ob1
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };
int WpaTupCanBeRestrictSym(Tuple *);
Tuple *WpaBUFindDef(Tuple *, Tuple *);
int WpaSymIsGlobal(tagSYM *);
int WpaSymIsRestrict(tagSYM *, int);
void WpaSetSymNoRestrict(tagSYM *, WPA_PHASE);

// The linked call omits the unused tuple argument (see restrict.cpp).
void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

// @ 0x10101b60 forced 0,5,6,1,2,8,3,4,7
void WpaBUSetNotRestrictAddrExprChain(Tuple *use, Tuple *operand, WPA_PHASE phase)
{
    if (!operand)
        return;
    if (WpaTupCanBeRestrictSym(operand)) {
        WpaBottomUpSetSymNoRestrict(operand->sym, use, phase);
        return;
    }
    Tuple *def = WpaBUFindDef(use, operand);
    if (!def)
        return;
    switch (def->opcode) {
    case 0x52c:
    case 0x52d:
        WpaBUSetNotRestrictAddrExprChain(use, def->src, phase);
        WpaBUSetNotRestrictAddrExprChain(use, def->src->next, phase);
        break;
    }
}
