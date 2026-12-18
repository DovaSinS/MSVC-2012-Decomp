// Running the late flow optimizations until they stop changing the graph.
struct tagFUNC {};
enum FG_MERGE_ENUM { FG_MERGE_NONE = 0, FG_MERGE_ALL = 1 };
struct Tuple {
    char pad0[0xc];
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0x1e];
    int field_2c;               // +0x2c
    int field_30;               // +0x30
    int field_3c;               // +0x3c
    static void __fastcall FgFixInvertedBranches(Tuple *);
};
struct LateTls {
    char pad[0xdc60];
    int field_dc60;             // +0xdc60
    int field_dc64;             // +0xdc64
    int field_dc68;             // +0xdc68
};
extern __declspec(thread) LateTls tls_8;
extern __declspec(thread) int tls_1073c;

int __fastcall FgDoLateFlowOptsOnce(tagFUNC *, void *, void *, void *);
void __fastcall SchmdInitialize();
int __fastcall MapOpcode(int);
Tuple *__fastcall FindPrevLabelOrInstr(Tuple *);

static bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x100b3550 open other: the full body is here; the large profiled cleanup region and the stack layout of FgDoLateFlowOptsOnce's arguments have not been reproduced byte-exactly
void __fastcall FgDoLateFlowOpts(tagFUNC *func, FG_MERGE_ENUM mode)
{
    LateTls *tl = &tls_8;
    tl->field_dc60 = 0;
    tl->field_dc64 = 0;
    tl->field_dc68 = 0;
    int state = 1;
    char work1[0x54];
    char work2[0x44];
    (void)work1;
    (void)work2;
    if (mode != 0)
        SchmdInitialize();
    int iter = 0;
    bool changed;
    do {
        changed = FgDoLateFlowOptsOnce(func, &state, work1, work2) != 0;
        iter++;
        if (iter > 0x10)
            break;
    } while (changed);

    if (tl->field_dc60 != 0) {
        Tuple *s = *(Tuple **)((char *)func + 8);
        if (s && s->field_2c) {
            s = *(Tuple **)((char *)s->field_2c + 0x1c);
            Tuple *first = *(Tuple **)((char *)s + 4);
            for (; first && first != *(Tuple **)((char *)func + 8); first = *(Tuple **)((char *)first + 4)) {
                if (first->kind != 0x11)
                    continue;
                if (first->field_3c != 0)
                    continue;
                unsigned op = (unsigned)first->field_30;
                if (op == 0x54d || !IsBranchOpcode(op))
                    continue;
                if (!(first->flags & 8))
                    continue;
                if (op == 0x547) {
                    int flag = *(int *)((char *)tl + 0x123f4);
                    int mapped = MapOpcode(flag < 0 ? 0x547 : 0x547);
                    first->field_30 = mapped;
                    first->flags &= ~8;
                    Tuple *prev = FindPrevLabelOrInstr(first);
                    if (prev->kind == 0x11 && prev->field_3c == 0) {
                        unsigned pop = (unsigned)prev->field_30;
                        if (pop != 0x54d && IsBranchOpcode(pop) && !(prev->flags & 8))
                            Tuple::FgFixInvertedBranches(prev);
                    }
                }
            }
        }
    }
}
