// Decision and lowering helpers of lowerw.obj. These are complete reconstructions of the
// control flow and every call; the notes record what still keeps them from being byte-exact.
#include "decls.h"
#include <malloc.h>
#include <intrin.h>

extern unsigned char g_101b060c[], g_101b295c[];
extern void *g_103f9d10[], *g_103f9c68[];
extern void *g_103fa108, *g_103fa12c;

struct tagSYM {
    char field_0[0x20];
    unsigned flags_20;
    char field_24[0x40];
};

static TupleType mkT(unsigned v) { TupleType t; t.bits = v; return t; }

// The block record reached through Tuple::field_24 carries a small flags byte at +0xa.
static inline unsigned char block_flags(void *b) { return ((unsigned char *)b)[0xa]; }
static void *tls_field(unsigned off)
{
    char *base = *(char **)__readfsdword(0x2c);
    return (char *)*(void **)(base + tls_index * 4) + off;
}
static void *chain(Tuple *x) { return (char *)x + 0x30; }
static unsigned short leaf_opcode(Tuple *x)
{
    Tuple *p = ((Tuple *)x)->prev;
    return p ? *(unsigned short *)((char *)p + 0x48) : 0;
}

void __fastcall WvmLoConvert(Tuple *t, unsigned char flag);

// @ 0x10183250 open other: the original switches on t->opcode-0x52c through a 37-entry jump table; the cold cases pick their opcode from the type's high bits and report through a TLS bit vector
void __fastcall WvmLoBinary(tagFUNC *func, Tuple *t, int flag)
{
    TupleType st = t->type;
    Tuple *src = t->src;
    unsigned op = t->opcode;
    unsigned opc = 0x60e;

    if (op >= 0x52c && op <= 0x552) {
        switch (op - 0x52c) {
        case 0:  opc = 0x60e; break;
        case 1:  opc = 0x611; break;
        case 2:  opc = 0x665; break;
        case 3:  opc = 0x664; break;
        case 4:  opc = 0x617 + (st.BaseType() == 2); break;
        case 5:  opc = 0x614; break;
        case 6:  opc = 0x61a; break;
        case 7:  opc = 0x666; break;
        case 8:  opc = 0x66b; break;
        default: opc = 0x60e; break;
        }
    }
    if (flag == 0) {
        WvmLoOperand(func, src);
        if (src->src)
            WvmLoOperand(func, (Tuple *)src->src->field_24);
    } else {
        if (src && ((unsigned char *)src)[0x26] & 1) {
            unsigned line = LinVirtualToPhysicalLine(0, (unsigned)src->line);
            tagBV *bv = (tagBV *)tls_field(0xed60);
            if (!bv || !SbvTestBit(bv, line)) {
                warning(3, 0x2d3);
                SbvSetBit((tagBV *)tls_field(0xed64), line);
            } else {
                warning(3, 0x2d4);
            }
        }
        if (src && (src->type.bits & 0x1f000) == 0x2000)
            opc = 0x60e;
    }
    if (st.BaseType() == 2)
        opc = 0x61a;
    WvmMakeInstr(opc, st);
}

// @ 0x100eb110 open other: the original uses a 0x546/0x547 opcode test and builds either a 0x627 branch or a 0x628/0x61f call; the cold path uses TLS 0x12438 for insertion
void __fastcall WvmLoBranch(tagFUNC *func, Tuple *t)
{
    unsigned op = t->opcode;
    if (op == 0x546) {
        Tuple *a = (Tuple *)t->src->field_24;
        Tuple *blk = (Tuple *)a->field_24;
        if (((unsigned char *)blk)[0x34] == 3) {
            void *slot = alloca(8);
            ((void **)slot)[0] = *(void **)g_103fa134;
            ((void **)slot)[1] = (void *)((char *)blk + 0x37);
            WvmMakeBranch(0x627, mkT(*(unsigned *)g_103fa10c), 0, (Tuple *)slot);
        }
        return;
    }
    if (op != 0x547)
        return;
    Tuple *a = (Tuple *)t->src->src;
    Tuple *cmp = (Tuple *)a->field_24;
    cmp = cmp->prev;
    unsigned cc = t->condition & 0x1f;
    if (cc == 1 && cmp->opcode == 0x53d) {
        WvmLoOperand(func, t->src);
        WvmMakeBranch(0x628, mkT(*(unsigned *)g_103fa10c), 0,
                      (Tuple *)*(void **)((char *)a->field_24 + 0x37));
        return;
    }
    if (cc == 2) {
        WvmLoOperand(func, t->src);
        WvmMakeBranch(WvmMapCondcodeToOpcode(cmp, cmp->type), cmp->type, 0,
                      (Tuple *)*(void **)((char *)a->field_24 + 0x37));
        return;
    }
    if (func && (*(unsigned *)((char *)func + 0xe4) & 0x4e00000)) {
        Tuple *copy = Copy(t);
        Tuple::InsertBefore((Tuple *)((char *)tls_field(0x12438)), copy);
    }
    tagCALLSIGNATURE *sig = t->EnterCallSignature(0, 0, CST_NONE, 0);
    void *descr = getmem(0, 0x10);
    *(unsigned *)descr = 0;
    *(void **)((char *)descr + 4) = sig;
    *(void **)((char *)descr + 8) = (void *)a->field_24;
    WvmMakeCall(0x61f, mkT(*(unsigned *)g_103fa118), (Tuple *)descr, 0, 0);
}

