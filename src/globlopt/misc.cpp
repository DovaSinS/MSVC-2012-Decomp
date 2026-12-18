// Other global-optimisation helpers.  The bodies below are the right shape but
// the compiler's register/block choices still differ from the original.

class TupleType { public: unsigned bits; TupleType() : bits(0) {} TupleType(const TupleType &o) : bits(o.bits) {} };
struct tagSYM;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP { char pad_0[0x10]; tagBLOCK *block; };
struct tagGOPTLIST;

class Tuple {
public:
    void *vtable;         // 0x0
    Tuple *next;          // 0x4
    int opcode;           // 0x8
    unsigned char kind;   // 0xc
    unsigned char flags;  // 0xd
    char pad_e[0xb];      // 0xe
    Tuple *field_18;      // 0x18
    char pad_1c[8];       // 0x1c
    Tuple *field_24;      // 0x24
    char pad_28[8];       // 0x28
    Tuple *src;           // 0x30
    static Tuple *__fastcall MakeBlock();
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
};

unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *node);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
extern __declspec(thread) tagGOPTLIST *tls_ddc8;

// @ 0x10160be0 open schedule: the original keeps the node in edx across the call to GoptIsOnList and places the zero-return block in the cold area
unsigned char __fastcall LoptAddDeleteList(Tuple *t)
{
    tagGOPTLIST *list = tls_ddc8;
    if (!GoptIsOnList(list, t)) {
        tls_ddc8 = GoptListPush(list, t);
        return 1;
    }
    return 0;
}

void __fastcall GoptSimpleConstantFoldBlock(tagBLOCK *blk, tagFUNC *fn);
void __fastcall GoptRehashLexicalBlock(tagBLOCK *blk, unsigned char a, unsigned char b);
void __fastcall GoptOptimizeBlock(tagBLOCK *blk, tagFUNC *fn);
extern __declspec(thread) unsigned char tls_de58;
extern __declspec(thread) unsigned char tls_de60;

// @ 0x1015bb20 open schedule: the original pushes both stack arguments early and reserves a stack slot at the prologue
void __fastcall LoptOptimizeLandingPadPhase2(tagLOOP *loop, tagFUNC *fn)
{
    tagBLOCK *blk = loop->block;
    GoptSimpleConstantFoldBlock(blk, fn);
    GoptRehashLexicalBlock(blk, 0, 0);
    tls_de58 = 0;
    tls_de60 = 0;
    GoptOptimizeBlock(blk, fn);
}

Tuple *__fastcall LoptMakeIVorRC(TupleType type, const Tuple *a, const Tuple *b);
void __fastcall LoptReInitRC(Tuple *t, tagLOOP *loop);
extern __declspec(thread) void *tls_ddd4;

// 0x101a6210 ?LoptLftrMakeRC@@YIPAVTuple@@VTupleType@@KPAV1@1PAUtagLOOP@@@Z: old-style const
// mangling; not marked.
Tuple *__fastcall LoptLftrMakeRC(TupleType type, Tuple * const a, Tuple * const b, tagLOOP *loop)
{
    Tuple *r = LoptMakeIVorRC(type, a, b);
    if (r->field_24 != tls_ddd4)
        LoptReInitRC(r, loop);
    return r;
}

unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t, Tuple *b);

// @ 0x101a8560 open layout: the original moves the rare range-overlap blocks to a cold area at 0x102a054f
int __fastcall LoptHasMoreUses(Tuple *t, Tuple *b)
{
    if (LoptIsLoopLiveOut(t, b))
        return 1;
    Tuple *p = t->field_24;
    Tuple *q = p->field_24;
    if (!q)
        return 0;
    if (p != q)
        return 0;
    Tuple *r = q->field_18;
    if (!r)
        return 0;
    Tuple *s = r->src;
    if (!s)
        return 0;
    for (;;) {
        if (!LoptHasMoreUses(s, b))
            return 0;
        s = s->next;
        if (!s)
            return 1;
    }
}

// @ 0x101a6330 open schedule: the original keeps the symbol in edx across both Find calls and tests the loop condition at the top
Tuple *__fastcall LoptUseOrDefInRange(Tuple *t, Tuple *end, Tuple *symTuple)
{
    tagSYM *sym = (tagSYM *)symTuple->field_24;
    Tuple *stop = end->next;
    for (Tuple *s = t; s != stop; s = s->next) {
        if (s->flags & 1) {
            if (Tuple::FindSrcSym(s, sym))
                return s;
            if (Tuple::FindDstSym(s, sym))
                return s;
        }
    }
    return 0;
}

struct LengthenedSym { char pad_0[0x60]; Tuple *first; };

// @ 0x101a9ce0 open layout: the original places the opcode-0x514 comparison block at the end
unsigned char __fastcall LoptIsLengthened(Tuple *t)
{
    LengthenedSym *sym = (LengthenedSym *)t->field_24;
    Tuple *p = sym->first;
    if (!p)
        return 0;
    Tuple *q = p->next;
    if (q->opcode == 0x514)
        return 0;
    Tuple *r = q->src;
    if (!r)
        return 0;
    q = q->field_24;
    return ((unsigned short)q->opcode & 0xfff) > ((unsigned short)r->opcode & 0xfff);
}

unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);

// @ 0x1015a080 open layout: the original swaps the two operands in a late block and uses a different block order
unsigned char __fastcall LoptCombineInterf(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *x = b;
    Tuple *y = c;
    if (GoptInstrDominates(x, y)) {
        Tuple *p = x->next;
        if (p->next == y)
            return 0;
        Tuple *tmp = x; x = y; y = tmp;
    }
    return ItfUseOrDefInRange(y, x, a) != 0;
}
