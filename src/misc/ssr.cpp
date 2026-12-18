// SSR-to-be-allocated helpers in misc.obj.
#include "fleet/tuple_s057.h"

extern void __fastcall MscRemoveSsrFromToBeAllocated(tagSYMBOL *sym);

struct SsrItem {
    SsrItem *next;                                    // 0x0
    tagSYMBOL *owner;                                 // 0x4
};

#pragma pack(push, 1)
struct SsrSegs {
    char pad[0x47];
    SsrItem *head;                                    // 0x47, unaligned
};

struct tagSYMBOL {
    char pad[0xc];
    SsrSegs *field_c;                                 // 0xc
};
#pragma pack(pop)

// @ 0x101d6c70 exact
void __fastcall MscSwapSsrToBeAllocatedSegs(tagSYMBOL *a, tagSYMBOL *b)
{
    if (a->field_c == b->field_c)
        return;
    if (a->field_c) {
        for (SsrItem *p = a->field_c->head; p; p = p->next) {
            if (p->owner == a) {
                p->owner = b;
                break;
            }
        }
    }
    MscRemoveSsrFromToBeAllocated(b);
}
