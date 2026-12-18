struct tagDAGNODE {
    int field_0;
    int field_4;
    void *successors;
    void *predecessors;
    void *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    void *atom;
    int field_20;
    unsigned short count_a;    // 0x24
    unsigned short field_26;   // 0x26
};

struct tagDAGEDGE {
    void *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;          // 8
    tagDAGNODE *field_c;       // 0xc
};

struct tagFGDAGGRAPH;
struct tagGRAPH;
struct tagGRAPHEDGE;
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x101b2660 exact
void __fastcall FgDagRemoveDep(tagFGDAGGRAPH *graph, tagDAGEDGE *edge)
{
    edge->node->field_26--;
    edge->field_c->count_a--;
    GrDeleteEdge((tagGRAPH *)graph, (tagGRAPHEDGE *)edge);
}