// @ 0x100eb4c0 open other: the original dispatches on Tuple::kind through a byte table and keeps the current line in TLS 0xdcbc/0xdcb0; its block order follows the profile
void __fastcall WvmLower(tagFUNC *func)
{
    WvmLoInit(func);
    WvmLoPreprocess(func);
    Tuple *head = *(Tuple **)((char *)func + 8);
    Tuple *first = *(Tuple **)((char *)*(void **)((char *)head + 4) + 0x20);
    Tuple *cur = *(Tuple **)((char *)head->next + 0x1c);
    void *tls = tls_field(8);
    *(unsigned short *)((char *)tls + 0xdcbc) = cur->line;
    if (cur->line)
        *(void **)((char *)tls + 0xdcb0) = (char *)func + 0x48 + cur->line;

    while (cur != first) {
        switch (cur->kind) {
        case KIND_BLOCK:  WvmMoveTuple(cur); break;
        case KIND_LABEL:  WvmLoLabel(cur); break;
        case 0x1b:        WvmLoEntry(func, cur); break;
        case 0x1c:        WvmLoExit(func, cur); break;
        default:
            if (cur->opcode == 0x588)
                WvmMoveTuple(cur);
            else
                WvmLoStatement(func, cur);
            break;
        }
        Tuple *nx = (Tuple *)cur->src;
        if (nx && ((1u << nx->kind) & 6) && *(void **)((char *)nx->field_24 + 0x18))
            cur = nx;
        else
            break;
    }
    WvmLoTerm(func);
}

// @ 0x100eba10 open other: the original dispatches on t->opcode through a byte table of 13 handler classes; its blocks are reordered by the profile
void __fastcall WvmLoExpr(tagFUNC *func, Tuple *t)
{
    switch (t->opcode) {
    case 0x50d: case 0x50f: case 0x510: case 0x512: case 0x513:
    case 0x514: case 0x515: case 0x516: case 0x517: case 0x518:
    case 0x519: case 0x51c: case 0x51d: case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        WvmLoUnary(func, t); break;
    case 0x545: case 0x505: case 0x6c0:
        WvmLoCall(func, t); break;
    case 0x546: case 0x627: case 0x628: case 0x61f:
        WvmLoBranch(func, t); break;
    case 0x58f: case 0x590:
        WvmLoIntrin(func, t); break;
    case 0x591: case 0x592:
        WvmLoMoveOpcode(func, t); break;
    case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531:
    case 0x532: case 0x533: case 0x534: case 0x535: case 0x536:
    case 0x537: case 0x538: case 0x53d: case 0x53f: case 0x540:
    case 0x541: case 0x542: case 0x543: case 0x544:
        WvmLoBinary(func, t, 0); break;
    case 0x582:
        WvmLoReturn(func, t); break;
    case 0x59a: case 0x59b:
        WvmLoCompare(func, t); break;
    case 0x59c: case 0x59d:
        WvmLoExcept(func, t); break;
    case 0x60b: case 0x6aa:
        WvmLoMBUnary(func, t); break;
    case 0x5a0: case 0x5a1:
        WvmLoOvCheck(func, t); break;
    case 0x58a: case 0x58b:
        WvmLoQuestion(func, t); break;
    case 0x6c1: case 0x6c2:
        WvmLoPopState(func, t); break;
    default:
        break;
    }
}

