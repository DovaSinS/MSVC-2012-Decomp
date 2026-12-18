// Marking the conversions in a loop that can be hoisted out of it.

class Tuple;
struct tagLOOP { char data[1]; };

extern int tls_index;

void *__fastcall BvAllocPbv(int n);
void __fastcall SbvFree(void *set);
void __fastcall SbvSetBit(void *set, void *bit);
void __fastcall SbvCopy(void *dst, void *src);
void __fastcall SbvAnd(void *dst, void *src);
void __fastcall SbvOr(void *dst, void *src);
unsigned char __fastcall SbvTestBit(void *set, void *bit);
void *__fastcall SbvCreateFrom(void *set);
int __fastcall SbvNextEx(int *set, void *state);
void *__fastcall SymKeyToSym(int key);
unsigned char __fastcall LoptIsHoistableConvertCandidate(void *t);
void __fastcall LoptScratchClear();
void __fastcall LoptCalcClear();
void __fastcall LoptScratchPartialClear(void *t);
Tuple *__fastcall LoptGenExpression(void *type, void *a, void *b, void *c);
Tuple *__fastcall LoptCalcBinary(unsigned long op, Tuple *a, Tuple *b);
unsigned char __fastcall IsCompatibleWith(void *a, void *b);

#define P(t, off) (*(void **)((char *)(t) + (off)))
#define B(t, off) (*(unsigned char *)((char *)(t) + (off)))

// @ 0x101935a0 open schedule: the original walks the two instruction chains with edi/esi and keeps the bit-vector state in stack slots; the build differs in register allocation.
unsigned char __fastcall LoptMarkHoistableConverts(tagLOOP *loop)
{
    char *tls = *(char **)(*(char **)tls_index) + 8;
    if (!P(tls, 0xdda4) || !*(unsigned *)P(tls, 0xdda4))
        return 0;

    void *marks = BvAllocPbv(9);
    *(unsigned char *)((char *)marks + 4) = 9;
    bool changed = false;

    // First pass: mark every candidate in the loop's instruction chains.
    void *end = P(loop, 0x18);
    for (void *block = P(loop, 0x14); block && block != P(end, 0); block = P(block, 0)) {
        for (void *it = P(P(block, 0x1c), 4); it && it != P(block, 0x20); it = P(it, 4)) {
            if (LoptIsHoistableConvertCandidate(it)) {
                SbvSetBit(marks, P(P(P(it, 0x34), 0x24), 0x20));
                continue;
            }
            void *sym = P(it, 8);
            if (!sym)
                continue;
            if (!P(sym, 0x58)) {
                P(sym, 0x58) = BvAllocPbv(9);
                *(unsigned char *)((char *)P(sym, 0x58) + 4) = 9;
            }
        }
    }

    // Second pass: generate each marked expression and propagate the marks to its operands.
    for (void *block = P(loop, 0x14); block && block != P(end, 0); block = P(block, 0)) {
        void *candidates = P(P(loop, 0x10), 0x58);
        if (!candidates)
            continue;
        int key = SbvNextEx((int *)candidates, &tls);
        while (key != -1) {
            LoptScratchClear();
            void *sym = SymKeyToSym(key);
            void *def = P(P(sym, 0x1c), 0xc);
            Tuple *expr = LoptGenExpression(P(def, 0x10), P(tls, 0xddf0), 0, 0);
            void *scratch = P(P(tls, 0xddf0), 0x18);
            bool ok = B(scratch, 0xc) == 0x19;
            if (!ok) {
                unsigned op = *(unsigned *)P(scratch, 8);
                ok = op == 0x510 || op == 0x52e || op == 0x52d;
            }
            if (ok) {
                int k2 = SbvNextEx(0, &tls);
                while (k2 != -1) {
                    void *sym2 = SymKeyToSym(k2);
                    if (!SbvTestBit(marks, (void *)k2)) {
                        void *d2 = P(P(sym2, 0x1c), 0xc);
                        void *t2 = P(d2, 0x10);
                        if (IsCompatibleWith(&t2, (char *)expr + 0x10)) {
                            Tuple *g = LoptGenExpression(P(d2, 0x10), P(tls, 0xddf0), 0, 0);
                            Tuple *sum = LoptCalcBinary(0x52d, g, expr);
                            if (B(sum, 0xc) == 0x19 ||
                                *(unsigned *)P(sum, 8) == 0x510 ||
                                *(unsigned *)P(sum, 8) == 0x52c ||
                                *(unsigned *)P(sum, 8) == 0x52d) {
                                LoptScratchPartialClear(scratch);
                            }
                        }
                    }
                    k2 = SbvNextEx(0, &tls);
                }
            }
            key = SbvNextEx(0, &tls);
        }

        // Propagate the candidate sets from each instruction to the next.
        for (void *it = P(P(block, 0x1c), 4); it && it != P(block, 0x20); it = P(it, 4)) {
            if (LoptIsHoistableConvertCandidate(it))
                continue;
            void *sym = P(it, 8);
            if (sym && P(sym, 0x58)) {
                void *next = P(it, 4);
                if (next && next != P(block, 0x20)) {
                    void *ns = P(P(next, 8), 0x58);
                    if (ns) {
                        SbvCopy(ns, P(sym, 0x58));
                        SbvAnd(ns, marks);
                    }
                }
            }
        }
    }

    if (changed) {
        SbvFree(marks);
        void *extra = P(P(loop, 0x10), 0x58);
        if (extra) {
            SbvFree(extra);
            P(P(loop, 0x10), 0x58) = 0;
        }
        for (void *block = P(loop, 0x14); block && block != P(end, 0); block = P(block, 0)) {
            if (P(block, 0x58)) {
                SbvFree(P(block, 0x58));
                P(block, 0x58) = 0;
            }
        }
    }
    return changed;
}
