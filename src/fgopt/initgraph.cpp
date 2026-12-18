// FgDagInitializeGraphHelper (fgopt.obj).
struct tagDAGGRAPH;
struct tagFGDAGGRAPH {
    void *field_0;                // 0
    void *field_4;                // 4
    void *head;                   // 8
    void *tail;                   // 0xc
    int field_10;                 // 0x10
    int field_14;                 // 0x14
    int field_18;                 // 0x18
    void *field_1c;               // 0x1c
    void *field_20;               // 0x20
    char pad_24[0x14];
    void *field_38;               // 0x38
    unsigned char field_3c;       // 0x3c
};

void __fastcall DagInitializeGraph(tagDAGGRAPH *graph, int arg);

// @ 0x100b6250 forced 0,2,1
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *graph, int init)
{
    if (init) {
        graph->field_0 = 0;
        graph->field_4 = 0;
        graph->head = 0;
        graph->tail = 0;
        graph->field_10 = 8;
        graph->field_14 = 0x44;
        graph->field_18 = 0x18;
        graph->field_1c = 0;
        graph->field_20 = 0;
    }
    DagInitializeGraph((tagDAGGRAPH *)graph, 0);
    graph->field_3c &= 0xfe;
    graph->field_38 = 0;
}
