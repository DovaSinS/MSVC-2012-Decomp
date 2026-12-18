// Incremental flow-graph update around a do-loop (vectoriser).
class TupleType { public: unsigned bits; };
struct tagGRAPH;
struct tagGRAPHNODE;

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
    tagGRAPHNODE *field_28;         // +0x28
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
};

struct LoopInfo {
    char pad[0x24];
    Tuple *field_24;                // +0x24
    Tuple *field_28;                // +0x28
    Tuple *field_2c;                // +0x2c
};

struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    char rest[0x18];
    Tuple *marker;                  // +0x1c
    Tuple *last;                    // +0x20
    char rest2[0x88];
    Tuple *field_ac;                // +0xac
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                // +0x8
};

tagGRAPHNODE *__fastcall GrAddNode(tagGRAPH *);
void __fastcall VNF_IncrementalUpdateFlowGraphForDoLoopWorker(tagFUNC *, Tuple *, Tuple *);

// @ 0x10044b00 open regalloc: the original keeps cur in esi, last in edi and func in ebx with t spilled to [ebp-4]; the build keeps t in esi, cur in edi and last in ebx, spilling func, and keeps the kind==0x1f block inline instead of in the cold area
void __fastcall VNF_IncrementalUpdateFlowGraphForDoLoopWorker(tagFUNC *func, Tuple *t, Tuple *b)
{
    Tuple *cur = b;
    tagGRAPHNODE *last = 0;
    while (cur) {
        if (cur->kind == 0x1f) {
            LoopInfo *info = (LoopInfo *)cur->field_3c;
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, cur, info->field_28);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, cur, info->field_24);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, cur, info->field_2c);
        } else if (cur->kind == 0x19) {
            if (cur->field_28) {
                if (last)
                    last->last = cur;
                last = GrAddNode(func->graph);
                last->marker = cur;
                last->field_ac = t;
                cur->field_28 = last;
            }
        }
        if (cur->kind == 0x19 && !cur->field_28)
            last->last = cur;
        cur = cur->next;
    }
}
