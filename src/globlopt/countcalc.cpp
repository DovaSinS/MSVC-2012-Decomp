// Counting the calculator expression of a loop, inserting the conversions the count needs.

class Tuple;
class TupleType { public: unsigned bits; };
struct tagSYM;

extern int tls_index;
extern Tuple *g_103e7904;

void __fastcall LoptCalcClear();
Tuple *__fastcall MakeTmpBinary(void *op, void *a, void *b, void *c, void *d, void *pos, void *extra);
Tuple *__fastcall MakeIntConst(void *type, void *where, void *a, void *pos, void *extra);
Tuple *__fastcall MakeSym(void *op, void *type, void *sym, void *extra);
void __fastcall SduReplicatePureTree(void *src, void *dst, void *a, void *b);
void __fastcall RdrAddCvts(void *out, void *in, void *type, void *t);
Tuple *__fastcall InsertBefore(void *where, void *t);
Tuple *__fastcall ReplaceDst(void *t, void *dst, void *old);
void __fastcall OptInstrExpr(void *t);
Tuple *__fastcall Init(void *type, void *base, void *width, void *align);

#define TDST(t) (*(Tuple **)((char *)(t) + 0x34))
#define TLEFT(t) (*(Tuple **)((char *)(t) + 0x10))
#define TFIELD24(t) (*(void **)((char *)(t) + 0x24))

// @ 0x1008b4c0 open other: the original keeps the sorted-node list in esi and the result in ebx with profile-driven block order; the build differs in frame and register allocation.
Tuple *__fastcall LoptCountCalculator(Tuple *a, Tuple *b, Tuple *c, Tuple *d, TupleType type,
                                      unsigned char e, unsigned char f, unsigned char g, unsigned char h)
{
    LoptCalcClear();
    char *tls = *(char **)(*(char **)tls_index) + 8;
    Tuple *sorted = *(Tuple **)(tls + 0xdde0);
    Tuple *result = 0;
    Tuple *last = 0;
    bool bl = false;

    if (!h) {
        if (e) {
            result = MakeTmpBinary((void *)0x52d, (void *)type.bits, b, 0, b, (void *)InsertBefore, sorted);
            if (e) {
                Tuple *k = MakeIntConst(&type, (void *)type.bits, b, (void *)InsertBefore, sorted);
                result = MakeTmpBinary((void *)0x52d, k, TDST(result), result, 0, (void *)InsertBefore, sorted);
            }
            if (f || g != 0 || d) {
                Tuple *cv = TDST(result);
                if ((type.bits & 0x1f000) == 0x1000) {
                    TupleType t;
                    Init(&t, (void *)(type.bits & 0xfff), (void *)2, (void *)2);
                    Tuple *v = *(Tuple **)&t;
                    RdrAddCvts(&t, &cv, &t, &v);
                    result = v;
                } else {
                    unsigned base = type.bits & 0xfff;
                    unsigned shift = (type.bits >> 12) & 0x1f;
                    if (base > 4 && (((1U << shift) & 0x1e) != 0)) {
                        TupleType t;
                        Init(&t, (void *)base, (void *)2, (void *)shift);
                        if (*(void **)&t != (void *)type.bits)
                            result = *(Tuple **)&t;
                    }
                }
                if (!bl && !h) {
                    Tuple *k = MakeIntConst(&type, (void *)type.bits, b, (void *)InsertBefore, sorted);
                    result = MakeTmpBinary((void *)0x52c, k, TDST(result), result, 0, (void *)InsertBefore, sorted);
                }
                if ((void *)type.bits == (void *)g_103e7904) {
                    if (!h) {
                        SduReplicatePureTree(&e, &h, TFIELD24(TDST(result)), 0);
                        LoptCalcClear();
                        Tuple *node = *(Tuple **)((char *)sorted + 0x18);
                        while (node) {
                            Tuple *next = *(Tuple **)((char *)node + 4);
                            InsertBefore(sorted, node);
                            last = next;
                            node = next;
                        }
                        result = last ? last : *(Tuple **)((char *)sorted + 0x18);
                        void *sym = TFIELD24(TDST(result));
                        Tuple *s = MakeSym((void *)0x4fc, *(void **)((char *)sym + 4), sym,
                                           *(void **)((char *)TDST(result) + 0x10));
                        *(unsigned *)((char *)s + 0x24) = 0;
                        ReplaceDst(result, s, last);
                        OptInstrExpr(result);
                        return *(Tuple **)((char *)sorted + 0x18);
                    }
                }
            }
        }
    }
    if (!f && g == 0 && !d && *(unsigned char *)((char *)a + 0xc) == 7)
        bl = true;
    if (!h) {
        result = MakeTmpBinary((void *)0x52c, (void *)type.bits, b, 0, a, (void *)InsertBefore, sorted);
        result = MakeTmpBinary((void *)0x52c, MakeIntConst(&type, g_103e7904, a, (void *)InsertBefore, sorted),
                               TDST(result), result, 0, (void *)InsertBefore, sorted);
    }
    return result;
}
