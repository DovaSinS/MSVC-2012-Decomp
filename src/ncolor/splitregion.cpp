// Splitting a region's tup ranges at a position.
char *__fastcall getmem(unsigned pool, unsigned size);

// Lists kept backwards: each node is {next, tup number}.
struct NumNode {
    NumNode *next;                                  // 0x0
    unsigned num;                                   // 0x4
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *field_0;                         // 0x0
    tagNCOLREGION *field_4;                         // 0x4
    void *field_8;                                  // 0x8
    void *field_c;                                  // 0xc
    tagNCOLTUPRGN *ranges;                          // 0x10
    NumNode *field_14;                              // 0x14
    NumNode *field_18;                              // 0x18
    int pad[3];                                     // 0x1c..0x27
    unsigned lo;                                    // 0x24
    unsigned hi;                                    // 0x28
};

NumNode *NColReverseTupNumList(NumNode *);

// @ 0x10222880 open regalloc: the original keeps pos in eax, the range in ecx and the list tail at [ebp-0x14]; the build spreads them across other registers and a smaller frame
tagNCOLREGION *NColSplitRegion(tagNCOLREGION *a, unsigned pos)
{
    tagNCOLREGION *res = (tagNCOLREGION *)getmem(8, 0x40);
    tagNCOLTUPRGN *tail = 0;
    tagNCOLTUPRGN *r = a->ranges;
    if (r) {
        tagNCOLTUPRGN *next;
        do {
            next = r->next;
            if (r->end >= pos) {
                if (r->start >= pos) {
                    // whole run moves to the new region
                    if (r->prev)
                        r->prev->next = next;
                    else
                        a->ranges = next;
                    if (next)
                        next->prev = r->prev;
                } else {
                    // the run straddles pos: split it
                    tagNCOLTUPRGN *n = (tagNCOLTUPRGN *)getmem(8, 0x10);
                    unsigned *pend = &r->end;
                    unsigned *pstart = &r->start;
                    n->start = *pstart > pos ? *pstart : pos;
                    n->end = *pend > pos ? *pend : pos;
                    unsigned before = pos - 1;
                    if (*pstart > before) *pstart = before;
                    if (*pend > before) *pend = before;
                    r = n;
                }
                // append r to the new region's list
                r->next = 0;
                if (tail) {
                    r->prev = tail;
                    tail->next = r;
                } else {
                    res->ranges = r;
                    r->prev = 0;
                }
                tail = r;
            }
        } while ((r = next) != 0);
    }

    // The field_14 and field_18 lists are kept backwards; reverse, then split.
    NumNode *l14 = NColReverseTupNumList(a->field_14);
    NumNode *l18 = NColReverseTupNumList(a->field_18);
    a->field_14 = 0;
    a->field_18 = 0;
    a->lo = 0;
    a->hi = 0;
    res->lo = 0;
    res->hi = 0;

    NumNode *q = l14;
    while (q) {
        NumNode *next = q->next;
        unsigned num = q->num;
        if (num >= pos) {
            // move q to the new region's field_14 list
            q->next = res->field_14;
            if (res->hi == 0 || num > res->hi) res->hi = num;
            if (res->lo == 0 || num < res->lo) res->lo = num;
            res->field_14 = q;
        } else {
            q->next = a->field_14;
            if (a->hi == 0 || num > a->hi) a->hi = num;
            if (a->lo == 0 || num < a->lo) a->lo = num;
            a->field_14 = q;
        }
        q = next;
    }

    NumNode *p = l18;
    while (p) {
        NumNode *next = p->next;
        unsigned num = p->num;
        if (num >= pos) {
            p->next = res->field_18;
            if (res->lo == 0 || num < res->lo) res->lo = num;
            if (res->hi == 0 || num > res->hi) res->hi = num;
            res->field_18 = p;
        } else {
            p->next = a->field_18;
            if (a->lo == 0 || num < a->lo) a->lo = num;
            if (a->hi == 0 || num > a->hi) a->hi = num;
            a->field_18 = p;
        }
        p = next;
    }

    // Link the new region after a in the tree.
    res->field_0 = a->field_0;
    a->field_0 = res;
    return res;
}
