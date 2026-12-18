struct tagBLOCK;
struct Edge {
    Edge *next;
    int field_4;
    tagBLOCK *from;
    tagBLOCK *to;
    char field_10[0x18];
    __int64 count;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    Edge *succs;
};
struct BranchInfo {
    char field_0[0x20];
    __int64 taken;
    __int64 fallThrough;
    char field_30[0x20];
};
class Tuple {
public:
    char field_0[0x28];
    BranchInfo *info;
};
char *getmem(unsigned pool, unsigned size);

// Writes the counts of the two ways out of a block to its branch.
// @ 0x10082cc0 forced 0,1,2,4,6,7,3,5,8
void BpAnnotateBranchTuple(Tuple *t, tagBLOCK *block)
{
    tagBLOCK *next = block->next;
    if (!t->info)
        t->info = (BranchInfo *)getmem(0, sizeof(BranchInfo));
    BranchInfo *info = t->info;
    for (Edge *e = block->succs; e; e = e->next)
        if (e->to == next)
            info->fallThrough = e->count;
        else
            info->taken = e->count;
}