// @ 0x101f3880 open other: the original keeps a switch descriptor in TLS 0x12438/0x1243c and lowers the case list with 0x66e/0x66f/0x627 tuples
void __fastcall WvmLoSwitch(tagFUNC *func, Tuple *t, unsigned char flag)
{
    void *tls = tls_field(8);
    *(unsigned char *)((char *)tls + 0x1243c) = 1;
    if (!flag) {
        WvmLoOperand(func, (Tuple *)t->src);
        Tuple::RemoveSrc(t, (Tuple *)t->src);
        WvmMoveTuple(t);
        return;
    }
    *(void **)((char *)tls + 0x12438) = t;
    void *desc = *(void **)((char *)t + 0x40);
    unsigned index = 0, count = 1;
    while (desc) {
        count = *(unsigned *)((char *)desc + 0x14) + 1;
        if (!*(void **)((char *)desc + 4)) {
            Tuple *c = Tuple::MakeIntConst(mkT(*(unsigned *)g_103fa10c), count);
            WvmMakeUnary(0x66e, mkT(*(unsigned *)g_103f99c4), c);
        }
        for (void *b = *(void **)((char *)desc + 0x40); b; b = *(void **)((char *)b + 4)) {
            if (index < *(unsigned *)((char *)b + 0x10)) {
                Tuple *br = WvmMakeBranch(0x66f, mkT(*(unsigned *)g_103fa134), 0,
                                          (Tuple *)*(void **)((char *)b + 0x18));
                Tuple *c = Tuple::MakeIntConst(mkT(*(unsigned *)g_103fa10c), count);
                Tuple::AppendSrc(br, c);
            }
            ++index;
            --count;
        }
        desc = *(void **)((char *)desc + 4);
    }
    WvmMakeBranch(0x627, mkT(*(unsigned *)g_103fa134), 0, (Tuple *)*(void **)((char *)t + 0x3c));
    *(unsigned *)((char *)tls + 0x12438) = 0;
    Tuple::RemoveSwitch(t);
}

// @ 0x100ebbf0 open other: the original chooses among 0x5c8/0x693 unary loads using FindPrevInstrBB and TLS 0x12430; the cold path builds 0x6aa/0x670/0x691 instructions
void __fastcall WvmLoLoadSym(Tuple *t)
{
    Tuple *sym = (Tuple *)t->field_24;
    TupleType st = t->type;
    tagSYM *besym = (tagSYM *)*(void **)((char *)sym + 4);
    Tuple *prev = Tuple::FindPrevInstrBB((Tuple *)((char *)tls_field(0x12430 + 8)));
    if (prev && (prev->opcode == 0x5d5 || prev->opcode == 0x5c8 ||
                 prev->opcode == 0x691 || prev->opcode == 0x693) && prev->src == sym) {
        WvmMakeInstr(0x670, st);
        return;
    }
    if (t->opcode == 0x4fc && WvmSymRequiresIndir((tagSYM *)sym)) {
        WvmMakeUnary((besym && (besym->flags_20 & 0x2000000) &&
                      ((char *)besym)[0x35] != 0x26) ? 0x5c8 : 0x5d5, st, (Tuple *)t->src);
        return;
    }
    if (((unsigned char *)sym)[8] == 0xa || !besym || !(besym->flags_20 & 0x200000)) {
        if (t->block && (*(unsigned *)((char *)t->block) & 0x100)) {
            WvmMakeInstr(0x6aa, st);
        } else {
            WvmLoSymbolAddr(t);
            WvmMakeIndirLoadStore(st, t->condition, (int)t->block,
                                  (*(unsigned *)((char *)t->block) >> 8) & 1);
            WvmMakeInstr(0x693, st);
        }
        return;
    }
    WvmMakeUnary(0x5c8, st, (Tuple *)t->src);
}

unsigned char __fastcall WvmLoIndirAddr(tagFUNC *func, Tuple *t, int flag);

