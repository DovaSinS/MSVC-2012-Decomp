struct tagFUNC;
extern __declspec(thread) int tls_dcf4;
bool __fastcall IsDPDebugCodegen();
void __fastcall sub_10234540(tagFUNC *);
void __fastcall FgSimpleFoldCmps(tagFUNC *);
void __fastcall FgBuildFlowGraph(tagFUNC *);
void __fastcall FgDFOReorderLoopRecogEx(tagFUNC *, int);
void __fastcall MscRemoveAcyclicScopeEntryKills(tagFUNC *);

struct PointsToAnalysis {
    PointsToAnalysis(tagFUNC *);
    void __thiscall Preprocess();
    void __thiscall AddressOfPropagation();
    void __thiscall InitializeTags();
    void __thiscall Analyze();
};

// @ 0x1022c9b0 open regalloc: original keeps this in edi and uses inline TLS access; this build uses different registers.
void __fastcall DPPointsToAnalysis(tagFUNC *func)
{
    if (!IsDPDebugCodegen())
        return;
    sub_10234540(func);
    FgSimpleFoldCmps(func);
    FgBuildFlowGraph(func);
    FgDFOReorderLoopRecogEx(func, tls_dcf4 == 0 ? 1 : 0);
    MscRemoveAcyclicScopeEntryKills(func);
    PointsToAnalysis pta(func);
    pta.Preprocess();
    if (tls_dcf4) {
        pta.AddressOfPropagation();
        pta.InitializeTags();
        pta.Analyze();
    }
}
