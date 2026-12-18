// Whether a lifetime is a no-load def of a candidate's symbol.
#include "fleet/tuple_s003.h"

struct tagBV {
    void *nodes;                                    // 0x0
    char pad[0xd - 4];
    unsigned char flags;                            // 0xd
    char pad2[0x24 - 0xe];
    Tuple *field_24;
    char pad3[0x30 - 0x28];
    Tuple *field_30;
    Tuple *field_34;
};

struct tagNCOLLIFETIME {
    int field_0, field_4;
    char pad[0x28];
    void *field_2c;
};

extern __declspec(thread) tagBV *tls_f654[64];
extern __declspec(thread) unsigned char tls_state[0x11400];
unsigned char SbvTestBit(tagBV *, unsigned);
unsigned char FbvTestBit(tagBV *, unsigned);

static int IsTupleKind(Tuple *t, unsigned mask)
{
    if (!t)
        return 0;
    return ((1u << t->kind) & mask) != 0;
}

// @ 0x1006b660 open other: the original walks two symbol chains and the lifetime's use list with bit tests at [sym+0xd]; not yet reduced to byte-exact source
int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned candidate)
{
    tagBV *sym = tls_f654[candidate];
    if (!(sym->flags & 1))
        return 0;
    Tuple *first = sym->field_34;
    Tuple *target = (Tuple *)life->field_4;
    for (Tuple *t = first; t; t = t->next) {
        if (IsTupleKind(t, 6)) {
            tagBV *def = (tagBV *)t->field_24;
            if (def && def->field_24 == target)
                continue;
        }
        if (t == target)
            return 1;
    }
    for (Tuple *t = sym->field_30; t; t = t->next) {
        if (IsTupleKind(t, 6)) {
            tagBV *def = (tagBV *)t->field_24;
            if (def && def->field_24 == target)
                return 1;
            if (def && def->field_30 == target)
                return 1;
        }
    }
    if (first && (void *)first->field_24 == target)
        return 1;
    if (life->field_2c) {
        tagBV *b = (tagBV *)life->field_2c;
        if (SbvTestBit(b, candidate))
            return 0;
    }
    return 0;
}
