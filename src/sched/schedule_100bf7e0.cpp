// The top-level scheduler: build a DAG for the function, schedule it, then
// splice the new instruction order back into the tuple chain.
struct Tuple {
    void *vtable;
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;                // 18
    unsigned short field_20;    // 20, source line
};

struct Block {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *first;               // 1c
};

struct tagFUNC {
    int field_0;
    int field_4;
    Block *blocks;              // 8
    char rest[0x40];
    int field_48;
};

struct tagDAGGRAPH;

struct LineRange {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
};

extern __declspec(thread) int tls_11450;
extern __declspec(thread) tagDAGGRAPH *tls_11410;
extern __declspec(thread) Tuple *tls_1141c;
extern __declspec(thread) Tuple *tls_11414;
extern __declspec(thread) Tuple *tls_11418;
extern __declspec(thread) tagFUNC *tls_dccc;

int __fastcall SchmdFuncNeedSchedule(tagFUNC *func);
tagDAGGRAPH *__fastcall DagCreateGraph();
void __fastcall SchmdInitialize();
void __fastcall SchmdAdjustProEpi(tagFUNC *func);
void __fastcall DagInitializeGraph(tagDAGGRAPH *g, int a, int b);
void __fastcall DagBuildGraph(tagDAGGRAPH *g, Tuple *start, Tuple *end, Tuple *first);
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g);
void __fastcall SchSchedGraph(tagDAGGRAPH *g);
LineRange *__fastcall LinVirtualToLineRange(int line);
Tuple *__fastcall SchBlockTail(Tuple *t);
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last);
int __fastcall TupGetInlinedFrame(Tuple *t);
void __fastcall SchmdRestoreProEpi(tagFUNC *func);
void __fastcall freemem(void *p, int size);

// @ 0x100bf7e0 open layout: the original has 49 bytes in a cold area; the line-number fixups, the inlined-frame check and the SchNeedSchedule branch are all placed by the profile. Plain source keeps them inline and sizes differently
void __fastcall Schedule(tagFUNC *func, int /*unused*/)
{
    if (!SchmdFuncNeedSchedule(func))
        return;

    tls_11450 = 0;
    tagDAGGRAPH *g = DagCreateGraph();
    tls_11410 = g;
    SchmdInitialize();
    SchmdAdjustProEpi(func);

    Tuple *t = func->blocks->first;
    tls_1141c = t;
    if (t->opcode == 0x595)     // skip the label at the head of the function
        t = t->next;

    DagInitializeGraph(g, 0, 1);
    tls_11414 = t;
    DagBuildGraph(g, tls_11414, tls_11418, tls_1141c);
    SchComputeStaticPriority(g);
    SchSchedGraph(g);

    // Splice the scheduled chain back in, keeping line numbers accurate.
    Tuple *scheduled = tls_1141c;
    int keepLine = 1;
    scheduled->next = 0;
    Tuple *next = t->next;
    while (next) {
        int line = next->field_20 + tls_dccc->field_48;
        LineRange *range = LinVirtualToLineRange(line);
        if (range && range->field_10 - range->field_8 + line != 0xfeefee) {
            if (!keepLine && next->prev && next->field_20 < next->prev->field_20) {
                Tuple *inlined = next->next;
                if (inlined) {
                    int a = TupGetInlinedFrame(inlined);
                    int b = TupGetInlinedFrame(next);
                    if (a == b) {
                        next->field_20 = inlined->field_20;
                        next = inlined;
                    }
                }
            }
            keepLine = 0;
        }
        next = next->next;
    }

    Tuple *tail = tls_11414;
    while (tail && tail->opcode != 0x593)
        tail = tail->next;
    tls_11414 = tail;
    tls_11418 = SchBlockTail(tail);
    if (SchNeedSchedule(tail, tls_11418)) {
        scheduled->next = tail;
        tail->prev = scheduled;
        tls_1141c = tls_11418;
    } else {
        scheduled->next = tls_11414;
        tls_11414->prev = scheduled;
        tls_1141c = tls_11418;
    }

    SchmdRestoreProEpi(func);
    freemem(g, 8);
}
