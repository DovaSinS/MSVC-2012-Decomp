// build: /O2
// Vectoriser: finish processing a function after a loop has been transformed.
// The many cleanup passes and the diagnostic paths are taken from 17.00.61030.
#include "vect.h"
#include "flowblocks.h"

struct tagSYM;
struct FinishDiag;
struct FinishFlags;

extern "C" {
    void __fastcall Init(tagFUNC *func);
    void __fastcall EmitAllDiagnostics(FinishDiag *diag);
    void __fastcall freemem(unsigned pool);
    void __fastcall VNF_SimpleDeadStores(tagFUNC *func);
    void __fastcall GoptLocalCopyPropagation(tagFUNC *func);
    void __fastcall OptFuncExpr(tagFUNC *func, int enabled);
    void __fastcall GoptSimpleConstantFoldFunc(tagFUNC *func);
    void __fastcall GoptCanonicalize(tagFUNC *func, int);
    void __fastcall GoptListTerm();
    Tuple *__fastcall RemoveSrc(Tuple *t);
    unsigned __fastcall MapOpcode(unsigned op);
    unsigned char __fastcall get_kind(Tuple *t);
    tagSYM *__fastcall get_sym(Tuple *t);
    Tuple *__fastcall FindUse(Tuple *t, Tuple **use);
    Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    Tuple *__fastcall ReplaceSrc(Tuple *dst, Tuple *src);
    Tuple *__fastcall RemoveEx(Tuple *t);
    void __fastcall QueueAbandonedPragmaDiagnostic(void *diag, Tuple *t);
    Tuple *__fastcall FindMemRef(Tuple *t, Tuple **out);
    Tuple *__fastcall ChangeToExtract(Tuple *t);
    tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);
    Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst);
    void __fastcall QueueVectorizationDiagnostic(void *diag, tagFUNC *func, unsigned code);
}

struct FinishFlags {
    char pad0[0x398];
    unsigned flags_398;
    char pad39c[0x400 - 0x39c];
    unsigned char byte_1c;
};

struct FinishTls {
    char pad0[0x850];
    FinishFlags *field_850;
    char pad854[0xf5b0 - 0x854];
    FinishDiag *diag;
    unsigned char diagFlag;
    char pad5b5[0x11534 - 0xf5b5];
    void *symtab;
};
extern __declspec(thread) FinishTls tls_0;

// The opcode range whose members get a delayed pragma diagnostic.
static inline bool IsPragmaOpcode(unsigned op)
{
    return op >= 0x5b0 && op <= 0x5b5;
}

// @ 0x1009b380 open 67% other: profiled block order and register/stack-slot choices differ across the cleanup and cold diagnostic paths
void __fastcall Vectorize_Finish(tagFUNC *func)
{
    Init(func);

    Tuple *first = func->graph->first->marker->next;
    Tuple *end = func->graph->last->last;

    // A tuple of kind 0x16 can carry a pragma diagnostic.
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->kind != 0x16)
            continue;
        if (!IsPragmaOpcode(t->opcode))
            continue;
        FinishFlags *ff = tls_0.field_850;
        if ((ff->flags_398 & 0x8000) != 0 || (ff->flags_398 & 0x400000) != 0) {
            QueueAbandonedPragmaDiagnostic(tls_0.diag, t);
            RemoveEx(t);
        } else if ((ff->byte_1c & 0x80) != 0) {
            Tuple *ref;
            Tuple *ex = FindMemRef(t, &ref);
            ChangeToExtract(t);
            TupleType ty;
            ty.bits = ex->type.bits;
            ChangeLeafType(t, ty);
            if (ex->field_38) {
                tagSYM *sym = (tagSYM *)t->sym;
                SymMakeEquiv(sym, ty, (unsigned long)t->sym,
                             (long)ex->field_38 - (long)ex->field_2c);
                if (ref->field_24 != t->field_24)
                    ReplaceDst(t, ex);
            }
        }
    }

    // Emit the collected diagnostics and release the diagnostic list.
    EmitAllDiagnostics(tls_0.diag);
    freemem(0x21);
    tls_0.diag = 0;
    tls_0.diagFlag = 1;

    // Walk the instructions of the first block. Each instruction with the
    // instruction bit scans the source chain looking for a kind-7 leaf.
    Tuple *bl = func->graph->first->marker;
    if (bl) {
        Tuple *t = bl;
        while (t) {
            if ((t->flags & 1) != 0) {
                Tuple *s = t->src;
                bool matched = false;
                while (s) {
                    if (s->kind == 7) {
                        unsigned char cond = s->condition & 0x1f;
                        if (cond == 0x1e &&
                            ((s->field_28 | s->field_2c) == 0) &&
                            t->src->kind == 2) {
                            RemoveSrc(t);
                            unsigned mapped = MapOpcode(0x510);
                            t->opcode = (int)mapped;
                            unsigned char k = get_kind(t->dst);
                            unsigned mask = 1u << k;
                            if ((mask & 6) != 0 && get_sym(t->dst)) {
                                Tuple *use;
                                FindUse(t, &use);
                                if (t->src->kind != 3) {
                                    TupleType ty;
                                    ty.bits = use->type.bits;
                                    ChangeLeafType(t->src, ty);
                                    ReplaceSrc(use, t->src);
                                    s->condition |= 0;
                                }
                            }
                        }
                        matched = true;
                        break;
                    }
                    s = s->next;
                }
                (void)matched;
            }
            t = t->next;
        }
    }

    // The last instruction's source chain is normalised as well.
    Tuple *last = func->graph->first->marker;
    while (last) {
        last->field_2c = 0;
        last->field_24 = 0;
        Tuple *s = last->src;
        while (s) {
            if (s->kind == 7) {
                unsigned char k = s->condition & 0x1f;
                if (k == 0x1f)
                    break;
                s->condition &= 0xe0;
            }
            s = s->next;
        }
        last = last->next;
    }

    // Run the standard cleanup passes over the function.
    VNF_SimpleDeadStores(func);
    GoptLocalCopyPropagation(func);
    OptFuncExpr(func, 1);
    GoptSimpleConstantFoldFunc(func);
    GoptCanonicalize(func, 0);
    GoptListTerm();

    // Clear the bookkeeping attached to every global-opt list element.
    void *table = tls_0.symtab;
    if (table) {
        char *base = *(char **)((char *)table + 0x10);
        if (base) {
            for (char *p = base + 0xc; p < *(char **)((char *)table + 4); p += 0x64) {
                if (*((unsigned char *)p + 8) == 0x10)
                    continue;
                *(int *)(p + 0x34) = 0;
                *(int *)(p + 0x5c) = 0;
                *(int *)(p + 0x60) = 0;
                *(int *)(p + 0x2c) = 0;
                *(int *)(p + 0x50) = 0;
            }
        }
    }
}
