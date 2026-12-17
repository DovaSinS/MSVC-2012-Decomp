// Deciding whether to separate a dead trace.
#include "pogo.h"

// @ 0x10215e90 open other: scores a trace by walking its blocks and their branch targets, using the same opcode
// range test as PogoOptInitSeparation plus csize and a final 64-bit comparison; the exact scoring order is unknown.
int __fastcall PogoOptShouldSeparateDeadTrace(tagFUNC *func, tagTRACE *trace, unsigned maxDistance)
{
    int score = 0;
    bool sawDead = false;
    for (Tuple *t = (Tuple *)trace->firstLeaf; t; t = t->next) {
        if (t->kind == 0x1a) {
            Tuple *label = (Tuple *)t->src;
            if (!label)
                continue;
            unsigned short off = *(unsigned short *)&label->field_24;
            if (!off)
                continue;
            int distance = (int)maxDistance - off;
            if (distance < 0)
                distance = -distance;
            if (label->kind == 0x11) {
                if (label->field_3c == 0 && label->opcode != 0x54d &&
                    label->opcode > 0x5bb && label->opcode < 0x71d &&
                    label->opcode != 0x627 && label->opcode != 0x63f &&
                    label->opcode != 0x6ae && label->opcode == 0x6af) {
                    if (distance < 0x80)
                        score -= 3;
                } else if (distance < 0x80)
                    score -= 5;
            } else if (label->kind == 0x1d && (label->field_50 & 1))
                score -= 4;
            sawDead = true;
        } else if (t->flags & 1) {
            if (t->kind == 0x13)
                continue;
            if (t->kind == 0x11 && !(t->flags & 8) && Tuple::HasBranchLabel(t)) {
                Tuple *target = (Tuple *)t->src->field_24;
                unsigned short off = *(unsigned short *)&target->field_24;
                if (off) {
                    int distance = (int)maxDistance - off;
                    if (distance < 0)
                        distance = -distance;
                    score += (distance >= 0x80) ? 2 : 5;
                }
                for (Tuple *u = target->next; u; u = u->next) {
                    if (u->kind == 0x19 || u->kind == 0x16)
                        continue;
                    if (u->flags & 1)
                        score += csize(func, u);
                    if (u->kind == 0xf)
                        break;
                }
            } else
                score += csize(func, t);
        }
    }
    if (!sawDead)
        return 1;
    if (score > 0xa)
        return 0;
    return 1;
}
