// Remaining lowerw.obj lowering helpers, reconstructed from the 17.00.61030 code.
#include "fleet/lowerw_s007.h"
#include <intrin.h>
#include <string.h>

extern "C" Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
extern "C" Tuple *__fastcall WvmMakeUnary(unsigned long, void *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(unsigned long, void *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeReturn(unsigned long, void *);
extern "C" void __fastcall WvmMakeStackAdjust(Tuple *);
extern "C" Tuple *__fastcall MakeIntConst(TupleType, __int64);
extern "C" Tuple *__fastcall WvmCorsigSkipCMod(tagCORSIG *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigSymSrc(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetAddrOfSig(tagCORSIG *, tagCORSIG *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSrc(Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigFromToken(Tuple *);
extern "C" void *__fastcall ModGetCorSig(tagSYMBOL *, int);
extern "C" void __fastcall WvmClearVisitedSym(Tuple *);
extern "C" void __fastcall SymPromoteTmpvar(tagSYM *, Tuple *);
unsigned char __fastcall WvmSymRequiresIndir(tagSYM *);
extern "C" unsigned char __fastcall WvmTypeIsSmallMbEquivBase(TupleType, tagSYM *);
extern "C" void __fastcall WvmSymSetAddrTaken(tagSYM *);
void __fastcall WvmLoIntConst(Tuple *);
extern "C" void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmLoIntrin(tagFUNC *, Tuple *);
extern "C" unsigned char __fastcall WvmLoIndirAddr(tagFUNC *, Tuple *, int);
extern "C" void __fastcall WvmMakeIndirLoadStore(tagFUNC *, Tuple *, unsigned long, unsigned char);
extern "C" void __fastcall WvmEHLoInit(tagFUNC *);
extern "C" void __fastcall InsertListAfter(Tuple *, Tuple *);
extern "C" Tuple *__fastcall MakeBlock();
extern "C" void __fastcall CiEmitManagedToNativeEntryAddrData(tagSYMBOL *, tagSYMBOL *);
extern "C" void __fastcall CgMarkInstantiateAndPropagate(tagSYMBOL *);
extern "C" int __fastcall GetIndex(void *);
extern "C" unsigned short g_103e6fa0;
extern "C" int g_103fa10c;
extern "C" void *g_103f99c4, *g_103fa118, *g_103fa120, *g_103fa128, *g_103fa12c, *g_103fa130;
extern "C" unsigned long g_103f99c8[];
extern "C" int MSILLowered;
extern "C" int FWvmMbRequiresIndir;
extern int __tls_index;

// Map a branch condition to its lowered opcode. The type is homed on the stack in the original.
// @ 0x101b1fe0 open layout: the original moves rare blocks to the cold area; plain source keeps them inline
unsigned long __fastcall WvmMapCondcodeToOpcode(Tuple *t, TupleType type)
{
    unsigned base = type.BaseType();
    if (t->opcode == 0x552)
        return 0x62b;
    unsigned cond = t->condition & 0x1f;
    switch (cond) {
    case 1: return base == 2 ? 0x630 : 0x62f;
    case 2: return 0x633;
    case 3: return base == 2 ? 0x632 : 0x62f;
    case 4: return (t->flags & 0x20) ? 0x62d : 0x62a;
    default:
        if (base == 2) return (t->flags & 0x20) ? 0x62d : 0x62b;
        if (base == 5) return (t->flags & 0x20) ? 0x62e : 0x62c;
        return 0x62b;
    }
}

// Lower the address of a symbol into an instruction stream.
// @ 0x101b15e0 open layout: most of this function lives in the original's cold area
void __fastcall WvmLoSymbolAddr(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->field_24;
    if (t->opcode == 0x4fc && t->kind == 3) {
        Tuple *s = MakeSym(0x4fc, t->type, sym);
        tagSYM *inner = *(tagSYM **)((char *)sym + 0xc);
        if (*(unsigned char *)((char *)sym + 8) == 5) {
            Tuple *s2 = MakeSym(0x4fc, t->type, inner);
            WvmMakeUnary(0x697, &g_103fa10c, s2);
        } else {
            WvmMakeUnary(0x69d, &g_103fa10c, s);
        }
        if (*(Tuple **)((char *)sym + 0x18)) {
            WvmSymSetAddrTaken(sym);
        } else if (WvmSymRequiresIndir(sym)) {
            __int64 v = *(int *)((char *)sym + 0x28);
            WvmMakeUnary(0x5f2, &g_103fa10c, MakeIntConst(TupleType(), v));
            WvmMakeInstr(0x60e, &g_103fa10c, 0);
        }
    } else if (t->opcode == 0x4fc) {
        WvmMakeUnary(0x696, g_103fa118, 0);
    }
}

// Decide whether a symbol's address must be materialised indirectly.
unsigned char __fastcall WvmSymRequiresIndir(tagSYM *s);

// Lower an integer constant operand.
// @ 0x101831a0 open frame: the original homes a 4-byte local and aligns the stack; plain source has a different frame
void __fastcall WvmLoIntConst(Tuple *t)
{
    unsigned value = *(unsigned *)&t->type;
    if (t->flags & 0x80)
        value = *(unsigned *)&g_103fa120;
    unsigned low = value & 0xfff;
    if ((unsigned short)low == 8) {
        unsigned base = (value >> 12) & 0x1f;
        if ((1u << base) & 0x1e) {
            int hi = t->field_2c, lo = t->field_28;
            if (hi == 0 && (unsigned)lo < 0x80000000) {
                WvmMakeUnary(0x5f2, &g_103fa10c, t);
                WvmMakeInstr(0x647, g_103fa128, 0);
                return;
            }
        }
    }
    int idx = GetIndex(&value);
    WvmMakeUnary((unsigned long)g_103f99c8[idx], t, (Tuple *)&g_103f99c4);
}

// Lower a structured-exception-handling statement.
void __fastcall WvmLoExcept(tagFUNC *func, Tuple *t);

// Find the signature of an operand tuple.
tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *t);

// Set up the lowering state for a function.
// @ 0x100f0f80 open regalloc: the original keeps the TLS block in ESI and homes ECX; plain source uses different registers
void __fastcall WvmFuncInit(tagFUNC *func)
{
    char *base = *(char **)(__readfsdword(0x2c) + __tls_index * 4);
    if (!MSILLowered) {
        Tuple *entry = MakeBlock();
        *(Tuple **)(base + 0x12434) = entry;
        Tuple *body = MakeBlock();
        *(Tuple **)(base + 0x12438) = body;
        InsertListAfter(entry, body);
        WvmEHLoInit(func);
        *(unsigned short *)&g_103e6fa0 = 0x8664;
    }
    void *info = *(void **)(base + 0x850);
    tagSYMBOL *sym = *(tagSYMBOL **)func;
    tagSYMBOL *s = sym ? *(tagSYMBOL **)((char *)sym + 0x54) : 0;
    if (!(*(unsigned char *)((char *)info + 0x398) & 1) && s) {
        unsigned char f = *(unsigned char *)((char *)s + 0x14);
        if (!(f & 0x80) && f > 5 && *(int *)s && !*(int *)((char *)s + 4))
            CiEmitManagedToNativeEntryAddrData(s, 0);
    }
}

// Type the temporaries of a function.
void __fastcall WvmTypeTmps(tagFUNC *func);
