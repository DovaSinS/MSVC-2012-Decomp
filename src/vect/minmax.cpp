// build: /O2
// Min/max statement creation in the vectoriser. The original was compiled for speed (the profile): `mov esp, ebp /
// pop ebp` epilogues copied into each exit.
#include "vect.h"

// The two memory references and their subscript lists are separate locals (VECT_GetSubscriptedMemref returns the
// reference and sets a Subscript pointer; VECT_MatchLeafs takes both): the frame is the original's 0x20 bytes.
// @ 0x101eae00 open 95% other: calls, opcode choice and tail right; left: the original pushes esi in the prologue (this build delays it past the first exit: frame 0x1c, the original 0x20) and keeps b20/b24 in [ebp-0x18]/[ebp-0x14]
bool __fastcall VECT_TryCreateMinMaxStmt(Tuple *t, QuestionInfo &b, Tuple *extra)
{
    unsigned char op = b.field_28;
    if (op < 3 || op > 6)
        return false;
    Tuple *base = t->src;
    Subscript *sub1, *sub2;
    Tuple *ref1 = VECT_GetSubscriptedMemref(base, sub1);
    Tuple *ref2 = VECT_GetSubscriptedMemref(base->next, sub2);
    Tuple *b20 = b.field_20, *b24 = b.field_24;
    Subscript *m = 0;
    bool direct = false;
    if (b24->kind == 6 && b.field_18 == 0) {
        m = (Subscript *)b.field_14->field_14;
        direct = VECT_MatchLeafs(b20, 0, ref1, sub1) && VECT_MatchLeafs(b24, m, ref2, sub2);
    }
    unsigned long which;
    if (direct) {
        which = (op == 6 || op == 4) ? 0x558 : 0x557;
    } else if (VECT_MatchLeafs(b20, 0, ref2, sub2) && VECT_MatchLeafs(b24, m, ref1, sub1)) {
        // The sources matched the other way round: the other opcode.
        which = (op == 6 || op == 4) ? 0x557 : 0x558;
    } else {
        return false;
    }
    // A defining SSA value with more than one real use stops it.
    Tuple *u = b.field_18;
    if (u && u->dst->kind == 2 && (u->dst->field_14 & 3) &&
        SsaCountRealUses((unsigned)u->dst->field_14 >> 2) != 1)
        return false;
    VECT_CreateMinMaxStmt(t, b, which, extra);
    return true;
}
