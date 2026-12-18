// Building new lifetime ranges from an availability window.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct RgnLink {
    RgnLink *next;                                  // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLLIFETIME {
    int field_0;                                    // 0x0
    char pad[0xc];
    RgnLink *field_10;                              // 0x10
};

struct WindowEntry {
    unsigned first;                                 // 0x0
    unsigned second;                                // 0x4
    char pad[0x10];                                 // total 0x18
};

extern __declspec(thread) WindowEntry *tls_f668;
extern __declspec(thread) tagNCOLBLOCKDATA *tls_f650[64];
void NColFillInRangesAppears(tagNCOLBLOCKDATA *, unsigned, int *, unsigned);

// @ 0x100c7120 open frame: the original reserves 0xc bytes with sub esp,0xc where the build uses push ecx
void NColNewTupleRangesFromWindow(unsigned first, unsigned last,
        tagNCOLLIFETIME *life, tagNCOLREGION *rgn, int *count)
{
    WindowEntry *out = tls_f668;
    unsigned n = 0;
    for (RgnLink *r = (RgnLink *)life->field_10; r; r = r->next) {
        if (r->start > last)
            break;
        unsigned a = r->start < first ? first : r->start;
        unsigned b = r->end > last ? last : r->end;
        out[n].first = a;
        out[n].second = b;
        out[n].pad[0] = 0;
        out += 1;
        n++;
    }
    *count = (int)n;
    NColFillInRangesAppears(tls_f650[life->field_0], n, count, 0);
}
