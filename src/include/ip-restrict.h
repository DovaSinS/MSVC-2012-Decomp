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

namespace InterProceduralSolver {
class CallGraphSolver {
    friend class CallGraphPass;
protected:
    const char *name;
    void *field_8;
    bool field_c;
    unsigned field_10;
    CallGraphSolver(const char *solverName) : name(solverName) {}
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool) = 0;
};
}

namespace InterProceduralRestrictAnalysis {
class RestrictSolver : public InterProceduralSolver::CallGraphSolver {
    unsigned char restricted;                       // +0x14
public:
    RestrictSolver() : CallGraphSolver("RestrictSolver")
    {
        field_10 = 100;
        field_c = true;
    }
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool a, bool b);
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *node, bool);
    virtual void FinalizeNode(tagCALLGRAPHNODE *node);
};
}

namespace InterProceduralRestrictAnalysis {
void __fastcall SummarizeFunction(tagFUNC *func);
}
