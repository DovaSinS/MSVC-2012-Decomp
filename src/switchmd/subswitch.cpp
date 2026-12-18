// Lowering of a switch whose cases are split into a sub-switch.
// @ 0x10155690 open other: the helper calls and the rare blocks at 0x102e014a/0x102e0160/0x102e0174/0x102e01a9 are not in the same order or registers as the original
#include "tuple.h"

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern unsigned g_103fa870;

struct CaseInfo {
    CaseInfo *field_0;
    CaseInfo *prev;                 // +4
    char pad_8[8];                  // the case range
    int value;                      // +0x10
    char pad_14[4];
    Tuple *target;                  // +0x18
    char pad_1c[4];
    __int64 *notes;                 // +0x20
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall MakeUnary(unsigned, Tuple *, TupleType, Tuple *, InsertFn, Tuple *);
Tuple *__fastcall MakePhysReg(unsigned, TupleType);
Tuple *__fastcall AppendDst(Tuple *, Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpCompare(TupleType, Tuple *, Tuple *, InsertFn);
Tuple *__fastcall MakeBranch(unsigned, unsigned char, Tuple *, Tuple *, Tuple *, InsertFn);
Tuple *__fastcall MakeBinary(unsigned, Tuple *, Tuple *, TupleType, InsertFn, Tuple *);
void __fastcall LoLowerTuple(Tuple *);
void __fastcall RemoveSwitch(Tuple *);
void __fastcall PogoSetSwitchBranchInfo(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *, __int64, __int64);

Tuple *__fastcall SwMdLowerSubSwitch(Tuple *t)
{
    int lowest = 0;
    __int64 rangeLo = 0, rangeHi = 0;
    __int64 cursorLo = 0, cursorHi = 0;
    Tuple *branch = 0;
    char *tls = *(char **)(__readfsdword(0x2c) + tls_index * 4);
    CaseInfo *node = (CaseInfo *)t->field_40;
    Tuple *tmp = LoMakeTmpVarReg(t->type);
    Tuple *cast = MakeUnary(0x13b, tmp, t->type, t->src, Tuple::InsertAfter, t);
    int profile = *(int *)(tls + 0x1073c);
    if (profile == 2) {
        Tuple *info = (Tuple *)((char *)t->field_28 + 0x1c);
        rangeLo = ((__int64 *)info)[0];
        rangeHi = ((__int64 *)info)[1];
    }
    if (node) {
        while (node) {
            if ((__int64)node->value - lowest == 1) {
                Tuple *inc = MakeUnary(0x75, tmp, t->type, t->src, Tuple::InsertAfter, cast);
                Tuple *reg = MakePhysReg(0x161, *(TupleType *)&g_103fa870);
                AppendDst(inc, reg);
                Tuple *zero = MakeIntConst(t->type, 0);
                Tuple *cmp = MakeTmpCompare(t->type, inc, zero, Tuple::InsertAfter);
                branch = MakeBranch(0x546, 1, node->target, cmp, cmp, Tuple::InsertAfter);
                lowest = node->value;
                LoLowerTuple(branch);
                LoLowerTuple(cmp);
                if (profile != 0) {
                    if (profile == 1) {
                        PogoSetSwitchBranchInfo(branch);
                    } else if (node->notes) {
                        __int64 a = node->notes[0], b = node->notes[1];
                        cursorLo += a;
                        cursorHi += b;
                        PogoAnnotateValueBranch(branch, rangeLo - cursorLo, rangeHi - cursorHi);
                    }
                }
            } else {
                if (node->prev == 0 && (t->field_50 & 2) == 0) {
                    Tuple *one = MakeIntConst(t->type, 0);
                    MakeBinary(0x29e, cast, one, t->type, Tuple::InsertAfter, t);
                }
                if ((t->field_50 & 2) == 0 && node->notes) {
                    Tuple *b = MakeBranch(0x547, 0, (Tuple *)t->field_3c, 0, 0, Tuple::InsertAfter);
                    LoLowerTuple(b);
                }
            }
            node = node->prev;
        }
    }
    Tuple *next = t->next;
    RemoveSwitch(t);
    return next;
}
