// Looking for a value that still needs a colour.
#include "fleet/tuple_s003.h"

// The per-physical-register record reached through tls_f654[reg].
struct NColRegInfo {
    char pad[0x30];
    Tuple *list;                                // 0x30
};

// The allocator's symbol at Tuple::sym, and the candidate it names.
struct NColCandidateInfo {
    char pad[0x38];
    unsigned index;                             // 0x38
};
struct NColSymAtUse {
    char pad[0xc];
    NColCandidateInfo *candidate;               // 0xc
};
struct NColCandidate {
    char pad[8];
    int col;                                    // 0x8: nonzero once coloured
};

extern __declspec(thread) NColRegInfo **tls_f654;
extern __declspec(thread) NColCandidate *tls_f640;

// Is there a register use of reg in its list that has no colour yet? A use with bit 0x80 of its block word is
// skipped unless flag is set.
// @ 0x100ca350 forced 0,7,8,1,6,10,11,2,3,4,5,9
int __fastcall NColCheckForUncolored(unsigned reg, int flag)
{
    NColRegInfo *info = tls_f654[reg];
    Tuple *t = info->list;
    while (t) {
        if (t->kind == 1 && t->field_28 == 0) {
            if ((*(unsigned char *)&t->block & 0x80) && !flag) {
                t = t->next;
                continue;
            }
            NColSymAtUse *sym = (NColSymAtUse *)t->field_24;
            unsigned index = sym->candidate->index;
            NColCandidate *cand = (NColCandidate *)((unsigned char *)tls_f640 + index * 0x5c);
            if (cand->col == 0)
                return 1;
        }
        t = t->next;
    }
    return 0;
}
