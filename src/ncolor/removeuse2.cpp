// build: ltcg
// Removing one use from a lifetime: drop it from the lifetime's two tup-number lists, refresh the cached
// point, and from the uses of any region whose ranges do not cover it.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

struct LifeRegion {
    LifeRegion *next;                               // 0x0
    char pad_4[0xc];
    tagNCOLTUPNUMLIST *ranges;                      // 0x10
    char pad_14[0x4];
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};

struct Range {
    Range *next;                                    // 0x0
    char pad_4[0x4];
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLLIFETIME {
    char pad_0[0x8];
    LifeRegion *regions;                            // 0x8
    char pad_c[0xc];
    tagNCOLTUPNUMLIST *field_18;                    // 0x18
    tagNCOLTUPNUMLIST *field_1c;                    // 0x1c
    char pad_20[0x20];
    unsigned field_40;                              // 0x40
};

// In the original this callee is in the same LTCG unit, so the compiler knows it leaves edx alone.
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **list, unsigned position)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *list) != 0 && p->num != position)
        list = &p->next;
    *list = (*list)->next;
}

// @ 0x1009a9c0 open layout: every instruction and register matches, but the profiled build moves the return-0 and next-region blocks and emits an extra redundant test eax,eax before them
void NColRemoveUse(tagNCOLLIFETIME *life, unsigned point)
{
    NColRemoveFromTupList(&life->field_18, point);
    NColRemoveFromTupList(&life->field_1c, point);
    if (point == life->field_40)
        life->field_40 = life->field_1c->num;
    for (LifeRegion *r = life->regions; r; r = r->next) {
        int covered = 0;
        for (Range *range = (Range *)r->ranges; range; range = range->next) {
            if (point < range->start)
                break;
            if (point <= range->end) {
                covered = 1;
                break;
            }
        }
        if (covered)
            continue;
        NColRemoveFromTupList(&r->uses, point);
        return;
    }
}
