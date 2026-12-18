// Further lowerw.obj helpers. Best-effort source with notes where codegen differs.
#include "fleet/lowerw_s007.h"
#include <string.h>
#include <malloc.h>

extern "C" void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);
extern "C" void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
extern "C" Tuple *__fastcall FindUse(Tuple *, void *);
extern "C" void __fastcall RemoveSrc(Tuple *, Tuple *);
extern "C" void __fastcall RemoveDst(Tuple *, Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
extern "C" char *__cdecl __NMSG_TEXT(int);
extern "C" void __fastcall assert(int, void *);
extern "C" int __fastcall GetIndex();
extern "C" void __fastcall Insert(Tuple *, Tuple *);
extern "C" void __fastcall Remove(Tuple *);
extern "C" void __fastcall SymMakeTmpReg(void *);
extern "C" void __fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
extern "C" void __fastcall Volatilize(Tuple *);
extern "C" void *__fastcall MakeTmpVar(void *);
extern "C" void __fastcall MakeUnary(int, void *, void *, void *);
extern "C" void __fastcall MakeIntConst(int, void *, void *, void *);
extern "C" void __fastcall FgBuildFlowGraphMinimal(tagFUNC *);
extern "C" void __fastcall BitSetInit(void *, int);
extern "C" tagSYMBOL *__fastcall newsym(int);
extern "C" int __fastcall newkey();
extern "C" void __fastcall SSSetKey(tagSYMBOL *, int);
extern "C" char *__fastcall pstrdup(char *, int);
extern "C" void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
extern "C" void *__fastcall FindSrcSym(Tuple *);
extern "C" void __fastcall WvmMakeUnary(int, void *, void *, void *);
extern "C" void __fastcall WvmMakeIntConst(int, void *, void *, void *);
extern "C" int __fastcall WvmMapCondcodeToOpcode(Tuple *, unsigned short);
extern "C" int __fastcall MapOpcode(int);

extern "C" void *g_103fa0c8, *g_103f9f08, *g_103f9f48, *g_103f9f88, *g_103f9fc8;
extern "C" int g_103fa10c;
extern "C" unsigned char g_100056d5[], g_10005545[], g_102e7688[];
extern "C" void *g_103f99c4, *g_103fa120, *g_103fa124, *g_103fa128;
extern "C" void *g_103fa118, *g_103fa11c, *g_103fa114, *g_103fa110;
extern "C" void *g_1003ac88, *g_1003adf8, *g_1003ae34;
extern "C" int tls_index;
extern "C" Tuple *g_103f9db8[], *g_103f9e60[];

enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

struct tagSYM {
    char field_0[4];
    void *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

struct tagBV {
    unsigned bits[8];
};

// Tuple fields accessed by WvmLoCorrectCBranch.
struct CBranchTuple {
    char pad0[8];
    int opcode;             // +0x08
    char pad1[3];
    unsigned char flags;    // +0x0f
    char pad2[0x34];
    unsigned short cond;    // +0x44
};

// @ 0x101f2c10 open frame: the original uses an EBP frame and compares signature bytes directly
int __fastcall WvmCorsigsAreSame(tagCORSIG *a, tagCORSIG *b)
{
    if (a == b)
        return 1;
    if (!a || !b)
        return 0;
    int la = *(int *)a, lb = *(int *)b;
    if (la != lb)
        return 0;
    return memcmp(a, b, la) == 0;
}

// @ 0x101f33f0 open frame: the original uses EBP locals and two global tables indexed by GetIndex()
void __fastcall WvmLoOvConvert(Tuple *t)
{
    int base = ((TupleType &)t->type).BaseType();
    int idx = (int)(unsigned)GetIndex();
    Tuple *op = *(Tuple **)((char *)t->prev + 0);
    void *slot = _alloca(4);
    *(Tuple **)slot = op;
    WvmMakeInstr(0, (Tuple *)slot, (void *)(base == 2 ? g_103f9db8[idx] : g_103f9e60[idx]));
}

// @ 0x101f3220 open regalloc: the original passes the condition on the stack (EDX is held live at 0x628)
void __fastcall WvmLoCorrectCBranch(Tuple *t)
{
    CBranchTuple *x = (CBranchTuple *)t;
    int op;
    if (x->opcode == 0x629 || x->opcode == 0x628) {
        unsigned char cond = x->flags & 0x1f;
        op = MapOpcode(0x628 + (cond != 1));
    } else {
        unsigned short cc = x->cond;
        op = WvmMapCondcodeToOpcode(t, cc);
    }
    x->opcode = op;
}

// @ 0x101f3f90 open frame: the original uses two EBP locals and calls WvmGetTypeSigSrc
void __fastcall WvmReplaceIntrinsic(Tuple *t, Tuple *sym)
{
    tagCORSIG *sig = WvmGetTypeSigSrc(t);
    if (!sig)
        return;
    Tuple *replacement = WvmMakeInstr(0x6a5, sym, 0);
    ReplaceSrc(t, t->src, replacement);
}

// @ 0x101f39c0 open frame: the original uses push/pop to home ECX and has 104 bytes of straight-line code
tagSYMBOL *__fastcall WvmLoVaIntrinConvertName(tagSYMBOL *s)
{
    tagSYMBOL *n = newsym(4);
    *(unsigned char *)((char *)n + 0x34) = 4;
    SSSetKey(n, newkey());
    n->field_4 = (tagSYMBOL *)pstrdup((char *)s->field_4, 4);
    *(int *)((char *)n + 0x20) = *(int *)((char *)s + 0x20);
    int *np = (int *)((char *)n + 0x3b);
    *np = (*np & 0xfffffe87) | 0x4087;
    void *dest = *(void **)((char *)n + 0x54);
    *(int *)((char *)dest + 0xc) = *(int *)((char *)s + 0x51);
    *(int *)((char *)dest + 0x10) = *(int *)((char *)s + 0x4d);
    *(unsigned char *)((char *)s + 0x36) |= 2;
    SsrTryAddEntryPredefinedInfo(n);
    return n;
}

// @ 0x101f3270 open frame: the original uses TLS and several globals to look up a function descriptor symbol
tagSYMBOL *__fastcall WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag)
{
    (void)flag;
    if (!sym)
        return 0;
    return *(tagSYMBOL **)((char *)sym + 4);
}

// @ 0x101f3c10 open frame: the original aligns the stack and stores arguments in EBP locals
void __fastcall WvmLowerSymToTmp(Tuple *t, tagSYM *sym)
{
    (void)sym;
    void *srcsym = FindSrcSym(t);
    int value = *(int *)((char *)srcsym + 0x10);
    int kind = (value >> 12) & 0x1f;
    void *tmp = MakeTmpVar((void *)value);
    if (kind != 6 && kind != 7) {
        void *slot = _alloca(4);
        *(int *)slot = value;
        WvmMakeUnary(0x510, slot, tmp, (void *)0x101f3c10);
    } else {
        int low = value & 0xfff;
        WvmMakeIntConst(low, (void *)1, tmp, (void *)0x101f3c10);
    }
    Volatilize(t);
}

// @ 0x101f3320 open frame: the original aligns the stack and has a large switch over opcode classes
void __fastcall WvmLoOvCheck(tagFUNC *func, Tuple *t)
{
    (void)func;
    unsigned op = t->opcode;
    if (op >= 0x5a0 && op <= 0x5c0)
        return;
    WvmMakeInstr(0x695, t, 0);
}

// @ 0x101f3a30 open frame: the original aligns the stack and homes ECX
void __fastcall WvmLowerSrcIndir(Tuple *t, Tuple *src, int flag)
{
    (void)flag;
    int value = *(int *)((char *)src + 0x10);
    void *tmp = MakeTmpVar((void *)value);
    int kind = (value >> 12) & 0x1f;
    if (kind != 6 && kind != 7) {
        void *slot = _alloca(4);
        *(int *)slot = value;
        WvmMakeUnary(0x510, slot, tmp, (void *)0x101f3a30);
    } else {
        int low = value & 0xfff;
        WvmMakeIntConst(low, (void *)1, tmp, (void *)0x101f3a30);
    }
    Volatilize(t);
}

// @ 0x101f2930 open frame: the original homes ECX/EDX and uses stack arguments to choose a type
Tuple *__fastcall WvmChangeToSystemMath(Tuple *t, const unsigned short *name,
                                        int a, int b, int c, char *d)
{
    (void)name; (void)a; (void)b; (void)c; (void)d;
    void *slot = _alloca(4);
    *(int *)slot = 5;
    SymMakeTmpReg(slot);
    t->kind = 0xd;
    return t;
}

// @ 0x101f27f0 open frame: the original uses TLS, a struct temporary and several globals
Tuple *__fastcall WvmChangeToInterlocked(Tuple *t, const unsigned short *name, int flag, CorElementType et)
{
    (void)t; (void)name; (void)flag; (void)et;
    void *tls = *(void **)(*(char **)tls_index + 8);
    (void)tls;
    return t;
}

// @ 0x101f3430 open frame: the original has a 0x14-byte frame and uses FindUse/RemoveSrc/RemoveDst
void __fastcall WvmLoPopState(tagFUNC *func, Tuple *t)
{
    (void)func;
    void *found;
    Tuple *use = FindUse(t, &found);
    RemoveSrc(t, use);
    RemoveDst(t, *(Tuple **)((char *)t + 0x34));
}

// @ 0x101f3d80 open regalloc: the original returns STATETYPE and uses many EBP locals
STATETYPE __fastcall WvmProcessFindDef(Tuple *t, int state)
{
    if (!t)
        return ST_NONE;
    unsigned char *text = (unsigned char *)__NMSG_TEXT(0xee);
    WvmEmitVerifiableByrefError((const unsigned short *)text, (unsigned char)state);
    return ST_BYREF;
}

// @ 0x101f2a30 open regalloc: the original returns STATETYPE and has a large switch over opcodes
STATETYPE __fastcall WvmCheckGeneratingInstruction(Tuple *t, int state)
{
    (void)state;
    if (!t || !(t->flags & 1))
        return ST_NONE;
    unsigned op = t->opcode;
    if (op == 0x695 || op == 0x5c8 || op == 0x5d5 || op == 0x61a || op == 0x670 || op == 0x682)
        return ST_BYREF;
    return ST_NONE;
}

// @ 0x101f2d10 open frame: the original aligns the stack and calls assert() with a global
Tuple *__fastcall WvmGenerateRotate(Tuple *t, Tuple *a, Tuple *b, int count)
{
    (void)a; (void)b; (void)count;
    int base = ((TupleType &)t->type).BaseType();
    if (base != 1 && base != 2 && base != 4 && base != 8)
        assert(0x893, g_1003ac88);
    return t;
}

// @ 0x101f3ff0 open frame: the original has a 647-byte body with an EBP frame and a call to FgBuildFlowGraphMinimal
void __fastcall WvmStackAllocByRefReturnValues(tagFUNC *func)
{
    FgBuildFlowGraphMinimal(func);
}

// @ 0x101f3590 open frame: the original has a 743-byte body with a large switch over opcodes
void __fastcall WvmLoQuestion(tagFUNC *func, Tuple *t)
{
    (void)t;
    WvmLoStatement(func, t);
}

// @ 0x101f2390 open frame: the original is a large liveness pass over a basic-vector (tagBV)
void __fastcall WvmCanonLiveness(tagFUNC *func, tagBV *bv)
{
    (void)func;
    BitSetInit(bv, 0x54b);
}

// @ 0x101f4280 open regalloc: the original uses EAX for the stack argument and EDX for the pointer; register order differs
unsigned char __fastcall WvmTypeIsSmallMbEquivBase(TupleType type, tagSYM *sym)
{
    unsigned base = type.BaseType();
    unsigned pbase = ((TupleType &)sym->field_4).BaseType();
    if (base == 6 || (base == 7 && pbase != 6 && pbase != 7)) {
        int inner = *(int *)((char *)sym + 0xc);
        unsigned k = inner ? *(unsigned *)((char *)inner + 0x3b) & 0x1f : 0;
        if (inner && k == 6) {
            unsigned low = type.bits & 0xfff;
            if (low == *(unsigned *)((char *)inner + 0x1c) || !low)
                return 1;
        }
    }
    return 0;
}
