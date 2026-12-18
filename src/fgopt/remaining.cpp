// Other fgopt.obj routines.
#include "fleet/tuple_s012.h"

struct tagFUNC;
struct tagFGDAGGRAPH;

// @ 0x101c2440 open other: not attempted; 222-byte function with seven helpers
void __fastcall FgOptimizeLabelBranch(tagFUNC *f) { (void)f; }

// @ 0x101c2520 open other: not attempted; 602-byte function with many branches
Tuple *__fastcall FgRemoveRedundantJcc(Tuple *a) { (void)a; return nullptr; }

// @ 0x101c27c0 open other: not attempted; 203-byte function with four pointer arguments
int __fastcall FgTryEpilogMerge(tagFUNC *f, Tuple *t, tagFGDAGGRAPH *a, tagFGDAGGRAPH *b, int *out)
{ (void)f; (void)t; (void)a; (void)b; (void)out; return 0; }