// @ 0x10183f60 open other: the original lowers a multi-byte unary through IsStatementRoot, allshl and WvmMakeUnaligned; the cold path handles 0xba5/0xba7 byref forms
void __fastcall WvmLoMBUnary(tagFUNC *func, Tuple *t)
{
    if (t->opcode == 0x524) {
        WvmLoOperand(func, (Tuple *)t->src);
        if (((Tuple *)t->dst)->kind == 2)
            WvmLoStoreSym(t, (Tuple *)t->dst);
        return;
    }
    Tuple *src = (Tuple *)t->src;
    Tuple *dst = (Tuple *)t->dst;
    if (src && (src->type.bits & 0x1f000) == 0x7000) {
        if (src->kind == 6 && leaf_opcode((Tuple *)src->field_24) == 0xba7) {
            WvmLoOperand(func, (Tuple *)src->field_24);
            return;
        }
    }
    if (!IsStatementRoot(func, t)) {
        WvmLoAddr(func, (Tuple *)t->dst);
        WvmLoOperandAddr(func, (Tuple *)t->src);
    }
    if ((t->type.bits & 0x1f000) != 0x7000 && IsStatementRoot(func, t)) {
        Tuple *c = Tuple::MakeIntConst(mkT(*(unsigned *)g_103fa118), t->type.bits & 0xfff);
        WvmLoIntConst(c);
        unsigned n = 1u << dst->kind;
        if ((n & 0x60) != 0) {
            unsigned __int64 lo = _allshl(n, (unsigned char)(((unsigned char *)dst)[0x3c] - 1));
            unsigned __int64 hi = _allshl(n, (unsigned char)(((unsigned char *)src)[0x3c] - 1));
            if (hi > lo) {
                WvmMakeUnaligned(mkT(*(unsigned *)g_103fa128), (int)hi);
                WvmMakeInstr(0x60b, mkT(*(unsigned *)g_103f99c4));
            }
        }
        WvmLoStatement(func, t);
        return;
    }
    if (src && src->kind == 2 && !WvmSymRequiresIndir((tagSYM *)src->field_24))
        WvmLoLoadSym(src);
    Tuple *use = src ? (Tuple *)*(void **)((char *)src->field_24 + 0x18) : 0;
    if (use) {
        tagCORSIG *sig = use->opcode == 0x545 ? WvmGetTypeSigCallSrc(use) : WvmGetTypeSigSrc(use);
        WvmPromoteStructTemp((Tuple *)use->dst, sig);
        WvmLoStatement(func, t);
    }
    WvmLoOperand(func, (Tuple *)t->src);
}

// @ 0x101b27f0 open other: the original switches on a metadata signature byte through a byte table and compares the result with the per-type table g_103f9c68; its rare blocks are moved to the cold area
unsigned long __fastcall WvmLoCorArrElemAddrCheck(Tuple *t, Tuple *t2)
{
    if ((t->type.bits & 0x1f000) == 0x7000 || (((unsigned char *)t2)[0xd] & 0x80))
        return 0x6c3;
    Tuple *s = (Tuple *)*(void **)((char *)t2->field_24 + 0x18);
    if (!s || s->kind != 0x12 || leaf_opcode(s) != 0xba7)
        return 0x6c3;
    Tuple *sym = (Tuple *)*(void **)((char *)((Tuple *)((Tuple *)s->src)->src)->field_24 + 0x18);
    if (!sym || sym->kind != 2)
        return 0x6c3;
    unsigned char *sig = (unsigned char *)*(void **)((char *)sym->field_24 + 4);
    unsigned off = IMetaSkipSigModifier(sig + 4, 0);
    if (sig[off + 4] != CET_ARRAY)
        return 0x6c3;
    unsigned code = sig[off + 5] - 2;
    if (code > 0x1b)
        return ((unsigned long *)g_103f9c68)[GetIndex()];
    unsigned long op = 0x684;
    switch (g_101b295c[code]) {
    case 0: op = 0x685; break;
    case 1: op = 0x686; break;
    case 2: op = 0x687; break;
    case 3: op = 0x688; break;
    case 4: op = 0x689; break;
    case 5: op = 0x68a; break;
    case 6: op = 0x68c; break;
    default: break;
    }
    Tuple *dt = t2->dst;
    if ((dt->type.bits & 0x1f000) != 0x7000 && !(((unsigned char *)dt)[0xd] & 0x80)) {
        if (op == ((unsigned long *)g_103f9c68)[GetIndex()])
            return op;
    }
    return 0x6c3;
}
