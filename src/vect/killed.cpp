// Vectoriser: is a reference killed inside the loop?
#include "vect.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

struct KEntry {
    char pad0[4];
    KEntry *next;              // 4
    char pad1[5];
    unsigned char flags;       // 0xd
    char pad2[0x34 - 0xe];
    Tuple *field_34;
};

struct KHead {
    char pad0[4];
    KEntry *next;              // 4
};

struct KOuter {
    KOuter *next;
    char pad1[0x1c - 4];
    KHead *field_1c;           // 0x1c
    KEntry *field_20;          // 0x20
};

// @ 0x101aac40 forced 0,5,6,7,8,9,10,11,12,1,2,3,4,14,15,13
bool __fastcall VECT_KilledInLoop(Tuple *a, Tuple *b)
{
    KOuter *end = *(KOuter **)((char *)a->next + 0x28);
    char *vec = (char *)a->condSetterList;
    KOuter *outer = *(KOuter **)(*(char **)(vec + 0x24) + 0x28);
    KOuter *o = outer;
    while (o) {
        if (o == end)
            break;
        for (KEntry *e = o->field_1c->next; e != o->field_20; e = e->next) {
            if (e->flags & 1) {
                for (Tuple *inner = e->field_34; inner; inner = inner->next) {
                    if (ItfPartialInterf(inner, b))
                        return true;
                }
            }
        }
        o = o->next;
    }
    return false;
}
