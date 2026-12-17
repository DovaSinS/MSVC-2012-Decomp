// The scheduler's dependence graph.
#pragma once

struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
};

struct tagDAGNODE {
    int field_0;
    tagDAGEDGE *successors;
    tagDAGEDGE *predecessors;
};
