// LurQualifyAssign: qualify an assignment's destination as a move candidate.

#include "lur.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_efc4;

int __fastcall LurIsLinearAddress(tagLOOP *loop, Tuple *t);
extern "C" unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char v);
int __fastcall LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, int *a, int *b);
Tuple *__fastcall LurTempDefIsMoveCandidate(tagLOOP *loop, Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
void __fastcall LurPushBMoveCandidate(Tuple *t, tagBLOCK *block);

struct QSym { char pad_0[8]; unsigned char byte_8; };

// layout: the build shares the linear/side-effect tests between the two paths while the original duplicates them,
// the profiled compiler moved one copy into a cold block, and the build's prologue keeps esi where the original
// keeps ebx. The TLS address for the push candidate also comes out differently.
// @ 0x100888f0 open layout: the build shares the linear/side-effect tests the original duplicates in a cold block
void __fastcall LurQualifyAssign(tagLOOP *loop, Tuple *t, tagBLOCK *block)
{
    if (t->dst->kind != 6)
        return;
    int a = 0, b = 0;
    if (LurTupIsRegionConstWithAnalysis(loop, t->src, &a, &b)) {
        unsigned base = (unsigned)t->field_14 >> 12 & 0x1f;
        if (base == 6)
            return;
        if (base != 7 || t->src->kind != 6)
            return;
        if (!LurIsLinearAddress(loop, t) || QuerySideEffectHelper(t->src, 1))
            return;
    } else {
        if (!LurIsLinearAddress(loop, t) || QuerySideEffectHelper(t, 1))
            return;
        Tuple *s = t->src;
        if (((1u << s->kind) & 6) == 0 ||
            ((QSym *)s->sym)->byte_8 != 3)
            return;
        Tuple *cand = LurTempDefIsMoveCandidate(loop, t);
        if (!cand || ItfPartialInterf(t->dst, cand))
            return;
    }
    LurPushBMoveCandidate(t, (tagBLOCK *)&tls_efc4);
}
