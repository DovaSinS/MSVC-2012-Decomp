// Interprocedural restrict analysis.
#pragma once

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagFUNC;
struct tagSYMBOL;
struct tagCALLGRAPHEDGE {
    char pad_0[0xc];
    void *field_c;                              // +0xc
};

struct EdgeIterator {
    tagCALLGRAPHEDGE *current;
    tagCALLGRAPHEDGE *operator->() const { return current; }
};
inline bool operator!=(const EdgeIterator &a, const EdgeIterator &b) { return a.current != b.current; }
inline EdgeIterator operator++(EdgeIterator &a) { ++a.current; return a; }

bool __fastcall UpdateRestrictness(tagCALLGRAPHNODE *node);
void __fastcall AppendToBottomUpWorkList(void *solver, tagCALLGRAPHNODE *node);
EdgeIterator __fastcall beginRealCalleeEdge(tagCALLGRAPHNODE *node);
EdgeIterator __fastcall endRealCalleeEdge(tagCALLGRAPHNODE *node);
bool __fastcall IsValidNode(void *graph, tagCALLGRAPHNODE *node);

namespace InterProceduralRestrictAnalysis {
struct RestrictSolver {
    void *field_8;
    unsigned char restricted;                       // +0x14
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool a, bool b);
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *node, bool);
    virtual void FinalizeNode(tagCALLGRAPHNODE *node);
};
}

namespace InterProceduralRestrictAnalysis {
void __fastcall SummarizeFunction(tagFUNC *func);
}
