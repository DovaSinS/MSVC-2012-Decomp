// Restoring the extra availability record saved during allocation.
#include "recon_common.h"

struct ExAvail {
    void *next;                                     // 0x0
    void *record;                                   // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct AvailNode {
    void *field_0;
    void *field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

AvailNode *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x10069f20 open other: the saved record's fields and the order of the two table updates need the exact range-record layout before the loop can settle
void NColRestoreExtraPhysAvail()
{
    ExAvail *saved = (ExAvail *)tls_f6dc;
    if (!saved) {
        tls_f6dc = 0;
        return;
    }
    ExAvail *entry = saved;
    do {
        AvailNode *rec = (AvailNode *)entry->record;
        unsigned lo = rec->start;
        unsigned hi = rec->end;
        AvailNode *found = NColFindFirstOverlappingAvailRegion((tagSYM *)entry->next, lo, hi);
        if (found) {
            if (found->start <= lo) {
                if (found->end >= hi) {
                    rec->end = found->end;
                    found->start = rec->start;
                    rec->start = found->start;
                    rec->field_4 = (void *)found;
                    found->field_0 = rec;
                    found->field_4 = rec;
                    unsigned slot = hi;
                    unsigned idx = slot * 0x16c + lo;
                    void *table = 0;
                    unsigned i = 1;
                    while (i < (unsigned)tls_f690) {
                        if (*((void **)table + idx) == found) {
                            *((void **)table + idx) = rec;
                            idx += 0x16c / 4;
                            i++;
                        } else {
                            i++;
                        }
                    }
                } else {
                    found->end = hi;
                }
            } else {
                found->start = lo;
            }
        }
        entry = (ExAvail *)entry->next;
    } while (entry);
}
