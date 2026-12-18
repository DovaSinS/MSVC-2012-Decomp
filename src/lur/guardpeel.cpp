// Guard and peel a loop (lur.obj).
#include "lur.h"

struct tagFUNC;
struct tagBLOCK;
struct TupleList;
void __fastcall PogoLurGuardAndPeel(tagFUNC *fn, tagLOOP *loop, int count, Tuple **out);
void __fastcall PogoFixCBranch(Tuple *t, int kind);
int __fastcall LurMultipleExits(tagLOOP *loop);
Tuple *__fastcall LurDeriveExitLabel(tagLOOP *loop);
Tuple *__fastcall LurInsertTripCountCode(tagLOOP *loop, Tuple *t);
Tuple *__fastcall LurCreatePeelGuard(tagLOOP *loop, Tuple **out);
void __fastcall LurRemoveIvStride(tagLOOP *loop);
Tuple *__fastcall LurPeelBody(tagLOOP *loop, int a, Tuple *b, Tuple **out);
Tuple *__fastcall FindNextInstr(Tuple *t);
void __fastcall LurTieDupToOriginal(Tuple *dup, Tuple *orig);
void __fastcall LurRenameIvs(tagLOOP *loop, Tuple *t, int n);
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *t, int n, int m);
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *t, int n, int m);
Tuple *__fastcall LurGenerateNewStrideCode(tagLOOP *loop, Tuple *a, Tuple *b);
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t);
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *t, Tuple *a, Tuple *b);
void __fastcall LurRenameReductions(tagLOOP *loop, Tuple *t);
void __fastcall RemoveFromBranchList(void *list, void *entry);
void __fastcall AddToBranchList(void *entry, void *list);
Tuple *__fastcall LurNewBlock(tagFUNC *fn, Tuple *t);
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *t);
void __fastcall LurInitialModuloReductionCode(tagLOOP *loop, Tuple *t);
void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *dest, int n);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *src, TupleType type, Tuple *extra);
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_efa8;
extern __declspec(thread) int tls_efb0;

// @ 0x101728a0 open other: the guard/peel helper-call sequence and its cold blocks are not reproduced
Tuple *__fastcall LurGuardAndPeel(tagFUNC *fn, tagLOOP *loop, int count, Tuple **out, int flags)
{
    Tuple *exit = LurDeriveExitLabel(loop);
    if (tls_1073c == 2) {
        PogoLurGuardAndPeel(fn, loop, count, out);
        return *out;
    }
    if (!tls_efa8 && LurMultipleExits(loop)) {
        PogoFixCBranch(exit, 3);
        return exit;
    }

    Tuple *t = loop->header->field_8;
    Tuple *trip = LurInsertTripCountCode(loop, t->next);
    Tuple *guardOut = 0;
    Tuple *guard = LurCreatePeelGuard(loop, &guardOut);
    guard->prev = t->prev->dst;
    t->prev->dst->next = guard;
    loop->header->field_1c->dst = guardOut;
    guardOut->next = loop->header->field_1c;

    Tuple *label = Tuple::MakeLabel(newlabel());
    label->field_14 &= ~1u;
    label->field_2c |= 0x10;
    Tuple::InsertAfter(guard, label);

    if (!tls_1073c) {
        Tuple *copy = Tuple::Copy(t, 0);
        Tuple *repl = ReplaceSrc(t, copy, 0, t->type, 0);
        ReplaceSrc(repl, Tuple::MakeIntConst(t->type, count), 0, t->type, 0);
        void *branch = label->src;   // branch tuples keep their branch list at offset 0x30
        RemoveFromBranchList(branch, (void *)label->field_2c);
        AddToBranchList((void *)label->field_2c, branch);
    }

    Tuple *peeled = 0;
    if (tls_efa8)
        LurRemoveIvStride(loop);
    if (count > 0) {
        Tuple **p = 0;
        peeled = LurPeelBody(loop, count, (Tuple *)loop->latch, p);
        Tuple *a = FindNextInstr(*(Tuple **)((char *)loop->header + 0x14));  // header->field_14
        Tuple *b = FindNextInstr(peeled);
        LurTieDupToOriginal(peeled, b);
        if (tls_efb0 && LurMultipleExits(loop))
            LurGenFinalValueCode(loop, peeled, a, b);
        LurRenameReductions(loop, peeled);
        LurRenameIvs(loop, peeled, flags);
        LurModifyInterf(loop, peeled, 0, flags);
        LurRemoveExtraPrefetches(loop, peeled, 0, flags);
    } else {
        Tuple *nb = LurNewBlock(fn, t);
        ReplaceBranchTarget(nb, (Tuple *)label->field_2c, 0);
        LurFinalReductionCode(loop, peeled);
        LurInitialModuloReductionCode(loop, t);
    }
    if (!flags)
        *out = LurGenerateNewStrideCode(loop, peeled, 0);
    return *out;
}
