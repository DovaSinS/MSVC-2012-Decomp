// The late peephole pass over one function's instruction list.
#include "peeps.h"

extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

struct PeepsBlock {
    char pad_0[0x1c];
    Tuple *first;
};
struct PeepsEnd {
    char pad_0[0x20];
    Tuple *last;
};

// @ 0x100805c0 open layout: the original interleaves the opcode cases with shared block exits under the profile;
// a plain switch keeps each case in its own block.
void __fastcall Peeps(tagFUNC *func)
{
    PpGatherInfo(func);

    tagFUNCBlockLists *lists = func->field_8;
    PeepsEnd *endrec = (PeepsEnd *)lists->field_4;
    PeepsBlock *block = (PeepsBlock *)lists->field_0;
    Tuple *last = endrec->last;
    Tuple *t = block->first->next;

    while (t != last) {
        Tuple *next = t->next;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + func->field_48;

        if (t->flags & 1) {
            unsigned long op = (unsigned long)t->opcode;
            if (op <= 0x155) {
                if (op >= 0x154) {
                    // 0x154 / 0x155: compare and set.
                } else if (op >= 4) {
                    if (op <= 7) {
                        Tuple *out = 0;
                        PpGenBitTest(t, &out);
                    } else if (op == 0x13b) {
                        if (!PpAddrFold(t)) {
                            PpCreateSegOff(t);
                            if (!PpExpandAddrMov(t)) {
                                if ((t->type.bits & 0xfff) >= 4)
                                    PpEliminateMoves(t);
                            }
                        }
                    } else if (op == 0x114) {
                        PpAddrFold(t);
                    } else if (op == 0x32) {
                        Tuple *out = 0;
                        if (!PpGenBitTest(t, &out)) {
                            Tuple *a = 0, *b = 0;
                            PpExtraCompare(t, 0, 0, a, (void *)0, b);
                        }
                    }
                }
            } else if (op == 0x167 || op == 0x168) {
                PpCommutativePeep(t);
            } else if (op >= 0x159 && op <= 0x162) {
                if (op <= 0x15a || (op >= 0x15f && op <= 0x162))
                    PpZeroExtendPeep(t);
            } else if (((Tuple *)t->src)->kind == 7) {
                PpLengthenImmeds(t);
            }
        }
        t = next;
    }

    PpOptimizeGlobalAddrs(func);
    PpLocalCSE(func);
}
