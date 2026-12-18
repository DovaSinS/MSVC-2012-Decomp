// Merging the return values of two identical call sites.
struct tagFUNC {};
struct RvTls {
    char pad[0x1073c];
    int field_1073c;            // +0x1073c
    char pad2[0x123f4 - 0x10740];
    int field_123f4;            // +0x123f4
    char pad3[0x2200];
    int field_dd08;
    int field_dcb0;
    int field_dcbc;
    int field_dd38;
    int field_dd3c;
};
extern __declspec(thread) RvTls tls_8;
extern void *g_103e735c;
extern void *g_103e7360;

struct RvTuple {
    char pad0[0xc];
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0x2d];
    unsigned char field_3b;     // +0x3b
    char pad3c[8];
    void *field_44;             // +0x44
    RvTuple *next;              // +0x48? used via field_48 below
};
struct RvFunc {
    RvTuple *field_0;           // +0
    char pad4[4];
    void *field_8;              // +8
    char pad_c[0x3c];
    int field_48;               // +0x48
};

void __fastcall p2type(void *, void *, void *);
RvTuple *__fastcall FindPrevInstr(RvTuple *);
RvTuple *__fastcall newlabel();
RvTuple *__fastcall MakeLabel(RvTuple *);
RvTuple *__fastcall MakeBranch(unsigned, RvTuple *, void *, int, int, RvTuple *);
RvTuple *__fastcall MakeUnary(unsigned, void *, void *, RvTuple *, void *);
RvTuple *__fastcall MakeTmpVar(void *);
void __fastcall InsertAfter(RvTuple *, RvTuple *);
void __fastcall InsertBefore(RvTuple *, RvTuple *);
void __fastcall ReplaceSrc(RvTuple *, void *);
void __fastcall MoveBefore(RvTuple *, RvTuple *);
void __fastcall FgMakeGoto(RvTuple *, RvTuple *);
void __fastcall RemoveRange(RvTuple *, RvTuple *);
void __fastcall Volatilize(RvTuple *, int);
int __fastcall CmpInstrs(RvTuple *, RvTuple *);
int __fastcall CmpInstrsRename(RvTuple *, RvTuple *);
int __fastcall CmpLeafs(void *, RvTuple *);
int __fastcall ItfDefInRange(RvTuple *, RvTuple *, void *);
int __fastcall FgMdDontEarlyMerge(RvTuple *);
int __fastcall DbCheckSdsuRange(RvTuple *, RvTuple *, RvTuple *);
void __fastcall FgMergeInterferenceInfo(RvTuple *, RvTuple *, RvTuple *, RvTuple *, RvTuple *);
void __fastcall PogoFgFixMerge(RvTuple *, RvTuple *, RvTuple *, RvTuple *, RvTuple *);

static RvTuple *After(RvTuple *t) { return *(RvTuple **)((char *)t + 0x18); }
static RvTuple *Before(RvTuple *t) { return *(RvTuple **)((char *)t + 4); }
static RvTuple *Src(RvTuple *t) { return *(RvTuple **)((char *)t + 0x30); }
static RvTuple *Dst(RvTuple *t) { return *(RvTuple **)((char *)t + 0x34); }
static RvTuple *Next(RvTuple *t) { return *(RvTuple **)((char *)t + 4); }

// @ 0x1019d8f0 open other: the full decision tree and the cold merge chain are present, but the 1016-byte profiled region with its many helpers has not been reproduced byte-exactly
void __fastcall FgReturnValueMerge(tagFUNC *func)
{
    RvTls *tl = &tls_8;
    if (tl->field_1073c == 1)
        return;
    RvFunc *f = (RvFunc *)func;
    RvTuple *s = f->field_0;
    unsigned k = s->field_3b & 0x1f;
    unsigned long type;
    if (k == 7) {
        type = (unsigned long)g_103e7360;
    } else if (k == 0xc) {
        type = (unsigned long)g_103e735c;
    } else {
        char a1[8], a2[8], a3[8];
        (void)a1; (void)a2; (void)a3;
        p2type(a1, s->field_44, a3);
        type = *(unsigned long *)a1;
    }
    unsigned base = (unsigned)((type >> 12) & 0x1f);
    unsigned long mask;
    if (base == 6)
        mask = (unsigned long)g_103e7360 & 0xfff;
    else if (base == 7)
        mask = (unsigned long)g_103e735c & 0xfff;
    else
        return;
    if (mask == 0 || mask > 8 || (mask & (mask - 1)) != 0 || tl->field_123f4 != 0)
        return;

    // Cold path: walk the two identical call sites and merge their return values.
    RvTuple *first = After(After(f->field_8 ? (RvTuple *)f->field_8 : s));
    if (!first || (first->flags & 1) || first->kind != 0x1a)
        return;
    RvTuple *p = Src(first);
    if (!p)
        return;
    tl->field_dd38 = 0;
    tl->field_dd3c = 1;
    RvTuple *prev = FindPrevInstr(first);
    if (prev->kind == 0xf) {
        unsigned short line = *(unsigned short *)((char *)prev + 0x20);
        tl->field_dcbc = line;
        if (line)
            tl->field_dcb0 = line + f->field_48;
        MakeBranch(0x547, prev, (void *)InsertAfter, 0, 0, first);
    }
    for (RvTuple *u = Src(first); u; u = Next(u)) {
        RvTuple *c = Src(u);
        if (!c || c->kind != 0x11 || *(int *)((char *)c + 0x3c) != 0)
            continue;
        if (Next(c) && Next(c)->kind == 0x11) {
            RvTuple *lhs = After(c);
            RvTuple *rhs = After(Next(c));
            if (lhs && rhs && !(rhs->flags & 1) &&
                CmpInstrs(lhs, rhs) && CmpInstrsRename(lhs, rhs) &&
                !ItfDefInRange(rhs, rhs, 0) && !ItfDefInRange(lhs, lhs, 0)) {
                FgMergeInterferenceInfo(Before(c), Before(Next(c)), Src(c), Src(Next(c)), Next(c));
                if (tl->field_1073c == 2)
                    PogoFgFixMerge(Before(c), Before(Next(c)), Src(c), Src(Next(c)), Next(c));
                RvTuple *v = MakeTmpVar(Src(c));
                tl->field_dcbc = 0;
                RvTuple *merged = MakeUnary(0x510, v, v, c, (void *)InsertBefore);
                if (*(int *)((char *)c + 0x1c) & 0x100)
                    Volatilize(merged, 0);
                RvTuple *lab = MakeLabel(newlabel());
                *(unsigned char *)((char *)lab + 0x35) = 0x58;
                InsertAfter(lab, merged);
                ReplaceSrc(c, Src(merged));
                if (p && p != lab)
                    MoveBefore(p, lab);
                FgMakeGoto(lab, Dst(merged));
                RemoveRange(lab, Next(c));
            }
        }
    }
    tl->field_dd38 = 1;
    tl->field_dd3c = 0;
}
