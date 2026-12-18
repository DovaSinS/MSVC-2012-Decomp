// Other MSIL helpers: metadata, stack fixups and label tables.
#include "fleet/tuple_s026.h"

struct tagCORSIG;
struct tag_TARGETFIXUPLIST;

extern unsigned long g_103fa16c;
extern unsigned long g_103fa170;

// @ 0x101fe370 open other: the RVA-map record layout and the global base pointer are not fully reconstructed
void __fastcall MSILInitRvaMapElem(tagCILMETASCOPE *scope)
{
    char *base = (char *)g_103fa16c;
    unsigned long n = g_103fa170;
    for (unsigned long i = 0; i < n; ++i) {
        base += 0x20;
    }
}

// @ 0x10201380 open other: the expression-untangling walk is not fully reconstructed
Tuple * __fastcall MSILUntangleExprs(Tuple *first, Tuple *where)
{
    Tuple *result = first;
    if (result)
        result = result->next;
    return result;
}

// @ 0x101fdaf0 open other: the fixup-list walk and target-label lookup are not fully reconstructed
Tuple * __fastcall MSILHandleNonEmptyStack(Tuple *first, unsigned int count,
                                            tag_TARGETFIXUPLIST **fixups, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fcec0 open type: the debug-info record layout is not fully reconstructed
void __fastcall MSILCreateSsrExtEntry(char *a, char *b, unsigned int c, unsigned int d,
                                       unsigned int e, tagCORSIG *sig, int f, unsigned long g,
                                       void *h, int i, char j, const unsigned char *k, unsigned long m)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)sig; (void)f;
    (void)g; (void)h; (void)i; (void)j; (void)k; (void)m;
}

// @ 0x101fa440 open other: the metadata scan that builds the label-offset list is not fully reconstructed
tagLABELOFFSETLIST * __fastcall MSILBuildLabelOffsetList(tagCILMETASCOPE *scope, tagFUNC *func,
                                                          unsigned char *p, unsigned int count)
{
    (void)scope; (void)func; (void)p; (void)count;
    return 0;
}

// @ 0x101fa600 open other: the local-symbol table construction is not fully reconstructed
unsigned int __fastcall MSILBuildLocalSyms(tagFUNC *func, unsigned int *a, unsigned int *b,
                                           tagCORSIG **sigs, int c, int d, char **e)
{
    (void)func; (void)a; (void)b; (void)sigs; (void)c; (void)d; (void)e;
    return 0;
}

// @ 0x101ff600 open other: the metadata token lookup that builds a symbol is not fully reconstructed
tagSYMBOL * __fastcall MSILMakeTokenSym(tagCILMETASCOPE *scope, unsigned long token, int kind)
{
    (void)scope; (void)token; (void)kind;
    return 0;
// build: ltcg
// Miscellaneous MSIL lowering helpers.
#include "msil.h"

struct RVAMapStruct {
    char pad[0x18];
    unsigned flags;
};
extern unsigned short g_1003be00[];
void __fastcall assert(const unsigned short *file, int line);

// LTCG lets the compiler see that this call leaves ecx (the `this` pointer) alone,
// so the caller need not reload it before its own member call. `noinline` keeps
// the call itself. The body reads `this` so the caller still sets ecx up.
extern int g_dummy;
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t) { g_dummy = t->opcode; }

struct ExtractInfo {
    unsigned type;
    char pad[8];
    void *ptr;                  // +0xc
};

// @ 0x101ff3b0 exact
Tuple *__fastcall MSILLoweredLoadStoreAddr(unsigned long opcode, Tuple *t, Tuple *where)
{
    Tuple::ChangeToExtract(t);
    ExtractInfo *si = (ExtractInfo *)t->field_24;
    t->type.bits = si->type;
    void *p = *(void **)((char *)si->ptr + 4);
    unsigned typ = *((unsigned *)((char *)p + 0x3b)) & 0x1f;
    if (typ == 0xc) {
        t->set_isGcPtrRef(1);
        *((unsigned char *)t->field_24 + 0xa) |= 0x40;
    }
    return MSILLoweredUnary(opcode, t, where, 0);
}

// @ 0x101fda80 exact
int __fastcall MSILGetSegType(RVAMapStruct *m)
{
    unsigned x = m->flags;
    if (x & 0x40000000) {
        if ((int)x < 0) {
            if (x & 0x80)
                return (x & 0x8000) ? 6 : 3;
            return (x & 0x8000) ? 7 : 1;
        }
        return (x & 0x8000) ? 5 : 4;
    }
    assert(g_1003be00, 0x1954);
}
