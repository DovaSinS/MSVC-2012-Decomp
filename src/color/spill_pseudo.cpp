// Spilling a pseudo-register across a live range (color.obj).

struct tagBV;
struct tagFUNC;
struct tagSYM;

enum GLOBREGLASS_ENUM {
    GRE_CLASS0 = 0
};
enum tagMEMPOOL {
    MEMPOOL_9 = 9
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct SymInfo {
    char pad_00[0x10];
    int field_10;               // 0x10
};

struct tagSYM {
    char pad_00[0x08];
    unsigned char kind;         // 0x08
    char pad_09[0x03];
    SymInfo *info;              // 0x0c
    char pad_10[0x08];
    struct Tuple *def;          // 0x18
    char pad_1c[0x04];
    unsigned long bit;          // 0x20
    int size;                   // 0x24
    int offset;                 // 0x28
};

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;                // 0x04
    char pad_08[0x04];
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char pad_0e[0x02];
    TupleType type;             // 0x10
    char pad_14[0x04];
    Tuple *prev;                // 0x18
    unsigned int flags2;        // 0x1c
    unsigned short line;        // 0x20
    char pad_22[0x02];
    tagSYM *sym24;              // 0x24
    tagSYM *sym28;              // 0x28
    char pad_2c[0x04];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall FindReg(Tuple *list, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *instr, tagSYM *sym);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                                          void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall Volatilize(Tuple *t, int v);
};

struct tagFUNC {
    char pad_00[0x48];
    unsigned int baseLine;      // 0x48
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall LoMoveOpcode(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
tagSYM *__fastcall SymMakeTmpReg(TupleType type);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

extern const int RegClass[];
extern __declspec(thread) unsigned int tls_dcb0;
extern __declspec(thread) unsigned int tls_dcbc;

// @ 0x101bb700 open 91% regalloc: whole body matches SpillPseudo frame (sub esp, 0x20); original keeps seen in ecx/slot and tests cur->kind at top of backward loop
tagSYM *__fastcall SpillPseudo(tagFUNC *func, GLOBREGLASS_ENUM cls, Tuple *t, tagBV *bv)
{
    tagBV *seen = BvAllocPbv(MEMPOOL_9);
    *(unsigned char *)((char *)seen + 4) = 9;
    Tuple *pickedInstr = 0;
    Tuple *pickedDst = 0;

    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == 1 && s->sym28->kind == 3)
            SbvSetBit(seen, s->sym28->bit);
    }

    Tuple *cur = t->prev;
    while (cur->kind != 0x19) {
        if (cur->flags & 1) {
            for (Tuple *d = cur->dst; d; d = d->next) {
                if (d->kind == 1 && d->sym28->kind == 3 &&
                    RegClass[d->type.BaseType()] == cls &&
                    !SbvTestBit(seen, d->sym28->bit)) {
                    pickedInstr = cur;
                    pickedDst = d;
                }
            }
            for (Tuple *s = cur->src; s; s = s->next) {
                if (s->kind == 1 && s->sym28->kind == 3)
                    SbvSetBit(seen, s->sym28->bit);
            }
        }
        cur = cur->prev;
    }

    SbvFree(seen);

    tagSYM *pseudo = pickedDst->sym28;
    Tuple *useInstr = t->next;
    Tuple *useOp = 0;
    while (useInstr) {
        if (useInstr->flags & 1) {
            Tuple *s = useInstr->src;
            while (s) {
                if (s->kind == 1 && s->sym28 == pseudo) {
                    useOp = s;
                    break;
                }
                s = s->next;
            }
            if (useOp)
                break;
        }
        useInstr = useInstr->next;
    }

    TupleType maxType = pickedDst->type;
    unsigned maxSize = pickedDst->type.Size();
    Tuple *reg = Tuple::FindReg(pickedInstr->src, pseudo);
    Tuple *def = reg ? reg->sym24->def : 0;
    while (def) {
        if (reg && reg->type.Size() > maxSize) {
            maxType = reg->type;
            maxSize = reg->type.Size();
        }
        reg = Tuple::FindReg(def->src, pseudo);
        def = reg ? reg->sym24->def : 0;
    }

    pickedDst->sym24 = SymMakeEquiv(pickedDst->sym24, maxType, maxSize, 0);
    Tuple *tmp = Tuple::MakeTmpVar(maxType);

    unsigned short line = pickedInstr->line;
    tls_dcbc = line;
    if (pickedInstr->line)
        tls_dcb0 = pickedInstr->line + func->baseLine;

    Tuple *store = Tuple::MakeUnary(LoMoveOpcode(maxType), maxType, tmp, pickedDst, Tuple::InsertAfter, pickedInstr);
    if (pickedDst->flags2 & 0x100)
        Tuple::Volatilize(store, 0);
    store->src->flags2 |= 0x4000;

    unsigned short useLine = useInstr->line;
    tls_dcbc = useLine;
    if (useInstr->line)
        tls_dcb0 = useInstr->line + func->baseLine;

    Tuple *load = Tuple::MakeTmpUnary(LoMoveOpcode(maxType), maxType, tmp, Tuple::InsertBefore, useInstr);
    load->dst->flags2 |= 0x4000;
    useOp->sym24 = SymMakeEquiv(load->dst->sym24, maxType, maxSize, 0);
    tagSYM *newPseudo = load->dst->sym24;

    for (Tuple *it = useInstr->next; it; it = it->next) {
        if (!(it->flags & 1))
            continue;
        for (Tuple *s = it->src; s; s = s->next) {
            if (s->kind == 1 && s->sym28 == pseudo) {
                tagSYM *s24 = s->sym24;
                if (s24->info == pseudo->info &&
                    (s24 == pseudo ||
                     (s24->offset < pseudo->size + pseudo->offset &&
                      pseudo->offset < s24->size + s24->offset))) {
                    Tuple *defOp = Tuple::FindDstSym(pseudo->def, pseudo);
                    unsigned short ds = defOp->type.Size();
                    unsigned short ss = s->type.Size();
                    tagSYM *tmpReg = SymMakeTmpReg(ds > ss ? defOp->type : s->type);
                    s->sym24 = SymMakeEquiv(tmpReg, s->type, s->type.Size(), 0);
                    defOp->sym24 = SymMakeEquiv(tmpReg, defOp->type, defOp->type.Size(), 0);
                    if (tmpReg->info->field_10 == 0)
                        tmpReg->def = pseudo->def;
                    else
                        SymSetSyDef(tmpReg, pseudo->def);
                }
                s->sym28 = newPseudo;
                if (s->flags2 & 0x4000)
                    return pseudo;
            }
        }
        for (Tuple *d = it->dst; d; d = d->next) {
            if (d->kind == 1 && d->sym28 == pseudo)
                d->sym28 = newPseudo;
        }
    }

    return pseudo;
}
