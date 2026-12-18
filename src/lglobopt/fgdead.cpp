// Marking a function's flow graph dead before the local global optimiser recomputes it.

struct LgoEdge {
    LgoEdge *next;
    int field_4[3];
    unsigned flags;                               // bit 0: dead
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[2];
    LgoEdge *edges;
    int field_10[2];
    unsigned flags;                               // bit 0: dead
};
struct tagFUNC {
    int field_0[2];
    tagBLOCK *blocks;
};

// @ 0x1007c4e0 forced 0,1,3,4,5,2
void LgoInitFgDead(tagFUNC *func)
{
    tagBLOCK *b = func->blocks;                   // a header: the blocks start at its next
    while ((b = b->next) != 0) {
        b->flags |= 1;
        for (LgoEdge *e = b->edges; e; e = e->next)
            e->flags |= 1;
    }
}
