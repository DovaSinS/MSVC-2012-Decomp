// build: /EHs-c-
#include "callgraph_pass.h"
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xaf];
    unsigned char flags;
};

namespace InterProceduralSolver {
inline CallGraphPass::WorkList::WorkList(unsigned n) : bits(FbvCreate(SolverPool, n)), size(n) {}

// @ 0x101b22e0 exact
CallGraphPass::CallGraphPass(CallGraph *cg)
    : bottomUp(cg->count + 1), topDown(cg->count + 1)
{
    graph = cg;
}

// @ 0x101378f0 open 86% frame: iterator comparison duplicated at loop entry and the list address spills at -16 instead of -12
bool CallGraphPass::UnRegisterCallGraphSolver(CallGraphSolver *solver)
{
    Solvers::Link *head = solvers.head;
    Solvers::Iterator end = { head };
    Solvers::Link *link = head->next;
    Solvers::Iterator it = { link };
    while (it != end && link->value != solver) {
        link = link->next;
        it.position = link;
    }
    Solvers::Iterator sentinel = { head };
    if (it != sentinel) {
        solvers.erase(it);
        solver->pass = 0;
        return true;
    }
    return false;
}

// @ 0x10137ff0 open 95% layout: forcing node to edi and link to esi leaves a second sentinel test instead of the shared loop header
void CallGraphPass::Finalize()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (graph->IsValidNode(node) && !(node->flags & 8)) {
            for (Solvers::Link *link = solvers.head->next; link != solvers.head; link = link->next) {
                CallGraphSolver *solver = link->value;
                if (solver->IsEnabled())
                    solver->FinalizeNode(node);
            }
        }
    }
}
}
