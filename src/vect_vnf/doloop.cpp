// Incremental flow-graph update around a do-loop (vectoriser).
class TupleType { public: unsigned bits; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
};

struct tagBLOCK { tagBLOCK *next; char rest[0x40]; };
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[4];
    Tuple *field_10;
};

struct LoopInfo {
    char pad[0x24];
    Tuple *field_24;
    Tuple *field_28;
    Tuple *field_2c;
};

void __fastcall VNF_IncrementalUpdateFlowGraphForDoLoopWorker(tagFUNC *, Tuple *, Tuple *);

// @ 0x101a7080 exact
void __fastcall VNF_IncrementalUpdateFlowGraphForDoLoop(tagFUNC *func, Tuple *t)
{
    tagBLOCK *saved = func->graph->last;
    VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, t, ((LoopInfo *)t->field_3c)->field_28);
    VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, t, ((LoopInfo *)t->field_3c)->field_24);
    VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, t, ((LoopInfo *)t->field_3c)->field_2c);
    func->graph->last = saved;
    saved->next = 0;
}
