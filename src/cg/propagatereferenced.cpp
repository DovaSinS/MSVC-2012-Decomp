struct tagCALLGRAPHNODE;
struct CallEdge {
    CallEdge *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;
};
struct tagCALLGRAPHNODE {
    char field_0[0xc];
    CallEdge *calls;
    char field_10[0xec];
    unsigned referenced : 1;
    unsigned field_fc_1 : 31;
};

// Marks every function that can be called from this one. 1 when something new was marked.
// @ 0x10196030 forced 0,4,1,3,5,2
int CgPropagateReferenced(tagCALLGRAPHNODE *node)
{
    int changed = 0;
    for (CallEdge *e = node->calls; e; e = e->next) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (!callee->referenced) {
            changed = 1;
            callee->referenced = 1;
            CgPropagateReferenced(callee);
        }
    }
    return changed;
}
