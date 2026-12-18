// Removing dead code around branches, returns and labels.
#include "fgopt_internal.h"

static inline int isBranchOp(unsigned op)
{
    return op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x10048c20 open other: instruction sequence and register allocation differ throughout
void __fastcall FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *f)
{
    Tuple *end = (Tuple *)f->graph->last->last;
    for (Tuple *t = f->graph->first->marker->next; t != end; t = t->next) {
        unsigned char k = t->kind;
        if (k == 0xf || k == 0x13 || (k == 0x11 && t->field_3c == 0 &&
                t->opcode != 0x54d && isBranchOp(t->opcode))) {
            FgRemoveDeadCodeAfterBranchOrReturn(f, t);
            if (t->opcode == 0x54e) {
                if (FgRemoveLabelIfUnused(t)) {
                    Tuple *p = Tuple::FindPrevInstr(t);
                    if (p) t = p;
                }
            } else if (t->opcode == 0x54c) {
                FgPretendToRemoveExitGoto(t);
            }
        } else if (k == 0x16) {
            if (FgRemoveLabelIfUnused(t)) {
                Tuple *p = Tuple::FindPrevInstr(t);
                if (p) t = p;
            }
        } else if (k == 0x1a && t->opcode == 0x59f) {
            if (!Tuple::FindNextInstrSegment(t)) {
                --tls_107fc;
                Tuple::Remove(t);
            }
        }
    }
}

// @ 0x100b4030 open other: instruction sequence and register allocation differ throughout
unsigned __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *f, Tuple *t)
{
    (void)f;
    int removed = 0;
    if (tls_123f4 == 0 && tls_dcf4 == 0)
        return 0;
    Tuple *n = t->next;
    while (n) {
        Tuple *nn = n->next;
        unsigned char k = n->kind;
        if (k == 0x11) {
            Tuple::RemoveBranch(n);
            removed = 1;
        } else if (k == 0x16) {
            if (n->opcode == 0x59f && !Tuple::FindNextInstrSegment(n)) {
                Tuple::Remove(n);
                --tls_107fc;
                removed = 1;
            }
        } else if (k == 0x12 || k == 0x13) {
            Tuple::Remove(n);
        } else if (k > 0x15 && k != 0x16) {
            int op = n->opcode;
            if (op != 0x56d && op != 0x57d) {
                if (tls_123f4) {
                    int *p = (int *)tls_850;
                    if ((p[0x388 / 4] & 4) == 0)
                        Tuple::Remove(n);
                }
            }
        }
        n = nn;
    }
    return removed;
}

void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *t);
