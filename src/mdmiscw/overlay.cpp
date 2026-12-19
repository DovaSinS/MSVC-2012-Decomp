// Local variable overlays in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct RegSym {
    RegSym *next;                                    // +0
    char field_4[0x30];
    RegSym *candidate;                               // +0x34
    char field_38[4];
    unsigned field_3c;                               // +0x3c
    unsigned offset;                                 // +0x40
    unsigned size;                                   // +0x44
};

struct Overlay {
    Overlay *next;                                   // +0
    RegSym *current;                                 // +4
    RegSym *pending;                                 // +8
};

// @ 0x101f7290 exact
tagSYM *WvmExtractRegCandidates(tagSYM *head, tagSYM **out)
{
    RegSym *list = (RegSym *)head, *sorted = 0;
    RegSym **link = &list;
    if (list) {
        do {
            RegSym *cur = *link;
            if (cur->field_3c) {
                *link = cur->candidate;
                RegSym **sortLink = &sorted;
                RegSym *p = sorted;
                while (p && p->size >= cur->size) {
                    sortLink = &p->candidate;
                    p = *sortLink;
                }
                cur->candidate = *sortLink;
                *sortLink = cur;
            } else {
                link = &cur->candidate;
            }
        } while (*link);
    }
    *out = (tagSYM *)sorted;
    return (tagSYM *)list;
}

struct OverlayRec {
    OverlayRec *next;                                // +0
    RegSym *sym;                                     // +4
    char field_8[4];
    tagBV *bv;                                       // +0xc
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

// @ 0x101f7df0 exact
tagWVMOVERLAY *WvmOverlayLocals(tagFUNC *func, tagSYM *sym)
{
    WvmComputeLiveOnDef(func, sym);
    tagWVMOVERLAY *result = 0;
    for (RegSym *p = (RegSym *)sym; p; ) {
        RegSym *cur = p;
        p = cur->candidate;
        cur->candidate = 0;
        if (!WvmOverlayOneLocal(result, (tagSYM *)cur)) {
            OverlayRec *rec = (OverlayRec *)getmem(8, 16);
            rec->sym = cur;
            tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
            *(unsigned char *)((char *)bv + 4) = 8;
            rec->bv = bv;
            SbvSetBit(bv, (unsigned long)cur->field_3c);
            rec->next = (OverlayRec *)result;
            result = (tagWVMOVERLAY *)rec;
        }
    }
    return result;
}

// The overlay record's current candidate is at +4 and the pending
// one at +8; each candidate's offset is folded into r before r is
// linked into the head list in offset order.
// @ 0x101f84c0 open regalloc: the original keeps the overlay pointer in a callee-saved register
tagSYM *WvmReinsertRegCandidates(tagSYM *head, tagWVMOVERLAY *ov)
{
    if (ov) {
        RegSym *r = (RegSym *)*(void **)ov;
        *(void **)ov = r->candidate;
        if (r->candidate) {
            r->offset += r->candidate->offset;
            if (!r->candidate->candidate) {
                RegSym **link = &r;
                RegSym *p = (RegSym *)head;
                while (p && p->offset >= r->offset) {
                    link = &p->candidate;
                    p = p->candidate;
                }
                r->candidate = p;
                *link = r;
            }
        }
    }
    return head;
}
