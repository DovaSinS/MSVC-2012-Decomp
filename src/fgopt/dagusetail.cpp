// Using a tail node of the fg DAG: consume its edge chain.
struct tagDAGNODE;
struct tagFGDAGGRAPH {
    char pad[8];
    tagDAGNODE *field_8;        // +8
    tagDAGNODE *field_c;        // +0xc
};
struct tagGRAPH {};
struct tagGRAPHEDGE;
struct tagDAGNODE {
    char pad0[4];
    tagDAGNODE *field_4;        // +4
    tagDAGNODE *field_8;        // +8
    tagDAGNODE *field_c;        // +0xc
    tagDAGNODE *field_10;       // +0x10
    tagDAGNODE *field_14;       // +0x14
    char pad18[4];
    int field_1c;               // +0x1c
    char pad20[4];
    unsigned short field_24;    // +0x24
    unsigned short field_26;    // +0x26
};

void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *, tagDAGNODE *);

// @ 0x100b7150 open regalloc: the full body is here; the build clears eax for the zero tested against a->field_26/field_1c where the original clears ecx, so the rest of the instructions match but the bytes do not
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    tagDAGNODE *t = node->field_8;
    if (!t)
        return;
    do {
        tagDAGNODE *a = t->field_8;
        tagDAGNODE *b = t->field_4;
        tagDAGNODE *s = t->field_c;
        a->field_26 += 0xffff;
        t->field_c->field_24 += 0xffff;
        GrDeleteEdge((tagGRAPH *)graph, (tagGRAPHEDGE *)t);
        int zero = 0;
        tagDAGNODE *null = 0;
        if (a->field_26 == zero) {
            if (a->field_1c == zero) {
                FgDagUseTailNode(graph, a);
            } else if (graph->field_8 == null) {
                a->field_14 = null;
                graph->field_8 = a;
                a->field_10 = null;
                graph->field_c = a;
            } else {
                graph->field_c->field_10 = a;
                a->field_14 = graph->field_c;
            }
        }
        t = b;
    } while (t);
}
