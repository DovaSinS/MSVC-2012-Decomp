// The profile's record of one inlined call: PrepareInlinee asks for it before the callee's code is copied in.
struct tagBLOCK;
struct tagFUNC;
struct tagPOGOCALLSITE;
struct tagCALLGRAPHEDGE;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_0[0xc7];
    unsigned path;                       // 0xc7
    char pad_cb[4];
    unsigned instrCount;                 // 0xcf
    char pad_d3[0x29];
    unsigned flags_fc;                   // 0xfc, 0x2000: the profile has counts for it
};
struct tagSYMBOL {
    char pad_0[0x58];
    tagCALLGRAPHNODE *node;              // 0x58
    unsigned flags_5c;                   // 0x5c, 0x2000: __forceinline
    char pad_60[0x4e];
    unsigned flags_ae;                   // 0xae, bits 5 and 6 == 1: the function has no branches
};
#pragma pack(pop)

struct tagCALLGRAPHCALLSITE {
    char pad_0[8];
    int path;                            // 8
};

// What a call tuple carries.
struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;           // 0, the inlined call this one came in with
    char pad_4[0xc];
    unsigned id;                         // 0x10, the call's number in its function
    char pad_14[0x36];
    unsigned char flags_4a;              // 0x4a, 2: virtual call made direct, 4: inlined without counts of its own
};

struct tagPOGOCALLSITE {
    unsigned id;                         // 0
    tagFUNC *func;                       // 4
    __int64 count;                       // 8
    tagPOGOCALLSITE *parent;             // 0x10
    int path;                            // 0x14
    char pad_18[0x20];
    unsigned scaled : 1;                 // 0x38, its counts are scaled from its caller's
    unsigned field_38_1 : 1;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                         // 4
    char pad_8[4];
    unsigned char kind;                  // 0xc
    char pad_d[0xb];
    Tuple *prev;                         // 0x18
    char pad_1c[0xc];
    tagPROBEINFO *probe;                 // 0x28

    static Tuple *__fastcall FindNext(Tuple *, unsigned char kind);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char kind);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                        // 0x1c
    Tuple *last;                         // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *head;
    tagBLOCK *tail;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *blocks;                // 8
};

enum POGOCALLPROBETYPES { PCP_EXIT = 0, PCP_ENTRY = 1 };

extern __declspec(thread) int tls_1073c;             // the profile mode (2: counts are being read)
extern __declspec(thread) int tls_ebb4;
// The thread's compiler state, which the original reaches at +8 through this block (tailtry.cpp).
struct ThreadState {
    char pad_0[0x10768];
    int anyScaled;                       // 0x10768, tls_10770
    char pad_1076c[0x4c];
    tagPOGOCALLSITE *callsite;           // 0x107b8, tls_107c0, the call being annotated
    char pad_107bc[0x2c];
    int field_107e8;                     // 0x107e8, tls_107f0
};
extern __declspec(thread) ThreadState tls_8;
#define STATE (&tls_8)


char *__fastcall getmem(unsigned pool, unsigned size);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
void __fastcall PogoEarlyBailout(tagFUNC *);
int __fastcall PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES);
void __fastcall PogoPlaceScaleProbes(Tuple *, Tuple *);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
void __fastcall PogoAnnotateTuples(tagFUNC *);
void __fastcall PogoProbeEntry(tagFUNC *);
void __fastcall PogoExpandValueProbes(tagFUNC *);
void __fastcall PogoRemoveIllegalTuples(tagFUNC *);
int __fastcall PogoGetProfileCount(unsigned, __int64 *);
int __fastcall PogoIsScaledInlinee(tagPROBEINFO *, tagSYMBOL *, int);
int __fastcall PogoReadCounts(tagFUNC *);

// @ 0x102032d0 open 87% regalloc: the whole body. The original keeps the inlinee in esi from PogoAnnotateTuples on (here
// it is read back from the call site), and adds the thread state's address apart from the field offset (`add eax, 8`,
// then [eax+0x107e8]) where ours folds the two. Small tests keep that add when the pointer is used twice, when two
// paths give it, or when the function passes a class with a copy constructor by value; none of these fits here. It
// also passes PogoIsScaledInlinee a third argument nobody reads and PogoReadCounts none: the whole link's.
int __fastcall PogoCreateCallSite(tagFUNC *func, Tuple *call, tagFUNC *inlinee)
{
    tagFLOWGRAPH *blocks = inlinee->blocks;
    Tuple *last = Tuple::FindPrev(blocks->tail->last, 0x18);
    Tuple *first = Tuple::FindNext(blocks->head->first, 0x17);
    char *name;

    if ((inlinee->sym->flags_ae & 0x60) == 0x20) {
        STATE->field_107e8 = 0;
        tagCALLGRAPHNODE *node = inlinee->sym->node;
        name = und_name_aux(inlinee->sym, 0, 1);
        PogoPrint(0x7f, "INL:\tInlining %s (%d instrs) into ", name, node->instrCount);
        PogoPrint(0x7f, "%s (linear flow)\n", und_name_aux(func->sym, 0, 1));
    } else {
        tagPROBEINFO *probe = call->probe;
        tagCALLGRAPHNODE *node = inlinee->sym->node;
        int scaled, path;
        if (!(node->flags_fc & 0x2000)) {
            tls_1073c = 0;
            tls_ebb4 = 1;
            PogoEarlyBailout(inlinee);
            return 1;
        }
        if (!(probe->flags_4a & 4) && !PogoIsScaledInlinee(probe, Tuple::GetCallFeSym(call), 0) &&
            !probe->callsite->field_38_1) {
            scaled = 0;
            tagCALLGRAPHCALLSITE *cs = PogoCgFindCallGraphCallSite(PogoCgFindCallGraphCallee(func->sym->node, inlinee->sym), probe->id);
            path = probe->callsite->path;
            path += cs->path;
        } else {
            scaled = 1;
            STATE->anyScaled = 1;
            node = inlinee->sym->node;
            path = node->path;
        }
        name = und_name_aux(inlinee->sym, 0, 1);
        PogoPrint(0x7f, "INL:\tInlining %s (%d instrs) into ", name, node->instrCount);
        name = und_name_aux(func->sym, 0, 1);
        PogoPrint(0x7f, "%s at call site %d", name, probe->id);
        if (inlinee->sym->flags_5c & 0x2000)
            PogoPrint(0x7f, " [force inline]\n");
        else if ((probe->flags_4a & 4) || probe->callsite->scaled)
            PogoPrint(0x7f, " [normal inline]\n");
        else if (probe->flags_4a & 2)
            PogoPrint(0x7f, " [vcall inline]\n");
        else
            PogoPrint(0x7f, " (path %u)\n", path);

        tagPOGOCALLSITE *site = (tagPOGOCALLSITE *)getmem(0, sizeof(tagPOGOCALLSITE));
        site->id = probe->id;
        site->func = inlinee;
        site->field_38_1 = 0;
        site->parent = probe->callsite;
        site->path = path;
        scaled = scaled || probe->callsite->scaled;
        site->scaled = scaled;
        STATE->callsite = site;
        PogoAnnotateTuples(site->func);
        PogoProbeEntry(site->func);
        PogoReadCounts(inlinee);
        PogoExpandValueProbes(inlinee);
        PogoRemoveIllegalTuples(inlinee);
        PogoGetProfileCount(0, &site->count);
        if (scaled)
            PogoPlaceScaleProbes(first, last->prev);
    }
    PogoInsertCallProbe(last, call, PCP_ENTRY);
    PogoInsertCallProbe(first->next, call, PCP_EXIT);
    return 1;
}
