#include "type_builder.h"

struct tagRICHTYPE {
    char field_0[0x20];
    TypeSystem::Vftable *vftables;
};

namespace TypeSystem {
struct Vftable {
    char field_0[8];
    tagRICHTYPE *owner;
    char field_c[12];
    Vftable *next;
};

// @ 0x10134c60 open regalloc: the build keeps next in eax and copies it to edx at the loop head; the original keeps tail in eax and advances it after the null test
void Builder::LinkVftableAndOwner(Vftable *table, tagRICHTYPE *owner)
{
    table->owner = owner;
    Vftable *next = owner->vftables;
    if (!next)
        owner->vftables = table;
    else {
        Vftable *tail;
        do {
            tail = next;
            next = tail->next;
        } while (next);
        tail->next = table;
    }
}

// @ 0x10130630 exact
void TRReader::SkipPadding()
{
    if (!IsAtEndOfFile()) {
        unsigned char leaf = *cursor;
        if (leaf >= 0xf0 && leaf <= 0xff)
            cursor += leaf - 0xf0;
    }
}
}
