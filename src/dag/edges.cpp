#include "dag.h"

// The edge that makes `node` wait for `on`, if there is one.
// @ 0x100e4df0 forced 0,3,1,2,4
tagDAGEDGE *DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->predecessors; e; e = e->next) {
        if (e->node == on)
            break;
    }
    return e;
}
