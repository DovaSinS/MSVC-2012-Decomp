// Creating and initialising the scheduling DAG.
struct tagDAGNODE;
struct tagDAGEDGE;

struct tagDAGGRAPH {
    int field_0;                         // 0
    int field_4;                         // 4
    int field_8;                         // 8
    int field_c;                         // 0xc
    int field_10;                        // 0x10
    int field_14;                        // 0x14
    int field_18;                        // 0x18
    int field_1c;                        // 0x1c
    int field_20;                        // 0x20
};

typedef void (__fastcall *DagWalkFn)(tagDAGNODE *);
typedef void (__fastcall *DagDepFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) int tls_da50;
extern __declspec(thread) int tls_da54;

// @ 0x1019de00 exact
tagDAGGRAPH *__fastcall DagCreateGraph(DagWalkFn walk, DagDepFn dep)
{
    tagDAGGRAPH *g = (tagDAGGRAPH *)getmem(8, 0x38);
    g->field_0 = 0;
    g->field_4 = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->field_1c = 0;
    g->field_20 = 0;
    g->field_10 = 8;
    g->field_14 = 0x44;
    g->field_18 = 0x18;
    tls_da50 = 0;
    tls_da54 = 0;
    return g;
}

// A node on the work list maintained while initialising.
struct InitNode {
    InitNode *prev;                      // 0
    InitNode *next;                      // 4
    void *field_8;                       // 8
    void *field_c;                       // 0xc
};

struct InitDagNode {
    InitDagNode *prev;                   // 0
    InitDagNode *next;                   // 4
    InitNode *items;                     // 8
    int field_c;                         // 0xc
};

typedef int (__fastcall *FuncUnitFn)(void *);
extern __declspec(thread) FuncUnitFn tls_da78;
extern __declspec(thread) FuncUnitFn tls_da7c;
int __fastcall DagGetNoFuncUnit(void *);
int __fastcall SchmdInstrFuncUnitID(void *);
int __fastcall SchmdDagLatency(void *);

// Move the nodes from the graph's pending list onto the work list, dropping
// each node from the bucket that holds it, then install the function pointers
// selected by `flag`.
// @ 0x100b62a0 open layout: the original moves several rare branches into a cold area at the end; ours keeps them inline, and its register allocation of the outer loops differs.
void __fastcall DagInitializeGraph(tagDAGGRAPH *graph, int flag)
{
    InitDagNode *sentinel = (InitDagNode *)graph->field_0;
    InitDagNode *node = (InitDagNode *)graph->field_4;

    if (node != sentinel) {
        do {
            InitNode *item = node->items;
            if (item) {
                do {
                    void **slot = (void **)((char *)item->field_8 + 0xc);
                    while (*slot && *slot != item)
                        slot = (void **)*slot;
                    if (*slot == item) {
                        *slot = item->prev;
                        void **back = (void **)((char *)item->field_c + 8);
                        if (*back && *back != item) {
                            void **other = (void **)*back;
                            if (*other != item) {
                                *other = item->next;
                                item->next = (InitNode *)graph->field_20;
                                *back = (void *)item;
                            }
                        } else {
                            item->next = (InitNode *)graph->field_20;
                            *back = (void *)item;
                        }
                    }
                    item = item->next;
                } while (item);
            }
            node = node->next;
        } while (node != sentinel);
    }

    if (sentinel) {
        InitDagNode *prev = sentinel->next;
        InitDagNode *head = sentinel;
        if (!prev) {
            graph->field_4 = (int)head;
            prev = (InitDagNode *)graph->field_1c;
            sentinel->next = prev;
            graph->field_1c = (int)sentinel;
        } else {
            prev->prev = head;
        }
        head = sentinel;
        prev = (InitDagNode *)graph->field_1c;
        sentinel->next = prev;
        graph->field_1c = (int)sentinel;
    }

    graph->field_0 = 0;
    graph->field_4 = 0;
    graph->field_8 = 0;
    graph->field_c = 0;

    if (flag) {
        tls_da78 = SchmdInstrFuncUnitID;
        tls_da7c = SchmdDagLatency;
    } else {
        tls_da78 = DagGetNoFuncUnit;
        tls_da7c = DagGetNoFuncUnit;
    }
}
