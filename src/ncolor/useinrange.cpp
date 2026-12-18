// Whether a physical register is used inside a lifetime's range.
#include "fleet/ncolor_s003.h"

struct tagSYM {
    char pad[0xc];
    int field_c;                                    // 0xc
    char pad2[0x14];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

struct UseRange {
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

struct UseLink {
    UseLink *next;                                  // 0x0
    int field_4;
    int field_8;                                    // 0x8
    int field_c;                                    // 0xc
};

struct tagNCOLLIFETIME {
    char pad[8];
    UseLink *field_8;                               // 0x8
};

// @ 0x100c92a0 open other: the original's 119 bytes include more range checks than this body
int NColPhysregUseInRange(tagNCOLLIFETIME *life, tagSYM *sym, unsigned start, unsigned end)
{
    UseLink *u = life->field_8;
    if (!u)
        return 0;
    UseLink *p = (UseLink *)u->field_8;
    while (p) {
        if (p->field_c == (int)sym->field_c) {
            if (p->next) {
                if (p->next->field_8 >= (int)end)
                    return 1;
                if (p->next->field_c >= (int)end)
                    return 1;
            }
            return 1;
        }
        UseRange *sr = (UseRange *)sym;
        UseRange *pr = (UseRange *)p;
        if (sr->field_24 + sr->field_28 >= pr->field_28)
            break;
        if (pr->field_24 + pr->field_28 >= sr->field_28)
            break;
        p = (UseLink *)life->field_8 ? u->next : 0;
        u = u->next;
    }
    return 0;
}
