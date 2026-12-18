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
extern __declspec(thread) tagNCOLBLOCKDATA *tls_f650[64];

// @ 0x10190d10 open other: the original's 113-byte walk over the hot-zone list and block data is not captured by this body
tagLOOP *NColFindDeepestRange(int depth)
{
    tagLOOP *best = 0;
    unsigned bestPos = 0;
    Zone18 *z = tls_f668;
    while (depth > 0) {
        if (z->field_10)
            break;
        z = (Zone18 *)((char *)z + 0x18);
        depth--;
    }
    if (tls_f670[z->field_0] > bestPos) {
        bestPos = tls_f670[z->field_0];
        tagNCOLBLOCKDATA *bd = tls_f650[z->field_0];
        LoopBlock *blk = tls_f64c[bd->field_8];
        best = (tagLOOP *)blk->field_ac;
    }
    return best;
}
