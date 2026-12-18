// Numbering the regions of a sorted tree in order, then inserting them into another tree.
struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *left;                            // 0x4, tagNCOLREGION::shorter
    int field_8;
    tagNCOLREGION *right;                           // 0xc, tagNCOLREGION::longer
    char field_10[0x2c];
    int order;                                      // 0x3c
};

void NColInsertIntoTree(tagNCOLREGION **, tagNCOLREGION *);

// @ 0x100c87a0 open schedule: the original pushes ebx, esi and edi in that order and tests the loop condition at the top; this build pushes edi first and rotates the loop, though every operation and field offset agrees.
void NColWalkSortedTree(tagNCOLREGION **root, tagNCOLREGION *region, unsigned *counter)
{
    tagNCOLREGION **savedRoot = root;               // kept across the recursive call
    while (region) {
        tagNCOLREGION *left = region->left;
        tagNCOLREGION *right = region->right;
        region->left = 0;
        region->right = 0;
        NColWalkSortedTree(root, left, counter);
        region->order = ++*counter;
        NColInsertIntoTree(root, region);
        region = right;
    }
}
