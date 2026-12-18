// Cleaning up a loop after global optimisation: rewriting induction-variable updates and availability.

class Tuple;
struct TupleType { unsigned bits; };
struct tagLOOP { char data[1]; };
struct tagFUNC { char data[1]; };

extern int tls_index;
extern Tuple *g_103e78fc;

Tuple *__fastcall FindPrevInstrBB(void *bb, void *loop);
unsigned char __fastcall IsCompatibleWith(void *t, void *type);
void *__fastcall BvAllocPbv(int n);
unsigned char __fastcall LoptIsRegionConstant(void *t);
void __fastcall GoptUpdateAvail(void *t, int kind);
void __fastcall GoptCopyPropagation(void *t, void *unused);
void __fastcall GoptRehashLexicalHelper(void *t, void *a, void *b, void *c, unsigned char d);
int __fastcall SbvNextEx(int *set, void *state);
void *__fastcall SymKeyToSym(int key);
void __fastcall SbvSetBit(void *set, void *bit);
void __fastcall HshAddToKillList(void *list, void *t);
void *__fastcall CmpLeafs(void *a, void *b);
unsigned char __fastcall LoptIsLoopLiveIn(void *t);
void *__fastcall ReplaceSrc(void *t, void *src, void *old);

#define P(t, off) (*(void **)((char *)(t) + (off)))

// @ 0x10102030 open layout: the original moves a 145-byte cold block away and uses a different register allocation and frame.
void __fastcall LoptCleanUpLoop(tagLOOP *loop, tagFUNC *func)
{
    if (!FindPrevInstrBB(P(loop, 0xc), 0))
        return;
    void *prev = FindPrevInstrBB(P(loop, 0xc), 0);
    if (*(unsigned char *)((char *)prev + 0xc) != 0x11 || !P(prev, 0x3c) ||
        (*(unsigned char *)((char *)prev + 0xd) & 8))
        return;
    void *first = P(P(P(P(prev, 0x30), 4), 0x24), 0x18);
    if (!first || *(unsigned *)P(first, 8) != 0x53d)
        return;

    void *second = FindPrevInstrBB(P(loop, 0x18), 0);
    if (!second || *(unsigned char *)((char *)second + 0xc) != 0x11 || !P(second, 0x3c))
        return;
    void *other = P(P(P(P(second, 0x30), 4), 0x24), 0x18);
    if (!other || *(unsigned *)P(other, 8) != 0x53d)
        return;
    if (IsCompatibleWith((char *)first + 0x10, g_103e78fc))
        return;

    char *tls = *(char **)(*(char **)tls_index) + 8;
    if (P(tls, 0xdd8c) && *(unsigned *)P(tls, 0xdd8c)) {
        void *set = BvAllocPbv(9);
        *(unsigned char *)((char *)set + 4) = 9;
        P(tls, 0xde08) = set;
    }

    void *limit = P(P(loop, 0x10), 0x20);
    void *it = P(P(loop, 0x10), 0x1c);
    it = P(it, 4);
    while (it != limit) {
        if (*(unsigned *)P(it, 8) == 0x510) {
            it = P(it, 4);
            continue;
        }
        if (LoptIsRegionConstant(P(it, 0x34)))
            break;
        it = P(it, 4);
    }

    void *end = P(loop, 0x18);
    void *j = P(loop, 0x14);
    if (j != P(end, 0)) {
        void *list = P(P(j, 0x1c), 4);
        if (list != P(j, 0x20) && (*(unsigned char *)((char *)list + 0xd) & 1)) {
            GoptUpdateAvail(list, 1);
            list = P(list, 4);
            while (list != P(j, 0x20)) {
                if (*(unsigned *)P(list, 8) == 0x510) {
                    if (*(unsigned char *)((char *)P(list, 0x30) + 0xc) == 7)
                        GoptUpdateAvail(list, 0);
                } else if (*(unsigned char *)((char *)list + 0x25) == 4) {
                    GoptRehashLexicalHelper(list, 0, 0, 0, 1);
                    *(unsigned char *)((char *)list + 0x25) = 0;
                }
                list = P(list, 4);
            }
        }
    }

    void *k = P(loop, 0x14);
    if (k != P(end, 0)) {
        void *p = P(P(k, 0x1c), 4);
        while (p != P(k, 0x20)) {
            GoptCopyPropagation(p, 0);
            p = P(p, 4);
        }
        *(unsigned *)P(tls, 0xde44) = 0;
    }

    void *node = P(P(loop, 0x10), 0x54);
    P(tls, 0xde08) = node;
    if (!node)
        return;
    void *cur = P(node, 0x30);
    while (cur) {
        if (*(unsigned char *)((char *)cur + 0xc) == 7)
            cur = P(cur, 4);
        else if (P(cur, 4))
            cur = P(cur, 4);
        else
            return;
        if ((P(cur, 0x28) || P(cur, 0x2c))) {
            int key = SbvNextEx((int *)P(tls, 0xde08), &tls);
            void *sym = 0;
            while (key != -1) {
                sym = SymKeyToSym(key);
                if (*(unsigned *)P(P(sym, 0x1c), 4) == 0x510)
                    break;
                key = SbvNextEx(0, &tls);
            }
            if (key != -1) {
                if (!P(sym, 0x1c) || *(unsigned *)P(P(sym, 0x1c), 4) != 0x510)
                    SbvSetBit(P(P(P(P(sym, 0x1c), 4), 0x24), 0x20), first);
            }
        }
        if (*(unsigned *)P(cur, 8) == 0x54d) {
            void *leaf = P(cur, 0xc);
            if (*(unsigned char *)((char *)leaf + 0xc) == 2) {
                if (CmpLeafs(P(leaf, 4), first) && LoptIsLoopLiveIn(leaf)) {
                    void *a = CmpLeafs(P(P(tls, 0xde08), 0x30), leaf);
                    void *b = CmpLeafs(P(P(P(tls, 0xde08), 0x30), 4), leaf);
                    void *rep = ReplaceSrc(first, a ? a : b, 0);
                    GoptRehashLexicalHelper(rep, 0, 0, 0, 0);
                    *(unsigned char *)((char *)rep + 0xd) |= 8;
                }
            }
        } else if (*(unsigned *)P(cur, 8) > 0x5bb && *(unsigned *)P(cur, 8) < 0x71d) {
            unsigned op = *(unsigned *)P(cur, 8);
            if (op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af) {
                void *d = P(P(cur, 0x34), 0x24);
                void *c = P(P(cur, 0x30), 0x24);
                if (P(c, 0x20) || P(d, 0x20))
                    HshAddToKillList(c, P(d, 0x20));
            }
        }
    }
}
