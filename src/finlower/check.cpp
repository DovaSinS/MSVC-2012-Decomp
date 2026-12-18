// Lowering: deciding whether a call's return can become a jump.
struct tagSYM;
struct tagPAS;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *ud_link;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *FindNext(Tuple *, unsigned char);
    static tagSYM *GetParameter(Tuple *, int);
    static Tuple *MakeSymSimple(tagSYM *);
    static void Free(Tuple *);
};

struct FuncOpts {
    char pad_0[0x394];
    unsigned flags394;
    unsigned flags398;
};

struct TlsState {
    char pad_0[0x850];
    FuncOpts *opts;
    char pad_854[0xdcf4 - 0x854];
    int dcf4;
    char pad_dcf8[0x1073c - 0xdcf8];
    int flag1073c;
    char pad_10740[0x123f4 - 0x10740];
    int flag123f4;
};
extern __declspec(thread) TlsState tls_0;

struct tagFUNC {
    char pad_0[8];
    char *body;
    char pad_c[0x5c - 0xc];
    unsigned char byte5c;
    char pad_5d[0x8c - 0x5d];
    int field8c;
    char pad_90[0xe4 - 0x90];
    int flage4;
    int flage8;
};

extern int FWvmSafe;
extern unsigned char RegAttrib[4];

extern "C" tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
extern "C" tagPAS *__fastcall ItfGetPas(unsigned);
extern "C" int __fastcall MscParamIsDead(Tuple *, int);
extern "C" Tuple *__fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *, Tuple *);

template <int N, class T> T *__fastcall AllocateArray(unsigned n);

// @ 0x1016cfe0 open other: complete body with all calls and paths, but after ten tries the compiler still picks different registers, stack slots, cold-block placement and branch order (793 bytes against 1150)
int __fastcall LoCheckCallRetToJmp(Tuple *instr, tagFUNC *func, Tuple *t, Tuple **first, Tuple ***array)
{
    TlsState *tls = &tls_0;
    if (!tls->dcf4)
        return 0;
    if (FWvmSafe)
        return 0;
    FuncOpts *opts = tls->opts;
    if (opts->flags394 & 0x4000000)
        return 0;
    if (func->flage4 & 0x1800)
        return 0;
    if (func->flage8 & 0x100)
        return 0;
    if (func->byte5c & 1)
        return 0;
    if (opts->flags394 & 0x100000)
        return 0;
    if (tls->flag1073c == 1)
        return 0;
    if (tls->flag123f4)
        return 0;
    if (opts->flags398 & 0x400)
        return 0;
    if (opts->flags398 & 0x1000)
        return 0;

    int limit = 0x20;
    if ((unsigned)*(int *)((char *)t + 0x48) > (unsigned)limit) {
        Tuple *x = t;
        while (x) {
            x = x->ud_link;
            if (!x)
                break;
            unsigned op = x->opcode;
            if (op == 0x595 || op == 0x590)
                break;
            unsigned char k = x->kind;
            if (k == 0x11 || k == 0xe)
                break;
        }
    }

    Tuple *d = t->dst;
    while (d && d->kind == 0xb)
        d = d->next;
    Tuple *s = t->src;
    while (s && s->kind == 0xb)
        s = s->next;

    Tuple *p = instr->next;
    int count = 0;
    int regnum = 0;
    Tuple *symSave = 0;
    while (p) {
        unsigned char k = p->kind;
        if (k == 0xf) {
            p = p->next;
            continue;
        }
        if (k == 0x1a)
            return 0;
        if (!(p->flags & 1))
            continue;
        Tuple *q = p->dst;
        if (!q)
            continue;
        if (q->kind != 1)
            return 0;
        tagSYM *sym = q->reg;
        symSave = (Tuple *)sym;
        int r = *(int *)((char *)sym + 0xc);
        r = *(int *)((char *)r + 0x20);
        regnum = r;
        int path = 0;
        if (r == 0xc)
            path = 1;
        else if (r == 5) {
            if (p->opcode == 0x13b)
                path = 2;
            else {
                tagSYM *xmm = MscGetCorrespondingXMMRegister(sym, 0);
                int xr = *(int *)((char *)xmm + 0x20);
                if (RegAttrib[xr * 4] & 1) {
                    p = p->next;
                    continue;
                }
            }
        }
        if (path != 1 && path != 2) {
            if (regnum != 5)
                return 0;
            p = p->next;
            if (!p)
                return 0;
            if (!first)
                return 0;
            *first = p;
            return 1;
        }

        tagPAS *pas = ItfGetPas(*(unsigned *)((char *)p + 0x24));
        if (!pas)
            continue;
        Tuple *x = *(Tuple **)((char *)pas + 4);
        unsigned char pk = *(unsigned char *)((char *)x + 8);
        if (pk == 0xc) {
        } else if (pk == 4 || pk == 5 || pk == 3 || pk == 6) {
            return 0;
        }
        Tuple *y = *(Tuple **)pas;
        if (!y) {
            if (!count)
                continue;
            y = (Tuple *)count;
        } else {
            y = *(Tuple **)((char *)x + 0x38);
            if (!y)
                return 0;
            y = *(Tuple **)((char *)y + 4);
        }

        if (*(unsigned char *)((char *)func->body + 0x20) & 0x40)
            return 0;
        int maxTuples = func->field8c << 3;
        if ((unsigned)count > (unsigned)maxTuples)
            return 0;
        if (array)
            *array = AllocateArray<7, Tuple *>((unsigned)count >> 3);

        Tuple *z = *(Tuple **)((char *)instr + 0x18);
        Tuple *prev = z;
        while (z) {
            unsigned op = z->opcode;
            if (op == 0x595 || op == 0x590)
                break;
            unsigned char zk = z->kind;
            if (zk == 0x11 || zk == 0xe)
                break;
            z = *(Tuple **)((char *)z + 0x18);
        }
        Tuple *start = Tuple::FindNext(*(Tuple **)((char *)func->body + 0), 0x17);
        int f48 = *(int *)((char *)p + 0x48);
        int slotCount = 0;
        if (0x20 < (unsigned)f48)
            slotCount = (unsigned)f48 / 8 + 1;
        if (MscParamIsDead(p, slotCount))
            return 0;
        Tuple *nxt = *(Tuple **)((char *)prev + 0x18);
        if (nxt == (Tuple *)count)
            return 0;
        if (nxt->opcode == 0x13b) {
            Tuple *dst = nxt->dst;
            if (dst->kind == 6 && dst->opcode == 0x4fe) {
                Tuple *a = *(Tuple **)((char *)dst + 0x30);
                a = *(Tuple **)((char *)a + 0x28);
                a = *(Tuple **)((char *)a + 0xc);
                if (*(int *)((char *)a + 0x20) == 5 && dst->field_38 == limit) {
                    tagSYM *sym = Tuple::GetParameter(start, slotCount);
                    Tuple *simple = Tuple::MakeSymSimple(sym);
                    Tuple *res = ItfUseInRange(simple, nxt, symSave, p);
                    Tuple::Free(simple);
                    if (res)
                        return 0;
                }
            }
        }
        if (array)
            (*array)[0] = nxt;
        limit += 8;
        p = nxt;
    }
    return 0;
}
