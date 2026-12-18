// Lowering: the machine-description register constraints of an instruction.
#include "globopt.h"

extern signed char g_1000690a[];
extern signed char g_10006910[], g_10006911[], g_10006912[];
extern int g_1000690a_flags;

void __fastcall LoMdAddMissingDsts(Tuple *t);
void __fastcall LoMdAddCopy(Tuple *t, Tuple *src, Tuple *dst, Tuple *where);
unsigned __fastcall LoMdGetDstRegConstraint(Tuple *t, Tuple *dst);
unsigned __fastcall LoMdGetSrcRegConstraint(Tuple *t, Tuple *src);
unsigned char __fastcall LoMdDstMustBeReg(Tuple *t, Tuple *dst);
tagSYM *__fastcall SymMakeTmpVar(int size);
Tuple *__fastcall MakeReg(unsigned opcode, TupleType type, tagSYM *sym);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst, Tuple *with);

unsigned char __fastcall LoMdSrcMustBeReg(Tuple *t, Tuple *s, int n);

// @ 0x10144830 open schedule: the original runs the destination pass before the source pass and shares one insert-a-copy tail; this build duplicates that tail and orders the two loops differently
void __fastcall LoMdLegalizeNotSimpleInstr(Tuple *t)
{
    int idx = t->opcode * 11;
    if (g_10006910[idx] == 0)
        return;
    LoMdAddMissingDsts(t);
    int ndst = g_10006912[idx];
    int nsrc = g_10006911[idx];
    if (ndst < 0) {
        unsigned low = t->type.bits & 0xfff;
        ndst = low == 1 ? 3 : 2;
    }
    int i = 0;
    for (Tuple *p = t->dst; p && i < ndst; p = p->next, ++i) {
        if (p->kind != 1) {
            if (LoMdDstMustBeReg(t, p)) {
                unsigned constraint = LoMdGetDstRegConstraint(t, p);
                if (constraint && p->reg != (tagSYM *)constraint) {
                    TupleType ty = p->type;
                    tagSYM *tmp = SymMakeTmpVar(ty.bits & 0xfff);
                    Tuple *reg = MakeReg(0x4fb, ty, tmp);
                    LoMdAddCopy(t, 0, reg, p);
                    ReplaceDst(t, p, reg);
                }
            }
        }
    }
    i = 0;
    for (Tuple *p = t->src; p && i < nsrc; p = p->next, ++i) {
        if (p->kind != 1) {
            if (!LoMdSrcMustBeReg(t, p, i))
                continue;
            unsigned constraint = LoMdGetSrcRegConstraint(t, p);
            if (constraint && p->reg != (tagSYM *)constraint) {
                TupleType ty = p->type;
                tagSYM *tmp = SymMakeTmpVar(ty.bits & 0xfff);
                Tuple *reg = MakeReg(0x4fb, ty, tmp);
                LoMdAddCopy(t, 0, reg, p);
                ReplaceSrc(t, p, reg);
            }
        }
    }
}
