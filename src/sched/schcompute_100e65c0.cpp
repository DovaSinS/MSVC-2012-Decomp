// Give every node of the DAG its static priority before scheduling starts.
struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short field_14;
    unsigned short field_38;
};

struct Tuple {
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;
};

struct tagDAGNODE {
    int field_0;
    tagDAGNODE *field_4;        // 4, next in the graph
    tagDAGEDGE *successors;     // 8
    tagDAGEDGE *predecessors;   // c
    tagDAGNODE *field_10;       // 10
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                // 1c
    int field_20;
    unsigned short count_a;     // 24
    unsigned short field_26;    // 26
    unsigned short count_b;     // 28
    unsigned short field_2a;
    int heuristic;              // 2c
    int priority;               // 30
    unsigned position;          // 34
    unsigned short field_38;    // 38, distance from the end of the graph
    unsigned short field_3a;
    unsigned char field_3c;
    unsigned char field_3d;
    unsigned short func_unit;   // 3e
    unsigned char field_40;     // 40, scheduler flags
};

struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct PairingHeuristics {
    short field_0[4];
    short field_8;
    short field_c;
};

extern __declspec(thread) PairingHeuristics *tls_1140c;
extern __declspec(thread) int tls_11450;

void __fastcall SchmdFindCBranchDep(tagDAGGRAPH *g, tagDAGNODE *last);
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge);
int __fastcall SchHeurVal(unsigned v, int n);
void __fastcall DagMakeBackwardControlDep(tagDAGNODE *node);
void __fastcall SchAddToReadyList(tagDAGNODE *node);

// The compiler uses a shift by a signed count: negative means shift right.
static int weighted(int value, int shift)
{
    return shift >= 0 ? value << shift : value >> -shift;
}

// @ 0x100e65c0 open layout: the original has 495 bytes with the branch-dependence loop and the negative-shift paths moved into cold blocks by the profile; plain source keeps them inline and sizes differently
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g)
{
    tagDAGNODE *first = g->first;
    tagDAGNODE *last = g->last;
    SchmdFindCBranchDep(g, last);
    last->field_38 = 0;

    // Count the longest path from each node to the end of the graph.
    int depth = 0;
    tagDAGNODE *node = last->field_4;
    while (node != first) {
        depth = node->field_4->field_38 + 1;
        node->field_38 = depth;
        node = node->field_4;
    }
    first->field_40 |= 1;

    if (node != last && last->count_a != last->count_b) {
        // Break any dependence that the profile says is breakable.
        if (!(last->field_40 & 1) || !last->predecessors)
            SchAddToReadyList(last);
        else {
            tagDAGEDGE *edge = last->predecessors;
            tagDAGNODE *dep = edge->field_c;
            unsigned short d = edge->field_14 + dep->field_38 + 1;
            if (last->field_38 != d)
                dep->field_40 |= 1;
        }
    }
    if (tls_11450) {
        tagDAGEDGE *e = first->predecessors;
        while (e) {
            SchmdDepIsBreakable(e);
            e = e->field_0;
        }
    }

    PairingHeuristics *h = tls_1140c;
    for (node = first; node != last; node = node->field_4) {
        unsigned char flags = node->field_40;
        int heuristic = weighted((flags >> 1) & 1, h->field_0[0])
                      + weighted(node->field_38, h->field_0[1])
                      + weighted(flags & 1, h->field_0[3])
                      + weighted((flags >> 2) & 1, h->field_8)
                      + weighted(node->field_26, h->field_0[2]);

        Tuple *atom = node->atom;
        if (atom && ((unsigned)atom->type & 0x1f000) == 0x5000)
            heuristic += SchHeurVal((unsigned)flags >> 3 & 1, h->field_c);
        node->heuristic = heuristic;
        if (!atom || ((unsigned)atom->type & 0x1f000) != 0x5000)
            node->priority = heuristic;
        else
            DagMakeBackwardControlDep(node);
    }
}
