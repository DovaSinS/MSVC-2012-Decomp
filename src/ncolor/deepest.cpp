// Finding the deepest loop range for a tup.
#include "fleet/ncolor_internal_s003.h"

struct tagLOOP {
    char pad[0xac];
    void *field_ac;                                 // 0xac
};

struct LoopBlock {
    char pad[0xac];
    void *field_ac;                                 // 0xac
};

struct Zone18 {
    int field_0;                                    // 0x0
    char pad[0xc];
    int field_10;                                   // 0x10
    char pad2[4];                                   // total 0x18
};

extern __declspec(thread) Zone18 *tls_f668;
extern __declspec(thread) unsigned *tls_f670;
extern __declspec(thread) LoopBlock **tls_f64c;

// @ 0x10190d10 forced 0,1,2,5,6,7,3,4
tagLOOP *NColFindDeepestRange(int count)
{
    tagLOOP *best = 0;
    unsigned depth = 0;
    Zone18 *z = tls_f668;
    if (count > 0) {
        do {
            if (z->field_10 && tls_f670[z->field_0] > depth) {
                depth = tls_f670[z->field_0];
                best = (tagLOOP *)tls_f64c[tls_f650[z->field_0]]->field_ac;
            }
            z++;
        } while (--count);
    }
    return best;
}
