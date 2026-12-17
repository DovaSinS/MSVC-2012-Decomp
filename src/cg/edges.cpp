// The call graph: finding nodes and edges, and the iterator over them.
#include "cg.h"

struct CallGraph {
    struct EdgeIterator {
        char field_0[4];
        tagCALLGRAPHEDGE *first;                    // +4
        tagCALLGRAPHEDGE *last;                     // +8
        unsigned char flags;                        // +0xc
        void increment();                           // private
        tagCALLGRAPHEDGE *operator*() const;
        void operator++(int);
        void SetLast();
    };
};

// @ 0x101b5ee0 exact
tagCALLGRAPHEDGE *CallGraph::EdgeIterator::operator*() const
{
    return (flags & 0x10) ? last : first;
}

// @ 0x101b5ef0 open inline: the original calls increment() then SetLast() without reloading this; needs LTCG to see that increment leaves ecx alone
void CallGraph::EdgeIterator::operator++(int)
{
    increment();
    SetLast();
}

// @ 0x101b6090 exact
tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    for (tagCALLGRAPHEDGE *e = caller->callees; e; e = e->calleeNext) {
        if (e->callee == callee)
            return e;
    }
    return 0;
}

// @ 0x101b60b0 exact
tagCALLGRAPHEDGE *CgFindCallerEdge(tagCALLGRAPHNODE *callee, tagCALLGRAPHNODE *caller)
{
    for (tagCALLGRAPHEDGE *e = callee->callers; e; e = e->callerNext) {
        if (e->caller == caller)
            return e;
    }
    return 0;
}

// @ 0x101b60d0 exact
tagCALLGRAPHNODE *CgFindNode(tagSYMBOL *sym)
{
    for (tagCALLGRAPHNODE *n = g_103e5f30; n; n = n->next) {
        if (n->symbol == sym)
            return n;
    }
    return 0;
}
