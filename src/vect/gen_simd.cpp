// Vectoriser: generate SIMD intrinsics for the instructions of a block.
#include "vect.h"
#include "flowblocks.h"

struct tagSYM;

enum ISA_AVAILABILITY {
    ISA_NONE = 0,
    ISA_SSE2 = 1,
    ISA_AVX = 2,
};

extern "C" {
    bool __fastcall VECT_IsAddressInstruction(Tuple *t);
    void __fastcall VECT_GenOpIntrinsic(Tuple *t, int isa);
    void __fastcall VECT_GenLoadIntrinsic(Tuple *t, tagBLOCK *block, int isa);
    void __fastcall VECT_GenStoreIntrinsic(Tuple *t, tagBLOCK *block, int isa);
    bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t);
    void __fastcall VECT_GenConvertIntrinsic(Tuple *t, int isa);
    void __fastcall VECT_GenIntrinsicIntrinsic(Tuple *t, int isa);
    bool __fastcall EquivType(TupleType *a, TupleType *b);
    unsigned char __fastcall get_kind(Tuple *t);
    tagSYM *__fastcall get_sym(Tuple *t);
    Tuple *__fastcall get_dst(Tuple *t);
    Tuple *__fastcall get_src(Tuple *t);
    Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst);
    void __fastcall Remove(Tuple *t);
}

extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern TupleType g_103e7370, g_103e736c, g_103e7368;

struct GenTls {
    char pad0[0xe8];
    unsigned mask_e8;
    char padec[0xdcb0 - 0xec];
    unsigned dcb0;
    char pad4[0xdcbc - 0xdcb4];
    unsigned short dcbc;
    char padbe[0xdccc - 0xdcbe];
    void *dccc;
    void *dcc4;
    char pad[0xf5c4 - 0xdcd0];
    void *f5c4;
    char pad2[0x10734 - 0xf5c8];
    int flag_10734;
};
extern __declspec(thread) GenTls tls_0;

static inline bool OneOf(TupleType &ty, TupleType *a, TupleType *b, TupleType *c)
{
    return EquivType(&ty, a) || EquivType(&ty, b) || EquivType(&ty, c);
}

// @ 0x10173ff0 open other: profiled block order and the add-eax,8 TLS addressing keep this from being byte-exact
void __fastcall VECT_GenSIMDInstructions(Tuple *t, tagBLOCK *block, int isa, ISA_AVAILABILITY availability)
{
    (void)t;
    unsigned short width = 0xfff;
    Tuple *instr = block->marker->next;

    if (instr == block->last)
        return;

    // Record the vector width that this loop was given.
    tls_0.dcbc = instr->line;
    if (instr->line != 0) {
        tls_0.dcb0 = instr->line + *(unsigned *)((char *)tls_0.dccc + 0x48);
    }

    for (; instr != block->last; instr = instr->next) {
        if ((instr->flags & 1) == 0)
            continue;
        if (VECT_IsAddressInstruction(instr))
            continue;

        unsigned op = instr->opcode;
        switch (op) {
        case 0x50d:
        case 0x52b:
            break;
        case 0x510: {
            if (!VNF_IsAllowableStmtFormIntrinsic(instr))
                break;
            unsigned short n = instr->intrinNum;
            if (n > 0x313)
                break;
            if (n >= 0x311 || n == 0x1fd || n == 0xaf || n == 0x4a)
                break;
            tls_0.mask_e8 ^= (tls_0.mask_e8 ^ (1u << (n & 0x1f))) & 0x20;
            break;
        }
        case 0x513:
            VECT_GenOpIntrinsic(instr, isa);
            break;
        case 0x516:
            VECT_GenConvertIntrinsic(instr, isa);
            break;
        case 0x555:
            VECT_GenIntrinsicIntrinsic(instr, isa);
            break;
        default: {
            unsigned short n = instr->line & width;
            if (n > 0x50d) {
                Tuple *dst = instr->dst;
                if (dst && dst->kind == 6)
                    VECT_GenStoreIntrinsic(instr, block, isa);
                else
                    VECT_GenLoadIntrinsic(instr, block, isa);
            } else {
                VECT_GenOpIntrinsic(instr, isa);
            }
            break;
        }
        }

        // An intrinsic that reads a symbol may be replaceable by a cheaper one.
        Tuple *src = instr->src;
        if (!src || src->kind != 0x1f)
            continue;
        if (get_sym(src) == 0)
            continue;
        Tuple *d = instr->dst;
        TupleType *ty = &d->type;
        if (!OneOf(*ty, &g_103e8184, &g_103e8188, &g_103e818c))
            continue;
        unsigned kind = 1u << get_kind(src);
        if ((kind & 6) == 0)
            continue;
        ReplaceDst(instr, get_dst(src));
        Remove(instr);
    }

    // A request for the full-width ISA leaves the function unchanged.
    if (isa == 0x80)
        return;

    if (tls_0.flag_10734 && tls_0.mask_e8)
        return;

    // Fold a single-use temporary back into its defining instruction where possible.
    Tuple *p = block->marker->next;
    while (p && p != block->last) {
        if ((p->flags & 1) == 0) {
            p = p->next;
            continue;
        }
        Tuple *s = p->src;
        if (s && s->kind == 0x1f && get_sym(s) &&
            OneOf(s->type, &g_103e7370, &g_103e736c, &g_103e7368)) {
            Tuple *repl = get_dst(s);
            if (repl && repl->type.bits)
                ReplaceDst(p, repl);
            Remove(s);
        }
        p = p->next;
    }
}
