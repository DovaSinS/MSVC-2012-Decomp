// Generating a tuple expression, reusing an equivalent expression where the type system allows it.

class Tuple;
class TupleType { public: unsigned bits; };

extern int tls_index;
extern void InsertBefore();

unsigned long __fastcall LoptTranslateOpcode(unsigned long op);
unsigned char __fastcall IsCompatibleWith(void *a, void *b);
unsigned char __fastcall IsOpcodeSignSensitive(unsigned long op);
Tuple *__fastcall LoptGenExpression(TupleType type, Tuple *a, Tuple *b, unsigned char c);
Tuple *__fastcall MakeTmpBinary(void *op, void *a, void *b, void *c, void *d, void *pos, void *extra);
Tuple *__fastcall MakeTmpUnary(void *op, void *a, void *b, void *c, void *d, void *pos, void *extra);
unsigned char __fastcall EquivType(void *a, void *b);
Tuple *__fastcall LoptSearchScalarReplaceHash(void *sym);
Tuple *__fastcall Copy(Tuple *t, int zero);
void *__fastcall GoptMakeEquivSym(void *sym, void *a, void *b, void *flag);
unsigned char __fastcall LoptIsLoopLiveIn(Tuple *t);
unsigned char __fastcall SbvTestBit(void *set, void *bit);
void *__fastcall GoptGetAvailbleAssign(void *tls, void *sym);
void __fastcall LoptChangeLeafType(Tuple *t, void *type);
Tuple *__fastcall MakeIndir(void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h);
void __fastcall GoptUpdateAvail(void *t, int kind);

#define P(t, off) (*(void **)((char *)(t) + (off)))
#define B(t, off) (*(unsigned char *)((char *)(t) + (off)))

// @ 0x100cd090 open layout: the original moves an 80-byte cold block away and keeps the tuple in edi; the build differs in register allocation and frame.
Tuple *__fastcall LoptGenExpression(TupleType type, Tuple *a, Tuple *b, unsigned char c)
{
    Tuple *t = a;
    void *translated = 0;
    if (!t)
        return 0;
    unsigned char cls = B(t, 0xc);
    if (((2U << cls) & 6) != 0 && P(P(t, 0x24), 0x1c)) {
        void *def = P(P(t, 0x24), 0x1c);
        unsigned op = *(unsigned *)P(def, 4);
        if (op == 0x512)
            translated = def;
        else if (op == 0x51a || op == 0x538 || (op > 0x538 && op <= 0x53c)) {
            translated = (void *)LoptTranslateOpcode(op);
            void *symType = P(t, 8);
            if (IsCompatibleWith(&symType, &type)) {
                unsigned shift = ((*(unsigned *)&type >> 12) & 0x1f);
                if (((1U << shift) & 0x1e) == 0 || !IsOpcodeSignSensitive((unsigned long)translated)) {
                    if ((unsigned long)translated == 0x514) {
                        Tuple *lhs = LoptGenExpression(type, (Tuple *)P(P(def, 0xc), 4), b, c);
                        Tuple *rhs = LoptGenExpression(type, (Tuple *)P(P(def, 0xc), 4), b, c);
                        if (rhs) {
                            t = MakeTmpBinary(translated, lhs, rhs, P(def, 8),
                                              (void *)InsertBefore, (void *)type.bits, b);
                        }
                    } else if ((2U << cls) & 6) {
                        void *child = P(def, 0xc);
                        Tuple *lhs = LoptGenExpression(type, (Tuple *)P(child, 4), b, c);
                        Tuple *rhs = LoptGenExpression(type, (Tuple *)P(child, 4), b, c);
                        t = MakeTmpBinary(translated, lhs, rhs, P(def, 8), (void *)InsertBefore, (void *)type.bits, b);
                    }
                }
            }
        }
    }

    if (t && B(t, 0xc) == 7 && EquivType(&type, (char *)t + 0x10)) {
        if (*(unsigned *)&type == *(unsigned *)P(t, 0x10))
            return t;
        if (*(unsigned char *)P(P(t, 0x24), 0x3a) & 0x80) {
            Tuple *found = LoptSearchScalarReplaceHash(P(t, 0x24));
            if (!found)
                return t;
        }
        if (!EquivType(&type, (char *)t + 0x10)) {
            void *symType = P(t, 0x10);
            if (IsCompatibleWith(&symType, &type)) {
                Tuple *cp = Copy(t, 0);
                P(cp, 0x24) = GoptMakeEquivSym(P(cp, 0x24), &type, translated, &cls);
                P(cp, 0x10) = &type;
                t = cp;
            }
        }
    }

    if (c == (unsigned char)translated) {
        if (P(P(t, 0x24), 0x1c)) {
            char *tls = *(char **)(*(char **)tls_index) + 8;
            if (!SbvTestBit(P(tls, 0xde28), P(P(t, 0x24), 0x20)) && !LoptIsLoopLiveIn(t)) {
                void *def = P(P(t, 0x24), 0x1c);
                unsigned char dcls = B(def, 0xc);
                if (((2U << dcls) & 6) != 0) {
                    void *child = P(def, 0x24);
                    if (P(child, 0x18) == translated) {
                        if (((2U << dcls) & 0x60) == 0)
                            def = P(def, 4);
                        else
                            return t;
                    }
                }
            }
        } else if (GoptGetAvailbleAssign(*(char **)(*(char **)tls_index) + 8, P(t, 0x24))) {
            return t;
        }
    }

    if (translated) {
        if (*(unsigned *)P(translated, 8) == 0x514)
            LoptChangeLeafType(t, &type);
        t = MakeTmpUnary(translated, t, 0, (void *)InsertBefore, (void *)type.bits, b, P(t, 0x34));
    } else {
        void *sym = P(t, 0x24);
        if (sym && P(sym, 0x1c)) {
            void *def = P(sym, 0x1c);
            Tuple *arg = LoptGenExpression(type, (Tuple *)P(P(def, 0xc), 0x10), b, c);
            t = MakeIndir(P(def, 8), P(def, 0xc), P(def, 0x10), arg, P(t, 0x38), (void *)(int)c,
                          P(t, 0x28), (char *)t + 0x3c);
        }
    }
    return t;
}
