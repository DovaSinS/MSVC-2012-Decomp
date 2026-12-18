// Uncolouring of locals on exit and on the stack.
// build: ltcg
#include "fleet/bgi_main.h"
struct tagSYM;

// @ 0x101c90b0 open other: needs the alloca uncolour walk
void __fastcall UncolorAllocaOnExit(tagFUNC *fn, Tuple *t, Tuple *t2, int n)
{ (void)fn; (void)t; (void)t2; (void)n; }

// @ 0x101c91c0 open other: needs the exit uncolour walk
void __fastcall UncolorOnExit(tagFUNC *fn, _tag_NSYMLIST *list, _tag_NSYMLIST *list2, unsigned long long n, unsigned long long n2, int n3)
{ (void)fn; (void)list; (void)list2; (void)n; (void)n2; (void)n3; }

// @ 0x101c92d0 open other: needs the stack uncolour walk
void __fastcall UncolorStack(tagFUNC *fn, _tag_NSYMLIST *list, _tag_NSYMLIST *list2, unsigned long long n, Tuple *t)
{ (void)fn; (void)list; (void)list2; (void)n; (void)t; }
