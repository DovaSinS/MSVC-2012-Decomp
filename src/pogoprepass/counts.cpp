// Reading the simple and value counts for a flow graph.
struct tagCALLGRAPHNODE;
struct tagFLOWGRAPH;

int __fastcall PogoReadSimpleProbes();
int __fastcall PogoPrepReadValueCounts(tagFLOWGRAPH *fg);
void __fastcall PogoReadPBI();

// @ 0x10219640 exact
int __fastcall PogoPrepReadCounts(tagCALLGRAPHNODE *node, tagFLOWGRAPH *fg)
{
    if (PogoReadSimpleProbes() < 0)
        return 0;
    if (PogoPrepReadValueCounts(fg) == 0)
        return 0;
    PogoReadPBI();
    return 1;
}
