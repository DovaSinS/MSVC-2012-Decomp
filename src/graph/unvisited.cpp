struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    char field_4[0x14];
    unsigned flags;
};
struct tagGRAPH {
    tagGRAPHNODE *first;
};

// Clears the first visited mark of every node.
// @ 0x10084cd0 exact
void GrInitUnvisited(tagGRAPH *graph)
{
    for (tagGRAPHNODE *n = graph->first; n; n = n->next)
        n->flags &= ~1;
}

// Clears the second visited mark of every node.
// @ 0x10084ce0 exact
void GrInitUnvisited2(tagGRAPH *graph)
{
    for (tagGRAPHNODE *n = graph->first; n; n = n->next)
        n->flags &= ~2;
}
