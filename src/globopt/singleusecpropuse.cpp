// Single-use copy propagation: record the uses of a definition (globopt.obj).
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                    // 0x00
    Tuple *next;                                     // 0x04
    int opcode;                                      // 0x08
    unsigned char kind;                              // 0x0c
    unsigned char flags;                             // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                  // 0x10
    int field_14;
    Tuple *prev;                                     // 0x18
    tagBLOCK *block;                                 // 0x1c
    unsigned short line;                             // 0x20
    unsigned short field_22;
    union {                                          // 0x24
        tagSYM *sym;
        struct { unsigned char field_24; unsigned char field_25;
                 unsigned char field_26; unsigned char field_27; };
    };
    int field_28;
    int field_2c;
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
    char rest[0x24];

    static unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
};

struct tagGOPTLIST {
    tagGOPTLIST *next;                               // 0x00
    Tuple *tuple;                                    // 0x04
    void *field_8;                                   // 0x08
    tagSYM *sym;                                     // 0x0c
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;                                 // 0x0c
    char field_10[0x14];
    int start;                                       // 0x24
    int end;                                         // 0x28
    char field_2c[0x24];
    tagGOPTLIST *field_50;                           // 0x50
    char field_54[8];
    tagGOPTLIST *uses;                               // 0x5c
    tagGOPTLIST *field_60;                           // 0x60
};

int __fastcall ItfTotalInterf(Tuple *, Tuple *);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *, void *);
void __fastcall GoptListAlloc();
unsigned char __fastcall GoptEquivable(TupleType, TupleType);
unsigned char __fastcall GoptQuickInstrDominates(Tuple *, Tuple *);
unsigned char __fastcall FPMOperationIsAllowed(int);
unsigned char __fastcall SduHasFloat(Tuple *);
extern __declspec(thread) tagGOPTLIST *tls_de70;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_123f4;
extern void *g_103e792c;

static tagGOPTLIST *__fastcall allocNode()
{
    GoptListAlloc();
    return 0;
}

// @ 0x1010d710 open other: a 946-byte profile-driven function; the original keeps the list nodes in its TLS free pool and places the equivable/interference checks in a cold piece, and the rebuild of the use chain differs
void __fastcall GoptSingleUseCpropUse(tagSYM *sym, Tuple *use, Tuple *def, unsigned char flag)
{
    Tuple *src = def->src;
    if (!src)
        return;
    if ((1u << src->kind & 6) == 0)
        return;

    if (src->sym == sym && flag == 0) {
        if (!sym->field_60 || *(int *)sym->field_60 == 0) {
            tagGOPTLIST *node = tls_de70;
            if (node) {
                tls_de70 = node->next;
                node->tuple = def;
                node->sym = 0;
            } else {
                node = allocNode();
            }
            node->next = sym->field_60;
            node->tuple = def;
            sym->field_60 = node;
            node->sym = sym;
            node->field_8 = use;
            return;
        }
        tagSYM *owner = sym->field_60->sym;
        if (owner != sym) {
            for (tagGOPTLIST *n = sym->field_60->next; n; n = n->next) {
                if (n->sym == sym)
                    break;
            }
        }
        return;
    }

    for (tagGOPTLIST *n = sym->uses; n; n = n->next) {
        Tuple *t = n->tuple;
        if (!t)
            continue;
        tagSYM *d = n->sym;
        if (!d)
            continue;
        if (d == sym)
            continue;
        if (sym->start + sym->end <= d->end || sym->end < d->start + d->end)
            continue;
        if (t->field_25 == 0xb)
            continue;
        if (ItfTotalInterf(def, t))
            continue;
        if (use->sym->end != t->sym->end)
            continue;
        if (use->type.BaseType() == 6 || use->type.BaseType() == 7 ||
            t->type.BaseType() == 6 || t->type.BaseType() == 7)
            continue;
        if (tls_123f4) {
            if (t->type.BaseType() == 5 && t->opcode == 0x510 &&
                use == g_103e792c) {
                Tuple *s = t->src;
                if ((1u << s->kind & 6) && s->sym &&
                    (Tuple *)s->sym->field_c && ((Tuple *)s->sym->field_c)->opcode == 0x514)
                    continue;
            }
            continue;
        }
        if (tls_1073c == 1)
            continue;
        if (!GoptEquivable(use->type, t->type))
            continue;
        if (Tuple::QuerySideEffectHelper(use, 0))
            continue;
        if (use->kind == 2 && (*(unsigned char *)&use->sym->field_c & 1))
            continue;
        if (Tuple::QuerySideEffectHelper(def, 1))
            continue;
        if (!GoptQuickInstrDominates(t, def))
            continue;
        if (!FPMOperationIsAllowed(0x15))
            continue;
        if (SduHasFloat(def))
            continue;
        def->field_25 = 0xa;
        sym->field_50 = GoptListPush(sym->field_50, t);
        t->field_25 = 0xb;
        return;
    }
}
