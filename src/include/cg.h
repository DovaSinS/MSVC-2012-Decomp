// Call graph (cg.obj). The nodes are functions, the edges are caller/callee relations, and each edge owns a list of
// call sites (one for each place in the caller that calls the callee).
#pragma once

struct tagCALLGRAPHNODE;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x37];
    // The descriptor at +0x58 holds the flags for inlining estimates.
#pragma pack(push, 1)
    struct Descriptor {
        char field_0[0xcf];
        int field_cf;
    };
#pragma pack(pop)
    union {
        Descriptor *descriptor;
        tagCALLGRAPHNODE *node;
    };
};

struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                         // +0: list of all nodes
    tagSYMBOL *symbol;                              // +4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;                      // +0xc: edges to called functions
    tagCALLGRAPHEDGE *callers;                      // +0x10: edges from calling functions
    int field_14;
    tagCALLGRAPHNODE *orderNext;
    tagCALLGRAPHNODE **orderLink;
    char field_20[0x28];
    tagCALLGRAPHEDGE *virtualCallees;               // +0x48
    char field_4c[0x40];
    unsigned index : 31;
    unsigned : 1;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *calleeNext;                   // +0: next in the callee's list of callers
    tagCALLGRAPHEDGE *callerNext;                   // +4: next in the caller's list of callees
    tagCALLGRAPHNODE *caller;                       // +8
    void *callee;                                   // +0xc: node (or symbol id for a virtual edge)
    tagCALLGRAPHCALLSITE *callSites;                // +0x10
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;                     // +0
};

// The pool heads: the first field of every pooled item is its link in the free list.
extern tagCALLGRAPHEDGE *g_103e5f48;
extern tagCALLGRAPHCALLSITE *g_103e5f4c;
// The global list of all call graph nodes (CGnodes in the original).
extern tagCALLGRAPHNODE *g_103e5f30;

tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgFindCallerEdge(tagCALLGRAPHNODE *callee, tagCALLGRAPHNODE *caller);
tagCALLGRAPHEDGE *CgAllocCallee(tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgAllocCallEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgAddCalleeEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
tagCALLGRAPHEDGE *CgAddCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
void CgRemoveOneCallSite(tagCALLGRAPHCALLSITE *site);
void CgRemoveCallSites(tagCALLGRAPHEDGE *edge);
void CgRemoveCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
tagCALLGRAPHEDGE *CgAddCallEdgeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, int flag);
tagCALLGRAPHCALLSITE *CgAddCallSite(tagCALLGRAPHEDGE *edge, tagSYMBOL *sym, unsigned position);
tagCALLGRAPHEDGE *CgAddCalleeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, int flag);
int MscNumFormalParameters(tagSYMBOL *sym);
