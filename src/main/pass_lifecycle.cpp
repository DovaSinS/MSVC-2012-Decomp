struct tagSYMBOL;
struct tagFUNC {
    char field_0[0xe6];
    unsigned char flags_e6;
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
struct SymbolState {
    int field_0;
    int initialized;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xb2];
    // The test and the following dereference each read the pointer.
    SymbolState *volatile symbols;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_854, tls_6a8, tls_dcbc, tls_dca8, tls_dcf4, tls_f708;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) tagSYMBOL *tls_dd24;
enum tagMEMPOOL { Pool0, Pool1, Pool3 = 3, Pool8 = 8, Pool9, Pool11 = 11 };
enum FG_MERGE_ENUM { MergeDefault };
void freemem(tagMEMPOOL);
void LiCloseFunc(tagFUNC *);
void RegInit(tagSYMBOL *);
void SymInit();
void InlSetConsts();
void FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void FgSimpleBranchPredict(tagFUNC *);
void FgFreeExistingGraph(tagFUNC *);
void CapInsertProbes(tagFUNC *);

// @ 0x100938d0 forced 0,2,4,5,1,3
void startproc(tagSYMBOL *symbol)
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    RegInit(symbol);
    tagSYMBOL *current = tls_dd24;
    if (!current->symbols || !current->symbols->initialized) {
        SymInit();
        tls_f708 = 1;
    }
    InlSetConsts();
    tls_dcbc = 0;
}

// @ 0x10065ee0 exact
void endproc()
{
    LiCloseFunc(tls_dccc);
    freemem(Pool3);
    freemem(Pool1);
    freemem(Pool9);
    freemem(Pool8);
    freemem(Pool11);
    if (!tls_6a8)
        freemem(Pool0);
    tls_850 = 0;
    tls_854 = 0;
}

// @ 0x10091c10 forced 0,2,5,6,7,3,4,1
void dop2_PostCodegenFlowOpts(tagFUNC *func)
{
    tls_dca8 = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    if (tls_dcf4 && !FWvmSafe.value) {
        FgSimpleBranchPredict(func);
        FgFreeExistingGraph(func);
    }
    if (!(func->flags_e6 & 1))
        FgDoLateFlowOpts(func, MergeDefault);
    tls_dcbc = 0;
}

// @ 0x10097ca0 forced 0,4/1,2,3
void dop2_InsertProfileProbes(tagFUNC *func)
{
    if (tls_850->flags & 0x1400) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        CapInsertProbes(func);
        tls_dcbc = 0;
    }
}
