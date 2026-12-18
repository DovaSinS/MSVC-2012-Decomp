// Indirect points-to sets for a dereference operand (interf.obj).
#include "internal.h"

struct tagBLOCK;
struct tagPAS;

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagSYM *tls_ec58;
extern __declspec(thread) tagSYM *tls_ec5c;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) int *tls_ebfc;

struct DefPair {
    tagBV *field_0;
    tagSYM *field_4;
    int field_8;
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall GetSymsAliased(tagSYM *sym, int *out);
int __fastcall GetUserVarsAux(tagSYM *sym, tagBV *bv, int *result, int *count, int *out);
unsigned __fastcall GetDerefIndex(tagSYM *sym, tagSYM *base, tagBV *bv, unsigned index, int flag, int *out);
unsigned __fastcall SSGetPASIndex(tagSYM *sym);
unsigned __fastcall ComputeArrayIndexValue(tagSYM *sym, unsigned index);
void __fastcall ItfMarkParamDeref(tagSYM *sym);
void __fastcall ProcessOprGoingGlobal(Tuple *t, tagBV *bv);
void __fastcall ItfSetSymNum(tagSYM *sym);
tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

// The global list and the fresh-definition path are cold in the original; only their placement differs.
// @ 0x100d3150 open other: this reconstruction omits the tagSYMBOL/SSGetPASIndex branches of the original
unsigned __fastcall IndirPasAux(tagSYM *sym, tagBV *bv, unsigned index, tagBLOCK *block, int *out)
{
    int deref = 0;
    if (out)
        *out = 0;

    if (sym->field_18 == 0) {
        ItfMarkParamDeref(sym);
        if (((unsigned char *)sym)[9] & 8)
            return GetDerefIndex(sym, 0, bv, index, 0, out);
        return deref;
    }

    int aliased = 0;
    if (GetSymsAliased(sym, &aliased) == 0) {
        int count = 0;
        int result = 0;
        int n = GetUserVarsAux(sym, bv, &result, &count, &deref);
        if (n == -1 || count != 1)
            return deref;
        deref = 1;
        if (n == 0)
            return deref;
        if (n == -1)
            return deref;
        if (n == 1) {
            deref = (int)GetSymsAliased(sym, &aliased);
            return SSGetPASIndex((tagSYM *)deref);
        }
        deref = (int)ComputeArrayIndexValue(sym, index);
        return SSGetPASIndex((tagSYM *)deref);
    }

    // The global list of these definitions: create a fresh definition record.
    if (!tls_ec5c) {
        tagSYM *node = (tagSYM *)getmem(8, 0x64);
        node->field_34 = (int)tls_ec58;
        ((int *)node)[0x38 / 4] = (int)getmem(8, 8);
        tls_ec58 = node;
        tls_ec5c = node;
    }
    tagSYM *fresh = tls_ec5c;
    DefPair *pair = (DefPair *)fresh->field_38;
    pair->field_0 = 0;
    pair->field_4 = sym;
    ItfSetSymNum(fresh);
    if (out)
        *out = 1;
    ++tls_ec48;

    Tuple *scope = (Tuple *)sym->field_18;
    Tuple *next = (Tuple *)((char *)scope + 0x30);
    while (next) {
        ProcessOprGoingGlobal(next, bv);
        next = (Tuple *)((char *)next + 4);
    }
    return deref;
}
