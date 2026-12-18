// Remaining lur.obj functions. Each is a placeholder awaiting a byte-exact implementation.
#include "lur.h"

struct tagFUNC;

int __fastcall DisamParseTerminal(Tuple *t);
int __fastcall DisamMultiplierResolution(Tuple *t, tagTERM *term);
Tuple *__fastcall DisamFinalValue();
int __fastcall DisamParseMultTerms(Tuple *a, Tuple *b);
int __fastcall LurClassifyDoWhile(tagLOOP *loop, __int64 a, __int64 b, __int64 c);
int __fastcall LurDefPulled(Tuple *t);
Tuple *__fastcall LurDeriveInitial(tagLOOP *l, Tuple *t, __int64 *q, Tuple **r, int *s, int h);
int __fastcall LurDominatingCycle(tagLOOP *loop, Tuple *a, Tuple *b);
Tuple *__fastcall LurFindSdsuUseInstr(tagBLOCK *b, Tuple *c, Tuple **d);
__int64 __fastcall LurFixedTripCount(tagLOOP *loop, tagLUR *lur);
void __fastcall LurHoistOpconvertForOpcmp(tagLOOP *loop, Tuple *a, Tuple *b);
int __fastcall LurIndirBasePulled(Tuple *t);
Tuple *__fastcall LurInsertPrefetch(Tuple *a, Tuple *b, unsigned d, int e, int f);
void __fastcall LurInvertBackEdge(tagLOOP *loop, tagFUNC *fn, Tuple *a, Tuple *b, tagBLOCK *c);
int __fastcall LurLoopTailIsTrivial(tagLOOP *loop);
tagBLOCK *__fastcall LurMultiExitSingleTarget(tagLOOP *loop);
void __fastcall LurOptimizeBlock(tagLOOP *loop, tagBLOCK *block);
void __fastcall LurPeelLoop(tagFUNC *fn, tagLOOP *loop, int a);
// The pogo trip count of a block: a 64-bit field at +0x18.
struct PogoCountedBlock { char pad[0x18]; __int64 count; };

__int64 __fastcall LurPogoBasedTripCount(tagLOOP *loop, __int64 *p);
void __fastcall LurPreProcessDoWhile(tagLOOP *loop, tagBLOCK *block);
void __fastcall LurPullInvariantInstr(tagLOOP *loop, Tuple *t);
int __fastcall LurSearchUse(Tuple *t, tagBLOCK *b, tagBV *bv);
int __fastcall LurSsaInvariantSrc(tagLOOP *loop, Tuple *t, Tuple *u, tagBLOCK *b);
Tuple *__fastcall LurUndoBackEdge(tagLOOP *l, tagFUNC *f, tagBLOCK **b, int *p);
int __fastcall LurUnrollDoWhileLoop(tagLOOP *loop, tagFUNC *fn);
Tuple *__fastcall LurWhileGenFinalValues(tagLOOP *l, Tuple *b, Tuple *c, int d);
// @ 0x101d4180 exact
int __fastcall LurWorthMoving(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    unsigned char kind = t->kind;
    if (kind == 0x14 || kind == 0x11 || kind == 0xe)
        return 0;
    if ((kind == 0x15 && t->opcode == 0x555) || kind == 0xf)
        return 0;
    if (t->opcode == 0x51b || t->opcode == 0x553)
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 0;
    int op = t->opcode;
    if (op == 0x534 || op == 0x535 || op == 0x50d || op == 0x524 ||
        op == 0x516 || op == 0x53d || op == 0x529)
        return 0;
    return 1;
}
int __fastcall SsaInvariantDst(tagLOOP *loop, Tuple *a, Tuple *b);
