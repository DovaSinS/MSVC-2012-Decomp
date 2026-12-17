// Making a protected copy of a symbol (buffer-overrun checking / BGI).
// @ 0x101c4430 open other: 1313 bytes, ~30 call sites; the original's register/stack lifetimes across those calls are not reproduced
struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagSYMTAB;
struct tagPROBEINFO;
enum tagMEMPOOL;
class TupleType { public: unsigned bits; };
class Tuple;

struct BgiTlsNode {
    BgiTlsNode *next;
    tagSYMBOL *sym;
    int field8;
};
extern __declspec(thread) BgiTlsNode *tls_10728;

struct tagSYM {
    char pad0[4];
    tagSYMBOL *sym;
    unsigned char opcode;
    char pad9[0x1b];
    int field_24;
    char pad28[0x10];
    tagSYM *userVar;
};
struct tagSYMBOL {
    char pad0[4];
    char *name;
    unsigned char flags_b;
    char padc[0x14];
    unsigned char flags_20;
    char pad21[0x1a];
    unsigned bits3b;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    tagSYMBOL *sym;
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

typedef void (__fastcall *TupleBinOp)(Tuple *, Tuple *);

TupleType __fastcall p2type(unsigned long, unsigned short, unsigned short);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, unsigned long, unsigned int, unsigned char);
tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned int, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, TupleBinOp, Tuple *);
void __fastcall ChangeSymbolAlignment(tagSYMBOL *, unsigned);
bool __fastcall EquivType(TupleType &, TupleType &);
Tuple *__fastcall MakeExcept(unsigned long, TupleType);
Tuple *__fastcall AppendDst(Tuple *, Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, TupleBinOp, Tuple *);
Tuple *__fastcall MakeDataAddr(unsigned long, tagSYM *);
Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
Tuple *__fastcall MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, TupleBinOp, Tuple *);
unsigned __fastcall LoGetCorrectOprAlignment(Tuple *, unsigned, unsigned);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
tagPROBEINFO *__fastcall PogoSetCallIntrInfo(Tuple *, unsigned);
bool __fastcall PogoMdIntrinIsCall(unsigned short);
bool __fastcall CgiIntrinProducesFlow(unsigned short);
Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, TupleBinOp, Tuple *);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
void __fastcall SymSetAddrTaken(tagSYM *);
extern "C" unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);
extern void *SymExtractOpcode[];
extern int g_10027f48, g_10016808, g_103e79a4, g_103e79a0;
extern "C" int sprintf_s(char *, unsigned, const char *, ...);
char *getmem(unsigned, unsigned);

tagSYMBOL *__fastcall BGIMakeProtectedCopy(tagFUNC *pFunc, Tuple *p2, tagSYM *sym, Tuple *t, Tuple *insertAt, Tuple **ppOut)
{
    tagSYMBOL *A = sym->sym;
    unsigned a3b = A->bits3b & 0x1f;
    unsigned base = (t->type.bits >> 12) & 0x1f;
    tagFUNC *func = pFunc;
    Tuple *saved = t;
    unsigned size;
    if (base == 6 || base == 7)
        size = (unsigned)sym->field_24;
    else
        size = t->type.bits & 0xfff;
    if (A->flags_20 & 8) {
        BgiTlsNode *node = tls_10728;
        if (node && node->sym != A) {
            node = node->next;
            if (node) {
                TupleType tt = p2type((unsigned long)node->field8, 6, 6);
                a3b = 6;
                saved = MakeIndir(0x4fe, tt, (tagSYM *)tt.bits, 0, t, 0, 0, 0xff);
                tagSYMBOL *nn = newnametab((tagSYMTAB *)((char *)func + 0x18), a3b, (long)a3b, 1, (tagMEMPOOL)0, 1, A->flags_20 & 0x44000000, 0);
                A = sym->sym;
                func = (tagFUNC *)A;
                if (A->name) {
                    char *nm = A->name;
                    unsigned len = 0;
                    while (nm[len]) len++;
                    char *buf = (char *)getmem(0, len + 13);
                    sprintf_s(buf, len + 13, (const char *)g_10016808, A->name);
                    nn->name = buf;
                    nn->flags_b = sym->opcode;
                    tagSYM *uv = SymMakeUserVar(nn);
                    sym->userVar = uv;
                    TupleType vt = { (unsigned)uv->opcode & 0xfff };
                    SymMakeEquiv(uv, vt, 0, (long)uv->opcode);
                    unsigned eb = (vt.bits >> 12) & 0x1f;
                    if (eb != 6 && eb != 7)
                        MakeUnary(0x510, vt, (Tuple *)sym, insertAt, (TupleBinOp)Tuple::InsertBefore, (Tuple *)sym);
                }
            }
        }
    }
    return A;
}
