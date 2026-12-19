// Choosing a physical register to make available.
#include "fleet/ncolor_internal_s003.h"

struct tagNCOLLIFETIME {
    char pad[0x5c];
};

// A symbol; the physical registers are an array of these at tls_113f4.
struct tagSYM {
    unsigned bits;
    int field_4;
    int field_8;
    tagSYM *field_c;                                // 0xc: first register of the alias family / home symbol
    tagSYM *field_10;                               // 0x10: next register of the family
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                              // 0x20: bit number
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;
    int field_30;
    int field_34;
    unsigned field_38;                              // 0x38: candidate index
    char pad[0x64 - 0x3c];
};

extern __declspec(thread) tagNCOLLIFETIME *tls_f640;
extern __declspec(thread) tagBV **tls_f688;
extern __declspec(thread) tagSYM *tls_113f4;

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);
tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);

// @ 0x10222580 open 94% regalloc: the stop tuple stays in eax at the back edge where the original compares with its stack slot, and the slots of stop and t are swapped; the kind test is test where the original has and; home->field_c is loaded once, the original loads it again
tagSYM *NColSelectPhysregToMakeAvail(tagSYM *sym, unsigned start, unsigned end, tagBV *bv, unsigned int *out)
{
    tagSBVNEXTPOS pos;
    Tuple *t;
    Tuple *leaf;
    Tuple *stop = tls_f654[end]->next;
    unsigned remaining = SbvCount(bv);
    unsigned point = start;
    int found = 0;
    t = tls_f654[start];
    *out = start;
    for (; t != stop; t = t->next, point++) {
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (t->kind == KIND_BLOCK)
                break;
            continue;
        }
        for (int pass = 0; pass < 2; pass++) {
            for (leaf = !pass ? t->src : t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind == KIND_REG) {
                    tagSYM *reg;
                    if (leaf->field_28) {
                        reg = (tagSYM *)leaf->field_28;
                    } else if (((tagSYM *)leaf->field_24)->field_c != sym) {
                        reg = NColGetPhysregAssignedAtAppear(point, &tls_f640[((tagSYM *)leaf->field_24)->field_c->field_38]);
                    } else {
                        reg = 0;
                        found = 1;
                    }
                    if (reg) {
                        for (tagSYM *r = reg->field_c; r; r = r->field_10) {
                            if (r == reg || (r->field_28 < reg->field_24 + reg->field_28 &&
                                             reg->field_28 < r->field_24 + r->field_28)) {
                                if (SbvTestBit(bv, r->field_20)) {
                                    SbvClrBit(bv, r->field_20);
                                    if (--remaining < 1)
                                        return r;
                                }
                            }
                        }
                    }
                } else if (leaf->kind == 0xa) {
                    for (unsigned long bit = SbvNextEx((tagBV *)leaf->field_24, &pos); bit != (unsigned long)-1;
                         bit = SbvNextEx(0, &pos)) {
                        for (tagSYM *r = tls_113f4[bit].field_c; r; r = r->field_10) {
                            if (SbvTestBit(bv, r->field_20)) {
                                SbvClrBit(bv, r->field_20);
                                if (--remaining < 1)
                                    return r;
                            }
                        }
                    }
                }
            }
        }
        if (found) {
            found = 0;
            *out = point;
        }
        if ((1 << t->kind) & 0xa0000)
            break;
    }
    unsigned long bit = SbvNext(bv);
    unsigned at = *out;
    tagBV **prefs = tls_f688;
    if (prefs && prefs[at]) {
        tagBV *pref = prefs[at];
        unsigned long last;
        do {
            last = bit;
            if (!SbvTestBit(pref, bit))
                return &tls_113f4[bit];
            bit = SbvNext(0);
        } while (bit != (unsigned long)-1);
        return &tls_113f4[last];
    }
    return &tls_113f4[bit];
}
