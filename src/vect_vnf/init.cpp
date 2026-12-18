// One-time initialisation of the vectoriser's per-thread state.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_9 = 9 };

struct tagFLOWGRAPH { void *first; void *last; };
struct tagFUNC {
    char pad[8];
    tagFLOWGRAPH *graph;
    void *field_c;
};

struct tagBV { char pad[4]; unsigned char pool; };

struct VectTls {
    char a[0xdd74];
    void *p_dd74;
    char b[0xde14 - 0xdd78];
    void *p_de14;
    char c[4];
    void *p_de1c;
    void *p_de20;
    char d[0xde30 - 0xde24];
    void *p_de30;
    char e[0xf5ac - 0xde34];
    unsigned f5ac;
    char f[0xf5bc - 0xf5b0];
    unsigned f5bc;
};

void __fastcall sub_100b7390(tagFUNC *);
void __fastcall FgFindForwardPostDominators(tagFUNC *);
void __fastcall LurClearVisited(tagFUNC *);
void __fastcall GdfInitFlowGraph(tagFUNC *, int);
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall GdfLiveVariableAnalysis(void *, void *);
void __fastcall sub_10087460(tagFUNC *, void *, void *);
void __fastcall sub_10087490();
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *, bool);
void __fastcall VNF_InitStmtForm(tagFUNC *);

extern int tls_10304a04;                             // __tls_index
extern __declspec(thread) unsigned char tls_0[0x10000];

// @ 0x10164c60 open other: the build emits a relocatable __tls_index reference (shown as [0]) that cannot bind to the original's tls_index; it also schedules the f5ac store after the call and each BvAllocPbv pool store after the following call
void __fastcall VNF_Init(tagFUNC *func)
{
    VectTls *tls = (VectTls *)tls_0;
    tls->f5ac = 0x1010101;
    tls->f5bc = 0;
    sub_100b7390(func);
    FgFindForwardPostDominators(func);
    LurClearVisited(func);
    GdfInitFlowGraph(func, 1);
    tls->p_dd74 = GdfCalcUserNonEquivBaseSyms(MEMPOOL_DEFAULT);
    tls->p_de20 = BvAllocPbv(MEMPOOL_9);
    ((tagBV *)tls->p_de20)->pool = 9;
    tls->p_de1c = BvAllocPbv(MEMPOOL_9);
    ((tagBV *)tls->p_de1c)->pool = 9;
    tls->p_de14 = BvAllocPbv(MEMPOOL_9);
    ((tagBV *)tls->p_de14)->pool = 9;
    tls->p_de30 = BvAllocPbv(MEMPOOL_9);
    ((tagBV *)tls->p_de30)->pool = 9;
    GdfLiveVariableAnalysis(func->graph->first, func->graph->last);
    sub_10087460(func, func->field_c, sub_10087490);
    sub_100b7390(func);
    VNF_ConstructDoLoopGraph(func, true);
    tls->f5ac = 0;
    VNF_InitStmtForm(func);
}
