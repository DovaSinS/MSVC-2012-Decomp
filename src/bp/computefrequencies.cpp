struct tagBLOCK;
struct tagLOOP;
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    tagLOOP *loops;
};
void LgFindReachableGraph(tagFLOWGRAPH *graph);
void BpProcessLoop(tagFUNC *func, tagLOOP *loop);
void BpMarkReachedFrom(tagFUNC *func, tagBLOCK *block);
void propagate_freq(tagBLOCK *block, tagBLOCK *head);
void LgFreeReachInfoGraph(tagFLOWGRAPH *graph);

// Estimates how often each block runs: loops first, then the function as a whole.
// @ 0x10082960 exact
void BpComputeFrequencies(tagFUNC *func)
{
    LgFindReachableGraph(func->graph);
    BpProcessLoop(func, func->loops);
    BpMarkReachedFrom(func, func->graph->first);
    propagate_freq(func->graph->first, func->graph->first);
    LgFreeReachInfoGraph(func->graph);
}
