// Using a head node of the fg DAG: consume its edge chain.
struct tagFGDAGGRAPH {};
struct tagGRAPH {};
struct tagGRAPHEDGE;
struct tagDAGNODE {
    tagDAGNODE *field_0;        // +0
    char pad4[4];
    tagDAGNODE *field_8;        // +8
    tagDAGNODE *next;           // +0xc
    char pad10[0xc];
    int field_1c;               // +0x1c
    char pad20[4];
    unsigned short field_24;    // +0x24
    unsigned short field_26;    // +0x26
};

void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void __fastcall FgDagAddToReadyList(tagFGDAGGRAPH *, tagDAGNODE *);
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *, tagDAGNODE *);

// @ 0x100b7070 forced 0,1,2,3,5,6,7,8,4
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    tagDAGNODE *t = node->next;
    if (!t)
        return;
    do {
        tagDAGNODE *a = t->field_8;
        tagDAGNODE *b = t->field_0;
        tagDAGNODE *s = t->next;
        a->field_26 += 0xffff;
        t->next->field_24 += 0xffff;
        GrDeleteEdge((tagGRAPH *)graph, (tagGRAPHEDGE *)t);
        if (s->field_24 == 0) {
            if (s->field_1c == 0)
                FgDagUseHeadNode(graph, s);
            else
                FgDagAddToReadyList(graph, s);
        }
        t = b;
    } while (t);
}
