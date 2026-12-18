// Lowering of one statement tuple. The whole dispatch is represented.
#include "fleet/lowerw_s007.h"
#include <string.h>

struct tagFUNC {
    void *sym;
    char pad[0x100];
};

struct ExtTuple {
    void *vtable;
    ExtTuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;
    int field_14;
    ExtTuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    ExtTuple *src;
    ExtTuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;
};

extern "C" Tuple *__fastcall MakePragma(int, void *);
extern "C" void __fastcall InsertBefore(Tuple *, Tuple *);
extern "C" int __fastcall WvmLoIsIndirectStore(Tuple *);
extern "C" void __fastcall WvmLoExpr(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmLoDst(tagFUNC *);
extern "C" void __fastcall WvmLoIndirAddr(tagFUNC *, Tuple *, int);
extern "C" void __fastcall WvmLoSymbolAddr(Tuple *);
extern "C" void __fastcall WvmLoCorArrElemAddrCheck(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeIndirLoadStore(int, void *, void *, void *, void *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);
extern "C" Tuple *__fastcall WvmMakeUnary(int, void *, void *, void *);
extern "C" void __fastcall AppendSrc(Tuple *, Tuple *);
extern "C" void *g_103fa120, *g_103fa118, *g_103f99c4, *g_103fa128;
extern "C" int tls_index;
extern __declspec(thread) char tls_state[];

static ExtTuple *ext(Tuple *t) { return (ExtTuple *)t; }

// @ 0x100eb5d0 open frame: the original keeps func in EBX and the tuple in EDI, homes func at [esp+0x10], and builds a
// stack argument block for the Make* helpers; plain source picks different registers and a different stack layout.
void __fastcall WvmLoStatement(tagFUNC *func, Tuple *t)
{
    ExtTuple *x = ext(t);
    void *pragma = MakePragma(0x5a1, 0);
    InsertBefore((Tuple *)pragma, (Tuple *)0);
    ExtTuple *dst = (ExtTuple *)x->dst;
    if (WvmLoIsIndirectStore(t)) {
        // an indirect store keeps its destination untouched until the address is lowered
        WvmLoSymbolAddr(t);
        dst = (ExtTuple *)x->dst;
        unsigned char k = dst->kind;
        unsigned char flag = *(unsigned char *)&dst->field_40;
        (void)k;
        (void)flag;
    } else {
        WvmLoExpr(func, t);
        if (!x->dst) {
            if (x->opcode == 0x577)
                return;
            if (x->opcode != 0x525)
                WvmLoDst(func);
            return;
        }
    }

    ExtTuple *base = dst;
    unsigned char k = base->kind;
    unsigned char mask = (unsigned char)((1u << k) & 6);
    if (!mask)
        return;
    ExtTuple *sym = (ExtTuple *)base->field_24;
    if (!sym || !sym->prev)
        return;
    ExtTuple *use = sym->prev;
    if (use->kind != 0x12 || use->field_48 != 0xba5)
        return;

    ExtTuple *src = base->src;
    unsigned char sk = src->kind;
    if ((unsigned)((1u << sk) & 6) != 0 && src->prev) {
        ExtTuple *prev = src->prev;
        if (prev->kind == 0x12 && prev->field_48 == 0xba7) {
            WvmLoCorArrElemAddrCheck(t, (Tuple *)src);
            if ((unsigned)x->field_3c != 0x68c) {
                void *args[1];
                args[0] = (void *)g_103fa128;
                WvmMakeUnary(0x682, args, 0, 0);
            }
        }
    }

    int save = (int)((unsigned)x->bits >> 12) & 0x1f;
    if (((unsigned)x->bits & 0x1f000) == 0x7000) {
        WvmLoIndirAddr(func, t, 0);
        WvmLoExpr(func, t);
    }
    int flags = (int)((unsigned)x->block ? 0 : 0);
    (void)flags;
    (void)save;

    void *args[2];
    args[0] = g_103fa120;
    args[1] = (void *)((unsigned)x->block >> 8 & 1);
    WvmMakeIndirLoadStore(0, args, 0, 0, 0);

    if (x->src) {
        void *a[1];
        a[0] = g_103f99c4;
        WvmMakeInstr(0x671, a, 0);
    } else {
        void *a[1];
        a[0] = g_103fa118;
        WvmMakeUnary(0x6aa, a, 0, 0);
    }
}
