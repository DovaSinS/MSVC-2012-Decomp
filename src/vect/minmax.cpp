// Min/max statement creation in the vectoriser.
#include "vect.h"

// @ 0x101eae00 open other: the original spills two pointers into [ebp-0x18] and [ebp-0x14], the build keeps them in registers
bool __fastcall VECT_TryCreateMinMaxStmt(Tuple *t, QuestionInfo &b, Tuple *extra)
{
    unsigned char op = b.field_28;
    if (op < 3 || op > 6)
        return false;
    Tuple *base = t->src;
    Subscript sub1, sub2;
    VECT_GetSubscriptedMemref(base, sub1);
    VECT_GetSubscriptedMemref(base->next, sub2);
    Tuple *b20 = b.field_20, *b24 = b.field_24;
    Tuple *m = 0;
    if (b24->kind == 6 && b.field_1c == 0) {
        m = (Tuple *)b.field_14->dst;
        if (VECT_MatchLeafs(b20, (Subscript *)0, &sub1) &&
            VECT_MatchLeafs(b24, (Subscript *)m, &sub2)) {
            unsigned long which = (op == 6) ? 0x558 : (op == 4 ? 0x557 : 0x558);
            Tuple *u = b.field_18;
            if (!u || u->dst->kind != 2 || (u->dst->field_14 & 3) == 0 ||
                SsaCountRealUses(u->dst->field_14 >> 2) != 1)
                return false;
            VECT_CreateMinMaxStmt(t, b, which, extra);
            return true;
        }
    }
    if (VECT_MatchLeafs(b20, (Subscript *)0, &sub2) &&
        VECT_MatchLeafs(b24, (Subscript *)m, &sub1)) {
        unsigned long which = (op == 6) ? 0x558 : ((op == 4) ? 0x557 : 0x558);
        Tuple *u = b.field_18;
        if (!u || u->dst->kind != 2 || (u->dst->field_14 & 3) == 0 ||
            SsaCountRealUses(u->dst->field_14 >> 2) != 1)
            return false;
        VECT_CreateMinMaxStmt(t, b, which, extra);
        return true;
    }
    return false;
}
