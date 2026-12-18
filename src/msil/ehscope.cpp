// Decide whether a leave target stays in the same exception-handler scope.
#include "fleet/tuple_s026.h"

// The handler table entry; the opcode lives in the handler's second word.
struct tagCOMEHMARKER {
    unsigned long offset;      // +0
    char field_4[4];           // +4
    void *handler;             // +8
    char field_c[4];           // +c
};

struct EHHandlerInfo {
    char field_0[8];
    unsigned long opcode;      // +8
};

// @ 0x101fe610 open regalloc: the original keeps the sum in ecx, spills the target to [ebp+8] and uses ebx as the loop counter; this build keeps the target in edi and counts down in ecx
int MSILLeaveTargetToSameEHScope(int first, unsigned int second, unsigned int third,
                                  unsigned long forwardCount, unsigned long backwardCount,
                                  tagCOMEHMARKER *markers)
{
    int score = 0;
    if (first + (int)third == 0)
        return 1;
    int target = first + (int)second;
    if (first + (int)third > 0) {
        if (forwardCount == 0)
            return 1;
        tagCOMEHMARKER *p = markers;
        for (unsigned long i = 0; i < forwardCount; ++i, ++p) {
            if (p->offset <= (unsigned long)target) {
                switch (((EHHandlerInfo *)p->handler)->opcode) {
                case 0x56d:
                case 0x57d:
                    ++score;
                    break;
                case 0x56e:
                case 0x57f:
                    --score;
                    break;
                }
            }
        }
    } else {
        if (backwardCount == 0)
            return 1;
        tagCOMEHMARKER *p = markers - 1;
        for (unsigned long i = 0; i < backwardCount; ++i, --p) {
            if (p->offset > (unsigned long)target) {
                switch (((EHHandlerInfo *)p->handler)->opcode) {
                case 0x56d:
                case 0x57d:
                    ++score;
                    break;
                case 0x56e:
                case 0x57f:
                    --score;
                    break;
                }
            }
        }
    }
    return score != 0 ? score : 1;
}
