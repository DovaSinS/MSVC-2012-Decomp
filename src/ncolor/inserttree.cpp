// Inserting a region into the lifetime's tree of shorter/overlapping/longer ranges. The field at +0x3c
// is the generation tag: a region already stamped with it is not inserted twice.
struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *shorter;                     // 4
    tagNCOLREGION *overlap;                     // 8
    tagNCOLREGION *longer;                      // 0xc
    int field_10;
    int field_14;
    void *uses;                                 // 0x18
    int field_1c[4];                            // 0x1c
    unsigned start;                             // 0x2c
    unsigned end;                               // 0x30
    int order;                                  // 0x34
    int field_38;
    int field_3c;
};

// @ 0x100c87f0 open regalloc: the profiled build keeps the link pointer in esi and the region in edi, with the
// regalloc: current root in ecx and one shared insert site reached by the shorter/longer cases; the plain build
// regalloc: keeps the region in esi and has a separate insert site in each branch of the first comparison.
void __fastcall NColInsertIntoTree(tagNCOLREGION **link, tagNCOLREGION *region)
{
    tagNCOLREGION *root = *link;
    if (!root) {
        *link = region;
        return;
    }
    if (root->field_3c == region->field_3c)
        return;
    root->field_3c = region->field_3c;

    tagNCOLREGION **where;
    if (region->end < root->start) {
        where = &root->shorter;
        NColInsertIntoTree(where, region);
    } else if (region->start <= root->end) {
        NColInsertIntoTree(&root->overlap, region);
        where = link;
    } else {
        where = &root->longer;
        NColInsertIntoTree(where, region);
    }
    for (;;) {
        tagNCOLREGION *node = *where;
        if (region->start < node->start) {
            NColInsertIntoTree(&node->shorter, region);
            continue;
        }
        if (region->end <= node->end)
            return;
        where = &node->longer;
        NColInsertIntoTree(where, region);
    }
}
